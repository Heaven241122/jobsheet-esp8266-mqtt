import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import sim_pabrik as sim  # noqa: E402


def send(device, action, now=1000.0):
    cmd = {"ts_ms": int(now * 1000), "value": action, "unit": "action", "quality": "good"}
    return device.handle_command(json.dumps(cmd), now)


def payloads(msgs, topic):
    return [json.loads(m["payload"]) for m in msgs if m["topic"] == topic]


def test_topic_constants_match_contract():
    assert sim.TOPIC_CMD == "pabrik/konveyor1/esp32/cmd"
    assert sim.TOPIC_STATE == "pabrik/konveyor1/esp32/state"
    assert sim.TOPIC_TELEMETRY == "pabrik/konveyor1/esp32/telemetry"
    assert sim.TOPIC_ALARM == "pabrik/konveyor1/esp32/alarm"
    assert sim.TOPIC_STATUS == "pabrik/konveyor1/esp32/status"
    assert sim.TOPIC_PLC_STATUS == "pabrik/plc1/cp1e/status"


def test_all_json_payloads_have_contract_base_keys():
    dev = sim.SimDevice(start_time=1000.0)
    msgs = send(dev, "start", 1000.0)
    msgs += dev.poll_sensor(True, 1001.0)
    msgs += dev.set_estop(True, 1002.0)
    for m in msgs:
        if not m["topic"].endswith("/status"):
            body = json.loads(m["payload"])
            for key in ("ts_ms", "value", "unit", "quality"):
                if m["topic"].endswith("/telemetry"):
                    assert "ts_ms" in body and "quality" in body
                else:
                    assert key in body


def test_initial_state_idle_motor_off():
    dev = sim.SimDevice(start_time=1000.0)
    assert dev.conveyor.state == sim.STATE_IDLE
    assert dev.conveyor.motor_on is False
    assert dev.conveyor.count == 0


def test_start_and_stop():
    dev = sim.SimDevice(start_time=1000.0)
    msgs = send(dev, "start", 1000.0)
    assert dev.conveyor.state == sim.STATE_RUN
    assert dev.conveyor.motor_on is True
    state = payloads(msgs, sim.TOPIC_STATE)[-1]
    assert state["value"] == "RUN" and state["motor_on"] is True and state["unit"] == "state"

    send(dev, "stop", 1000.5)
    assert dev.conveyor.state == sim.STATE_IDLE
    assert dev.conveyor.motor_on is False


def test_start_ignored_when_already_running():
    dev = sim.SimDevice(start_time=1000.0)
    send(dev, "start", 1000.0)
    assert send(dev, "start", 1000.1) == []
    assert dev.conveyor.state == sim.STATE_RUN


def test_counter_counts_only_when_running_and_publishes_state():
    dev = sim.SimDevice(start_time=1000.0)
    assert dev.object_arrived(1001.0) == []
    send(dev, "start", 1001.0)
    msgs = dev.object_arrived(1002.0)
    assert dev.conveyor.count == 1
    state = payloads(msgs, sim.TOPIC_STATE)[0]
    assert state["count"] == 1
    assert msgs[0]["retain"] is True
    send(dev, "stop", 1003.0)
    assert dev.object_arrived(1004.0) == []
    assert dev.conveyor.count == 1


def test_estop_latches_and_cuts_motor():
    dev = sim.SimDevice(start_time=1000.0)
    send(dev, "start", 1000.0)
    alarm_msgs = dev.set_estop(True, 1000.5)
    assert dev.conveyor.state == sim.STATE_ESTOP
    assert dev.conveyor.motor_on is False
    alarm = payloads(alarm_msgs, sim.TOPIC_ALARM)[0]
    assert alarm["value"] == "ESTOP" and alarm["active"] is True
    assert alarm["unit"] == "alarm" and alarm["quality"] == "fault"
    state = payloads(alarm_msgs, sim.TOPIC_STATE)[0]
    assert state["estop"] is True and state["value"] == "ESTOP"

    assert send(dev, "start", 1001.0) == []
    assert dev.conveyor.state == sim.STATE_ESTOP


def test_estop_release_needs_reset():
    dev = sim.SimDevice(start_time=1000.0)
    send(dev, "start", 1000.0)
    dev.set_estop(True, 1000.5)
    release_msgs = dev.set_estop(False, 1001.0)
    assert dev.conveyor.state == sim.STATE_ESTOP
    assert dev.conveyor.estop_active is False
    state = payloads(release_msgs, sim.TOPIC_STATE)[0]
    assert state["value"] == "ESTOP" and state["estop"] is False

    reset_msgs = send(dev, "reset", 1001.5)
    assert dev.conveyor.state == sim.STATE_IDLE
    alarm = payloads(reset_msgs, sim.TOPIC_ALARM)[0]
    assert alarm["value"] == "ESTOP" and alarm["active"] is False and alarm["quality"] == "good"
    state = payloads(reset_msgs, sim.TOPIC_STATE)[-1]
    assert state["count"] == 0 and state["value"] == "IDLE"


def test_reset_while_estop_held_keeps_estop():
    dev = sim.SimDevice(start_time=1000.0)
    send(dev, "start", 1000.0)
    dev.object_arrived(1000.1)
    dev.set_estop(True, 1000.5)
    send(dev, "reset", 1001.0)
    assert dev.conveyor.state == sim.STATE_ESTOP
    assert dev.conveyor.count == 1


def test_reset_publishes_state_zero_count():
    dev = sim.SimDevice(start_time=1000.0)
    send(dev, "start", 1000.0)
    dev.object_arrived(1001.0)
    dev.object_arrived(1002.0)
    assert dev.conveyor.count == 2
    msgs = send(dev, "reset", 1003.0)
    state = payloads(msgs, sim.TOPIC_STATE)[0]
    assert state["count"] == 0
    assert dev.conveyor.state == sim.STATE_RUN


def test_modbus_fail_after_three_bad_reads():
    dev = sim.SimDevice(start_time=1000.0)
    send(dev, "start", 1000.0)
    assert dev.poll_sensor(False, 1001.0) == []
    assert dev.poll_sensor(False, 1003.0) == []
    assert dev.conveyor.state == sim.STATE_RUN
    msgs = dev.poll_sensor(False, 1005.0)
    assert dev.conveyor.state == sim.STATE_FAULT
    assert dev.conveyor.motor_on is False
    alarm = payloads(msgs, sim.TOPIC_ALARM)[0]
    assert alarm["value"] == "MODBUS_FAIL" and alarm["active"] is True
    state = payloads(msgs, sim.TOPIC_STATE)[0]
    assert state["value"] == "FAULT" and state["quality"] == "fault"


def test_reset_clears_fault_only_after_sensor_ok():
    dev = sim.SimDevice(start_time=1000.0)
    for t in (1001.0, 1003.0, 1005.0):
        dev.poll_sensor(False, t)
    assert dev.conveyor.state == sim.STATE_FAULT

    send(dev, "reset", 1006.0)
    assert dev.conveyor.state == sim.STATE_FAULT

    recovery = dev.poll_sensor(True, 1007.0)
    alarms = payloads(recovery, sim.TOPIC_ALARM)
    assert alarms and alarms[0]["value"] == "MODBUS_FAIL" and alarms[0]["active"] is False
    telem = payloads(recovery, sim.TOPIC_TELEMETRY)[0]
    assert "temp_c" in telem and "rh_pct" in telem and telem["quality"] == "good"

    send(dev, "reset", 1008.0)
    assert dev.conveyor.state == sim.STATE_IDLE


def test_reset_estop_with_sensor_fault_goes_to_fault():
    dev = sim.SimDevice(start_time=1000.0)
    send(dev, "start", 1000.0)
    for t in (1001.0, 1003.0, 1005.0):
        dev.poll_sensor(False, t)
    assert dev.conveyor.state == sim.STATE_FAULT
    dev.set_estop(True, 1006.0)
    dev.set_estop(False, 1007.0)
    msgs = send(dev, "reset", 1008.0)
    assert dev.conveyor.state == sim.STATE_FAULT
    state = payloads(msgs, sim.TOPIC_STATE)[-1]
    assert state["value"] == "FAULT" and state["quality"] == "fault"


def test_payload_shapes():
    dev = sim.SimDevice(start_time=1000.0)
    msgs = send(dev, "start", 1000.0)
    state = payloads(msgs, sim.TOPIC_STATE)[0]
    assert set(state) == {
        "ts_ms", "time_synced", "value", "unit", "quality", "estop", "motor_on",
        "count", "uptime_s", "rssi", "ip", "fw",
    }
    telem = payloads(dev.poll_sensor(True, 1001.0), sim.TOPIC_TELEMETRY)[0]
    assert set(telem) == {"ts_ms", "time_synced", "temp_c", "rh_pct", "count", "quality"}
    alarm = payloads(dev.set_estop(True, 1002.0), sim.TOPIC_ALARM)[0]
    assert set(alarm) == {"ts_ms", "time_synced", "value", "unit", "quality", "active", "message"}
    assert state["time_synced"] is True and telem["time_synced"] is True and alarm["time_synced"] is True


def test_active_alarm_msgs_include_active_estop_and_modbus():
    dev = sim.SimDevice(start_time=1000.0)
    assert dev.active_alarm_msgs(1000.0) == []
    for t in (1001.0, 1003.0, 1005.0):
        dev.poll_sensor(False, t)
    dev.set_estop(True, 1006.0)
    alarms = payloads(dev.active_alarm_msgs(1007.0), sim.TOPIC_ALARM)
    assert {a["value"] for a in alarms} == {"ESTOP", "MODBUS_FAIL"}
    assert all(a["active"] is True for a in alarms)


def test_invalid_command_ignored():
    dev = sim.SimDevice(start_time=1000.0)
    assert dev.handle_command("bukan json", 1000.0) == []
    assert dev.handle_command('{"value":"meledak"}', 1000.0) == []
    assert dev.handle_command('{"foo":"bar"}', 1000.0) == []
    assert dev.conveyor.state == sim.STATE_IDLE


def test_step_publishes_state_periodically_and_telemetry():
    dev = sim.SimDevice(start_time=1000.0, status_interval=1.0, sensor_interval=2.0)
    msgs = dev.step(1000.0)
    topics = {m["topic"] for m in msgs}
    assert sim.TOPIC_STATE in topics
    assert sim.TOPIC_TELEMETRY in topics
    assert dev.step(1000.5) == []
    assert sim.TOPIC_STATE in {m["topic"] for m in dev.step(1001.0)}


def test_step_counts_objects_while_running():
    dev = sim.SimDevice(start_time=1000.0, object_interval=3.0)
    send(dev, "start", 1000.0)
    msgs = dev.step(1003.0)
    assert sim.TOPIC_STATE in {m["topic"] for m in msgs}
    assert dev.conveyor.count == 1


def test_status_topic_is_plain_text_constant():
    msg = sim.text_msg(sim.TOPIC_STATUS, "online")
    assert msg["payload"] == "online" and msg["retain"] is True
    msg2 = sim.text_msg(sim.TOPIC_PLC_STATUS, "offline")
    assert msg2["topic"] == "pabrik/plc1/cp1e/status"
