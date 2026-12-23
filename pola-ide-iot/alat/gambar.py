"""Membuat gambar pola. Jalankan: python alat/gambar.py"""
import os
O=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','gambar')
F="font-family=\"'Segoe UI',Arial,sans-serif\""
K={'b':('#e0f2fe','#0284c7'),'h':('#dcfce7','#16a34a'),'u':('#ede9fe','#7c3aed'),'o':('#ffedd5','#ea580c'),'a':('#f1f5f9','#475569'),'m':('#fee2e2','#dc2626')}
def svg(nama,judul,w,h,isi):
    s=f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}" role="img" aria-label="{judul}" {F}><defs>'
    for k,(_,c) in K.items(): s+=f'<marker id="p{k}" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0 0L10 5L0 10z" fill="{c}"/></marker>'
    s+=f'</defs><rect x="1" y="1" width="{w-2}" height="{h-2}" rx="12" fill="#fff" stroke="#cbd5e1" stroke-width="2"/><text x="24" y="36" font-size="20" font-weight="700" fill="#0f172a">{judul}</text>{isi}</svg>'
    open(os.path.join(O,nama),'w',encoding='utf-8',newline='\n').write(s)
def kotak(x,y,w,h,t,sub='',k='b',putus=False):
    f,c=K[k]; d=' stroke-dasharray="6 5"' if putus else ''
    r=f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="9" fill="{f}" stroke="{c}" stroke-width="2"{d}/><text x="{x+w/2}" y="{y+h/2+(0 if sub else 6)}" text-anchor="middle" font-size="17" font-weight="700" fill="#0f172a">{t}</text>'
    if sub: r+=f'<text x="{x+w/2}" y="{y+h/2+21}" text-anchor="middle" font-size="14" fill="#334155">{sub}</text>'
    return r
def panah(x1,y1,x2,y2,t='',k='a',putus=False,dua=False,dy=-9,dx=0):
    c=K[k][1]; d=' stroke-dasharray="7 5"' if putus else ''; m=f' marker-start="url(#p{k})"' if dua else ''
    r=f'<path d="M{x1} {y1}L{x2} {y2}" stroke="{c}" stroke-width="2.5" fill="none" marker-end="url(#p{k})"{m}{d}/>'
    if t: r+=f'<text x="{(x1+x2)/2+dx}" y="{(y1+y2)/2+dy}" text-anchor="middle" font-size="14" fill="{c}" font-weight="600">{t}</text>'
    return r
def cat(x,y,t,k='a',a='start'): return f'<text x="{x}" y="{y}" font-size="14.5" fill="{K[k][1]}" text-anchor="{a}">{t}</text>'
W=820
svg('p01.svg','P1 · Telemetri: kirim data berkala',W,190,kotak(24,70,170,74,'Sensor + ESP','tiap 10-60 detik')+panah(194,107,320,107,'suhu = 28,4','b')+kotak(322,70,170,74,'Broker','lokal / cloud','u')+panah(492,107,618,107,'','u')+kotak(620,70,176,74,'Dashboard','grafik + simpan','h')+cat(24,172,'Satu arah. Data hilang satu-dua tidak masalah.'))
svg('p02.svg','P2 · Perintah + umpan balik',W,220,kotak(24,80,170,80,'Dashboard','tombol ON','h')+panah(194,104,618,104,'perintah/lampu = 1','o')+panah(618,142,194,142,'status/lampu = 1 (hasil nyata)','h',dy=20)+kotak(620,80,176,80,'ESP + relay','baca balik output','b')+cat(24,200,'Tampilkan STATUS, bukan perintah. Kalau status tidak datang dalam 2 detik, beri tanda gagal.'))
svg('p03.svg','P3 · Bayangan perangkat (retained)',W,220,kotak(24,80,170,80,'ESP','status terakhir','b')+panah(194,120,320,120,'retain','b')+kotak(322,80,170,80,'Broker','menyimpan 1 nilai','u')+panah(492,120,618,120,'langsung dapat','u')+kotak(620,80,176,80,'HP baru buka','tidak kosong lagi','h')+cat(24,200,'Status boleh retained. Perintah JANGAN: relay bisa menyala sendiri setelah perangkat hidup lagi.','m'))
svg('p04.svg','P4 · Tahu perangkat mati (LWT)',W,220,kotak(24,80,170,80,'ESP mati','tanpa pamit','m',True)+panah(194,120,320,120,'putus','m',True)+kotak(322,80,170,80,'Broker','kirim surat wasiat','u')+panah(492,120,618,120,'online = 0','m')+kotak(620,80,176,80,'Dashboard','merah: OFFLINE','o')+cat(24,200,'Tanpa ini, angka lama di layar kelihatan seperti data segar.'))
svg('p05.svg','P5 · Aturan dan alarm',W,220,kotak(24,80,150,80,'Suhu','28 → 36 °C','b')+panah(174,120,238,120,'','b')+kotak(240,70,330,100,'Aturan','&gt; 35 °C selama 5 menit = alarm','u')+panah(570,120,618,120,'','o')+kotak(620,80,176,80,'Notifikasi','sekali, bukan 100x','o')+cat(24,200,'Pakai jeda waktu dan batas balik (mis. selesai kalau &lt; 33 °C) supaya alarm tidak kedip-kedip.'))
svg('p06.svg','P6 · Simpan dulu, kirim nanti',W,220,kotak(24,80,150,80,'Sensor','jalan terus','b')+panah(174,120,238,120,'','b')+kotak(240,80,200,80,'LittleFS / SD','antrean + jam','o')+panah(440,120,618,120,'internet kembali','h',True)+kotak(620,80,176,80,'Server','data lengkap','h')+cat(24,200,'Beri cap waktu saat diukur, bukan saat dikirim. Batasi ukuran antrean.'))
svg('p07.svg','P7 · Gateway / jembatan',W,250,kotak(24,64,190,60,'PLC CP1E','','u')+kotak(24,144,190,60,'Sensor RS-485 / LoRa','','b')+panah(214,94,318,122,'I/O isolasi','u',dy=-14)+panah(214,174,318,146,'','b')+kotak(320,96,180,78,'Gateway','ESP32 / Raspberry','o')+panah(500,135,618,135,'MQTT','h')+kotak(620,96,176,78,'Broker','satu bahasa','h')+cat(24,232,'Alat lama tidak perlu diganti. Penerjemahnya yang ditambah.'))
svg('p08.svg','P8 · Pintar di tempat (edge AI)',W,220,kotak(24,80,190,80,'Getaran / suara','ribuan data/detik','b')+panah(214,120,278,120,'','b')+kotak(280,80,220,80,'ESP32 menyimpulkan','model kecil','u')+panah(500,120,618,120,'"tidak normal"','o')+kotak(620,80,176,80,'Broker','1 pesan saja','h')+cat(24,200,'Hemat kuota, tetap jalan tanpa internet, dan rekaman mentah tidak keluar dari alat.'))
svg('p09.svg','P9 · Tidur-bangun (baterai)',W,220,''.join(f'<rect x="{40+i*180}" y="86" width="26" height="70" fill="#16a34a"/><rect x="{66+i*180}" y="148" width="154" height="8" fill="#94a3b8"/>' for i in range(4))+'<path d="M34 158H790" stroke="#475569" stroke-width="2"/>'+cat(74,106,'bangun, ukur, kirim','h')+cat(100,140,'tidur 15 menit')+cat(24,200,'Yang boros itu WiFi: perkecil waktu bangun. Tidak cocok untuk menerima perintah cepat.'))
svg('p10.svg','P10 · Kembaran digital',W,220,kotak(24,80,190,80,'Mesin asli','sensor + PLC','b')+panah(214,120,318,120,'data','b')+kotak(320,80,190,80,'Model','perkiraan normal','u',True)+panah(510,120,618,120,'selisih','o')+kotak(620,80,176,80,'Bandingkan','aneh = periksa','o')+cat(24,200,'Mulai sederhana: rumus "seharusnya berapa" lalu lihat selisihnya. Tidak harus 3D.'))
svg('p11.svg','P11 · Kawanan tanpa router (ESP-NOW)',W,250,kotak(40,70,130,54,'ESP A')+kotak(40,166,130,54,'ESP B')+kotak(340,118,150,54,'ESP pusat','','o')+kotak(620,118,176,54,'Broker / layar','','h')+panah(170,97,338,136,'','b')+panah(170,193,338,154,'','b')+panah(105,124,105,164,'','a',True,True)+panah(490,145,618,145,'WiFi / kabel','h')+cat(420,80,'ESP pusat menerima, lalu meneruskan','a','middle')+cat(420,226,'Semua ESP-NOW harus di kanal WiFi yang sama.','m','middle'))
svg('p12.svg','P12 · Manusia ikut memutuskan',W,220,kotak(24,80,170,80,'Sistem','"tandon hampir habis"','b')+panah(194,104,318,104,'usul','b')+kotak(320,80,190,80,'Orang','Ya / Tidak','o')+panah(510,104,618,104,'setuju','h')+kotak(620,80,176,80,'Pompa','jalan + batas waktu','h')+cat(24,200,'Untuk aksi yang mahal atau berisiko. Tidak dijawab = pilih keadaan aman.'))
# peta jaringan
s=''
s+=kotak(24,64,300,96,'1 · Satu tempat saja','broker lokal, tanpa VPN','h')+kotak(348,64,300,96,'2 · Alat yang lapor keluar','cloud + TLS, tanpa VPN','b')
s+=kotak(672,64,300,96,'3 · Buka server sendiri','Tailscale / WireGuard','u')+kotak(24,184,300,96,'4 · Orang luar perlu lihat','Cloudflare Tunnel + login','o')
s+=kotak(348,184,300,96,'5 · Jauh dari WiFi','LoRa, seluler, ESP-NOW','a')+kotak(672,184,300,96,'Jangan','port forward 1883 / PLC','m')
svg('peta-jaringan.svg','Perlu VPN atau tidak? Lihat dari siapa yang butuh masuk',996,304,s)
