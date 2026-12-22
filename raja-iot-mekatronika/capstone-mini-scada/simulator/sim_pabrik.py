"""Simulator mini pabrik (konveyor + sensor IR + XY-MD02) untuk MQTT.

Logika state machine (kelas Conveyor / SimDevice) murni Python tanpa broker dan
tanpa dependensi paho, sehingga bisa diuji dengan pytest. Runner MQTT baru
mengimpor paho-mqtt saat dijalankan langsung. Simulator juga memancarkan topik
status jembatan PLC CP1E (plain text online/offline, LWT) sebagai perangkat
terpisah.

Kontrak topik & payload mengikuti ../TOPICS.md.
"""

from __future__ import annotations

import argparse
import json
import math
import os
import time
from typing import Any, Dict, List, Optional, Union

DEVICE_PREFIX = "pabrik/konveyor1/esp32"
TOPIC_CMD = f"{DEVICE_PREFIX}/cmd"
TOPIC_STATE = f"{DEVICE_PREFIX}/state"
TOPIC_TELEMETRY = f"{DEVICE_PREFIX}/telemetry"
TOPIC_ALARM = f"{DEVICE_PREFIX}/alarm"
TOPIC_STATUS = f"{DEVICE_PREFIX}/status"

PLC_PREFIX = "pabrik/plc1/cp1e"
TOPIC_PLC_STATUS = f"{PLC_PREFIX}/status"

STATE_IDLE = "IDLE"
STATE_RUN = "RUN"
STATE_FAULT = "FAULT"
STATE_ESTOP = "ESTOP"

MAX_SENSOR_FAILS = 3
FW_VERSION = "sim-1.0.0"


def ts_ms(now: float) -> int:
    return int(now * 1000)


def json_msg(topic: str, payload: Dict[str, Any], retain: bool = False, qos: int = 1) -> Dict[str, Any]:
    return {
        "topic": topic,
        "payload": json.dumps(payload, separators=(",", ":")),
        "retain": retain,
        "qos": qos,
    }


def text_msg(topic: str, payload: str, retain: bool = True, qos: int = 1) -> Dict[str, Any]:
    return {"topic": topic, "payload": payload, "retain": retain, "qos": qos}


class Conveyor:
    """State machine murni konveyor. Cermin dari firmware/src/conveyor.cpp."""

    def __init__(self) -> None:
        self.state = STATE_IDLE
        self.count = 0
        self.estop_active = False
        self.sensor_ok = True
        self._sensor_fail_streak = 0

    @property
    def motor_on(self) -> bool:
        return self.state == STATE_RUN

    def command(self, action: str) -> bool:
        if action == "start":
            if self.state == STATE_IDLE and not self.estop_active:
                self.state = STATE_RUN
                return True
            return False
        if action == "stop":
            if self.state == STATE_RUN:
                self.state = STATE_IDLE
                return True
            return False
        if action == "reset":
            estop_latched = self.state == STATE_ESTOP and self.estop_active
            if not estop_latched:
                self.count = 0
            if self.state == STATE_FAULT and self.sensor_ok:
                self.state = STATE_IDLE
            elif self.state == STATE_ESTOP and not self.estop_active:
                self.state = STATE_IDLE if self.sensor_ok else STATE_FAULT
            return True
        return False

    def set_estop(self, active: bool) -> bool:
        """Set kondisi e-stop NC. Mengembalikan True saat alarm ESTOP naik."""
        active = bool(active)
        rising = active and not self.estop_active
        self.estop_active = active
        if active:
            self.state = STATE_ESTOP
        return rising

    def report_sensor(self, ok: bool) -> bool:
        """Laporkan hasil satu kali baca Modbus. True saat masuk FAULT."""
        if ok:
            self.sensor_ok = True
            self._sensor_fail_streak = 0
            return False
        self.sensor_ok = False
        self._sensor_fail_streak += 1
        if self._sensor_fail_streak >= MAX_SENSOR_FAILS and self.state in (STATE_IDLE, STATE_RUN):
            self.state = STATE_FAULT
            return True
        return False

    def on_product(self) -> bool:
        """Sensor IR mendeteksi produk. Hanya dihitung saat RUN."""
        if self.state == STATE_RUN:
            self.count += 1
            return True
        return False


class SimDevice:
    """Pembungkus Conveyor dengan timing dan pembuat pesan MQTT."""

    def __init__(
        self,
        *,
        status_interval: float = 1.0,
        sensor_interval: float = 2.0,
        object_interval: float = 3.0,
        fw: str = FW_VERSION,
        start_time: Optional[float] = None,
    ) -> None:
        self.conveyor = Conveyor()
        self.status_interval = status_interval
        self.sensor_interval = sensor_interval
        self.object_interval = object_interval
        self.fw = fw
        self._start = time.time() if start_time is None else start_time
        self._next_status = self._start
        self._next_sensor = self._start
        self._next_object = self._start
        self.sensor_failing = False
        self._estop_alarm_active = False
        self._modbus_alarm_active = False

    def _rssi(self, now: float) -> int:
        return -60 + int(2 * math.sin(now / 15.0))

    def state_payload(self, now: float) -> Dict[str, Any]:
        state = self.conveyor.state
        return {
            "ts_ms": ts_ms(now),
            "time_synced": True,
            "value": state,
            "unit": "state",
            "quality": "fault" if state == STATE_FAULT else "good",
            "estop": self.conveyor.estop_active,
            "motor_on": self.conveyor.motor_on,
            "count": self.conveyor.count,
            "uptime_s": int(max(0.0, now - self._start)),
            "rssi": self._rssi(now),
            "ip": "192.168.1.50",
            "fw": self.fw,
        }

    def telemetry_payload(self, now: float) -> Dict[str, Any]:
        suhu = round(27.5 + 1.5 * math.sin(now / 60.0), 1)
        kelembapan = round(60.0 + 5.0 * math.cos(now / 90.0), 1)
        return {
            "ts_ms": ts_ms(now),
            "time_synced": True,
            "temp_c": suhu,
            "rh_pct": kelembapan,
            "count": self.conveyor.count,
            "quality": "good",
        }

    def alarm_payload(self, code: str, active: bool, message: str, now: float) -> Dict[str, Any]:
        return {
            "ts_ms": ts_ms(now),
            "time_synced": True,
            "value": code,
            "unit": "alarm",
            "quality": "fault" if active else "good",
            "active": bool(active),
            "message": message,
        }

    def _state_msg(self, now: float) -> Dict[str, Any]:
        return json_msg(TOPIC_STATE, self.state_payload(now), retain=True, qos=1)

    def _telemetry_msg(self, now: float) -> Dict[str, Any]:
        return json_msg(TOPIC_TELEMETRY, self.telemetry_payload(now), retain=False, qos=0)

    def _alarm_msg(self, code: str, active: bool, message: str, now: float) -> Dict[str, Any]:
        return json_msg(TOPIC_ALARM, self.alarm_payload(code, active, message, now), retain=True, qos=1)

    def handle_command(self, payload: Union[str, bytes, Dict[str, Any]], now: Optional[float] = None) -> List[Dict[str, Any]]:
        if now is None:
            now = time.time()
        if isinstance(payload, (str, bytes)):
            try:
                data = json.loads(payload)
            except (ValueError, TypeError):
                return []
        else:
            data = payload
        if not isinstance(data, dict):
            return []
        action = data.get("value", data.get("action"))
        if action not in ("start", "stop", "reset"):
            return []

        prev_state = self.conveyor.state
        accepted = self.conveyor.command(action)
        if not accepted:
            return []

        msgs: List[Dict[str, Any]] = []
        if action == "start" and prev_state != STATE_RUN and self.conveyor.state == STATE_RUN:
            self._next_object = now + self.object_interval
        if action == "reset" and self._estop_alarm_active and self.conveyor.state != STATE_ESTOP:
            self._estop_alarm_active = False
            msgs.append(self._alarm_msg("ESTOP", False, "E-stop dilepas dan direset", now))
        msgs.append(self._state_msg(now))
        self._next_status = now + self.status_interval
        return msgs

    def set_estop(self, active: bool, now: Optional[float] = None) -> List[Dict[str, Any]]:
        if now is None:
            now = time.time()
        prev_estop = self.conveyor.estop_active
        rising = self.conveyor.set_estop(active)
        msgs: List[Dict[str, Any]] = []
        if rising:
            self._estop_alarm_active = True
            msgs.append(self._alarm_msg("ESTOP", True, "Tombol e-stop ditekan atau kabel putus", now))
        if self.conveyor.estop_active != prev_estop:
            msgs.append(self._state_msg(now))
            self._next_status = now + self.status_interval
        return msgs

    def poll_sensor(self, ok: bool, now: Optional[float] = None) -> List[Dict[str, Any]]:
        if now is None:
            now = time.time()
        prev_state = self.conveyor.state
        entered_fault = self.conveyor.report_sensor(bool(ok))
        msgs: List[Dict[str, Any]] = []
        if entered_fault:
            self._modbus_alarm_active = True
            msgs.append(self._alarm_msg("MODBUS_FAIL", True, "Sensor XY-MD02 gagal dibaca 3x berturut-turut", now))
        elif ok and self._modbus_alarm_active:
            self._modbus_alarm_active = False
            msgs.append(self._alarm_msg("MODBUS_FAIL", False, "Sensor XY-MD02 terbaca kembali", now))
        if ok:
            msgs.append(self._telemetry_msg(now))
        if self.conveyor.state != prev_state:
            msgs.append(self._state_msg(now))
            self._next_status = now + self.status_interval
        return msgs

    def object_arrived(self, now: Optional[float] = None) -> List[Dict[str, Any]]:
        if now is None:
            now = time.time()
        if self.conveyor.on_product():
            return [self._state_msg(now)]
        return []

    def active_alarm_msgs(self, now: Optional[float] = None) -> List[Dict[str, Any]]:
        """Alarm aktif untuk dikirim ulang setelah MQTT tersambung kembali."""
        if now is None:
            now = time.time()
        msgs: List[Dict[str, Any]] = []
        if self._estop_alarm_active:
            msgs.append(self._alarm_msg("ESTOP", True, "Tombol e-stop ditekan atau kabel putus", now))
        if self._modbus_alarm_active:
            msgs.append(self._alarm_msg("MODBUS_FAIL", True, "Sensor XY-MD02 gagal dibaca 3x berturut-turut", now))
        return msgs

    def step(self, now: Optional[float] = None) -> List[Dict[str, Any]]:
        if now is None:
            now = time.time()
        msgs: List[Dict[str, Any]] = []

        if now >= self._next_sensor:
            self._next_sensor = now + self.sensor_interval
            msgs.extend(self.poll_sensor(not self.sensor_failing, now))

        if self.conveyor.state == STATE_RUN and now >= self._next_object:
            self._next_object = now + self.object_interval
            msgs.extend(self.object_arrived(now))

        if now >= self._next_status:
            self._next_status = now + self.status_interval
            msgs.append(self._state_msg(now))

        return msgs


def run_broker(args: argparse.Namespace) -> None:
    import paho.mqtt.client as mqtt

    device = SimDevice(
        status_interval=args.status_interval,
        sensor_interval=args.sensor_interval,
        object_interval=args.object_interval,
    )
    device.sensor_failing = bool(args.modbus_fail)
    now0 = time.time()
    device._next_status = now0
    device._next_sensor = now0
    device._next_object = now0 + args.object_interval

    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id=args.client_id)
    if args.user:
        client.username_pw_set(args.user, args.password)
    client.will_set(TOPIC_STATUS, "offline", qos=1, retain=True)

    plc_client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id=f"{args.client_id}-plc")
    if args.user:
        plc_client.username_pw_set(args.user, args.password)
    plc_client.will_set(TOPIC_PLC_STATUS, "offline", qos=1, retain=True)

    def publish_msgs(msgs: List[Dict[str, Any]]) -> None:
        for m in msgs:
            client.publish(m["topic"], m["payload"], qos=m["qos"], retain=m["retain"])

    def on_connect(client: Any, userdata: Any, flags: Any, reason_code: Any, properties: Any = None) -> None:
        if reason_code == 0:
            print(f"[sim] terhubung ke {args.host}:{args.port}")
            client.publish(TOPIC_STATUS, "online", qos=1, retain=True)
            client.subscribe(TOPIC_CMD, qos=1)
            now = time.time()
            publish_msgs(device.active_alarm_msgs(now))
            publish_msgs(device.step(now))
        else:
            print(f"[sim] gagal connect: {reason_code}")

    def on_message(client: Any, userdata: Any, msg: Any) -> None:
        now = time.time()
        msgs = device.handle_command(msg.payload, now)
        if msgs:
            print(f"[sim] cmd {msg.payload.decode(errors='replace')} -> {device.conveyor.state}, count={device.conveyor.count}")
        publish_msgs(msgs)

    def on_plc_connect(client: Any, userdata: Any, flags: Any, reason_code: Any, properties: Any = None) -> None:
        if reason_code == 0:
            client.publish(TOPIC_PLC_STATUS, "online", qos=1, retain=True)
            print(f"[sim] jembatan PLC CP1E online di {TOPIC_PLC_STATUS}")

    client.on_connect = on_connect
    client.on_message = on_message
    plc_client.on_connect = on_plc_connect

    client.connect(args.host, args.port, keepalive=60)
    plc_client.connect(args.host, args.port, keepalive=60)

    try:
        while True:
            client.loop(timeout=0.1)
            plc_client.loop(timeout=0.0)
            publish_msgs(device.step(time.time()))
            time.sleep(0.1)
    except KeyboardInterrupt:
        print("\n[sim] berhenti")
        info = client.publish(TOPIC_STATUS, "offline", qos=1, retain=True)
        plc_info = plc_client.publish(TOPIC_PLC_STATUS, "offline", qos=1, retain=True)
        try:
            info.wait_for_publish(timeout=2.0)
            plc_info.wait_for_publish(timeout=2.0)
        except (RuntimeError, ValueError):
            pass
        client.disconnect()
        plc_client.disconnect()


def parse_args(argv: Optional[List[str]] = None) -> argparse.Namespace:
    p = argparse.ArgumentParser(description="Simulator mini pabrik via MQTT")
    p.add_argument("--host", default=os.environ.get("MQTT_HOST", "localhost"))
    p.add_argument("--port", type=int, default=int(os.environ.get("MQTT_PORT", "1883")))
    p.add_argument("--user", default=os.environ.get("MQTT_USER", "pabrik"))
    p.add_argument("--password", default=os.environ.get("MQTT_PASS", ""))
    p.add_argument("--client-id", default="mini-pabrik-simulator")
    p.add_argument("--status-interval", type=float, default=1.0)
    p.add_argument("--sensor-interval", type=float, default=2.0)
    p.add_argument("--object-interval", type=float, default=3.0)
    p.add_argument("--modbus-fail", action="store_true", help="paksa sensor selalu gagal (demo FAULT)")
    return p.parse_args(argv)


if __name__ == "__main__":
    run_broker(parse_args())
