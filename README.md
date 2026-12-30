<div align="center">

<img src="docs/banner.png" alt="RFP SAKLAR. Saklar lampu biasa, ditekan servo, dikontrol dari HP." width="100%">

[![Tes](../../actions/workflows/tes.yml/badge.svg)](../../actions/workflows/tes.yml)
![Board: NodeMCU ESP8266](https://img.shields.io/badge/board-NodeMCU%20ESP8266-f0a92b?labelColor=17211e)
![Arduino IDE](https://img.shields.io/badge/Arduino-IDE-f0a92b?labelColor=17211e&logo=arduino&logoColor=white)
![MQTT: opsional](https://img.shields.io/badge/MQTT-opsional-f0a92b?labelColor=17211e)
[![Lisensi: MIT](https://img.shields.io/badge/lisensi-MIT-f0a92b?labelColor=17211e)](LICENSE)

**[Tampilan](#tampilan)** &nbsp;·&nbsp;
**[Bahan dan biaya](#bahan-dan-biaya)** &nbsp;·&nbsp;
**[Cara pasang](#cara-pasang)** &nbsp;·&nbsp;
**[Kalibrasi](#kalibrasi)** &nbsp;·&nbsp;
**[Jadwal](#jadwal-dan-hitung-mundur)** &nbsp;·&nbsp;
**[Ganti merek](#ganti-jadi-merek-sendiri)** &nbsp;·&nbsp;
**[MQTT](#kontrol-dari-luar-rumah-mqtt)** &nbsp;·&nbsp;
**[Masalah umum](#masalah-umum)**

</div>

---

Servo ditempel di samping saklar dinding, lalu menekan tombolnya saat kamu pencet **Nyala** atau **Mati** di HP. Saklarnya tidak dibongkar, kabel listriknya tidak disentuh, dan tombolnya tetap bisa dipencet tangan.

## Fitur

- **Tekanan bisa diatur dari HP.** Saklar kecil, besar, atau keras tinggal disesuaikan. Tidak perlu upload ulang kode.
- **Hitung mundur.** Matikan atau nyalakan lampu 15 menit, 1 jam, sampai 24 jam lagi.
- **Jadwal rutin.** Misalnya nyala tiap 18:00 dan mati tiap 05:30, di hari yang kamu pilih. Jalan sendiri di alat, walau HP mati.
- **Tidak dibatasi jarak remote.** Di rumah lewat WiFi. Dari luar rumah juga bisa, dengan [sedikit tambahan](#kontrol-dari-luar-rumah-mqtt).
- **Kalibrasi dipandu.** Tes, jawab "saklarnya pindah?", lalu simpan.
- **Tidak butuh akun atau server luar.** Kontrol, kalibrasi, dan hitung mundur jalan di WiFi rumah walau internet mati.
- **WiFi disetel dari HP.** Password WiFi tidak ditulis di dalam kode.
- **Servo istirahat saat diam.** Lebih awet, tidak panas, dan tidak bergetar.
- **Bisa masuk Home Assistant** atau panel lain lewat MQTT.

## Tampilan

<table>
  <tr>
    <td align="center" width="25%"><img src="docs/kontrol.png" alt="Tab Kontrol dengan tombol Nyala, Mati, dan hitung mundur"></td>
    <td align="center" width="25%"><img src="docs/jadwal.png" alt="Tab Jadwal dengan daftar jadwal nyala dan mati"></td>
    <td align="center" width="25%"><img src="docs/kalibrasi.png" alt="Tab Kalibrasi dengan busur gerak servo dan pengatur tekanan"></td>
    <td align="center" width="25%"><img src="docs/setelan.png" alt="Tab Setelan untuk judul, nama alat, zona waktu, password, dan MQTT"></td>
  </tr>
  <tr>
    <td align="center"><b>Kontrol</b><br>Lampu dan hitung mundur</td>
    <td align="center"><b>Jadwal</b><br>Nyala dan mati otomatis</td>
    <td align="center"><b>Kalibrasi</b><br>Atur tekanan servo</td>
    <td align="center"><b>Setelan</b><br>Judul, password, MQTT</td>
  </tr>
</table>

Mau coba halamannya dulu sebelum beli alat? Lihat [Coba tanpa alat](#coba-tanpa-alat).

## Bahan dan biaya

| Bahan | Jumlah | Perkiraan harga | Catatan |
| :--- | :---: | :--- | :--- |
| [NodeMCU ESP8266](https://www.tokopedia.com/find/nodemcu-esp8266-v3) | 1 | Rp45–57 ribu | V2 atau V3 |
| [Servo 180° (SG90)](https://www.tokopedia.com/find/servo-sg90) | 1 | Rp25–33 ribu | Pilih yang 180°, bukan 360°. Saklar keras butuh servo yang lebih kuat |
| [Adaptor 5V 2A micro USB](https://www.tokopedia.com/find/adaptor-5v-2a-micro-usb) | 1 | Rp20–35 ribu | Charger HP minimal 1A juga bisa. Jangan pakai port USB laptop buat pemakaian harian |
| [Kapasitor 1000 µF 16V](https://www.tokopedia.com/find/elco-1000uf-16v) | 1 | Rp1–4 ribu | Disarankan, supaya NodeMCU tidak restart saat servo menekan |
| [Kabel jumper male to female](https://www.tokopedia.com/find/kabel-jumper-male-to-female-20cm) | 3 | Rp5–17 ribu | Biasanya dijual isi 10 atau 40 |
| [Double tape busa 3M](https://www.tokopedia.com/find/double-tape-foam-3m) | 1 rol | Rp22–26 ribu | Buat menempelkan servo. Bracket juga bisa |
| **Total beli semua** | | **Rp118–172 ribu** | |
| **Total kalau sudah punya charger dan double tape** | | **Rp76–111 ribu** | |

Harga dilihat di Tokopedia, Desember 2026, belum termasuk ongkir. Klik nama bahannya buat lihat harga sekarang.

### Dibanding penekan saklar remote yang dijual jadi

| | Penekan saklar remote | RFP SAKLAR |
| :--- | :--- | :--- |
| Harga | [Mulai Rp54.000, banyak yang di atas Rp170.000](https://www.tokopedia.com/find/bot-rf) | Rp76–172 ribu |
| Dikontrol dari | Remote bawaannya | HP, laptop, atau apa saja yang punya browser |
| Jangkauan | Banyak yang tertulis 20 meter | Sejauh WiFi rumah, atau dari mana saja dengan [tambahan ini](#kontrol-dari-luar-rumah-mqtt) |
| Jadwal dan hitung mundur | Tergantung model | Ada |
| Bisa diubah sendiri | Tergantung model | Semua kodenya terbuka |
| Pemasangan | Tinggal tempel | Perlu merakit dan upload kode sekali |

## Cara pasang

### 1. Sambungkan kabel

Cabut adaptor dulu sebelum memasang kabel.

<p align="center"><img src="docs/kabel.svg" alt="Sinyal servo ke D1, kabel merah ke VIN, kabel cokelat ke GND, kapasitor di antara VIN dan GND" width="760"></p>

| Kabel servo | Pin NodeMCU |
| :--- | :--- |
| Sinyal (oranye atau kuning) | **D1** |
| +5V (merah) | **VIN** |
| GND (cokelat atau hitam) | **GND** |

Pasang kapasitor sedekat mungkin ke servo. Kaki panjang (+) ke VIN, kaki yang sejajar garis di badannya (−) ke GND.

> [!CAUTION]
> Kapasitor jangan sampai terbalik. Bisa rusak atau meletup.

> [!TIP]
> Servo diam saja saat kabelnya di VIN? Sebagian board V3 mengeluarkan 5V dari USB lewat pin **VU**. Pindahkan kabel merah ke sana.

### 2. Upload firmware

1. Pasang [Arduino IDE](https://www.arduino.cc/en/software).
2. Buka **Settings**, lalu isi **Additional boards manager URLs** dengan alamat ini:

   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```

3. Di **Boards Manager**, cari `esp8266`, lalu install.
4. Di **Library Manager**, install tiga library ini:

   | Library | Pembuat |
   | :--- | :--- |
   | `WiFiManager` | tzapu |
   | `PubSubClient` | Nick O'Leary |
   | `ArduinoJson` versi 7 | Benoit Blanchon |

5. Klik **Code → Download ZIP** di halaman ini, ekstrak, lalu buka `firmware/saklar-servo/saklar-servo.ino`.
6. Pilih board **NodeMCU 1.0 (ESP-12E Module)**, pilih port, lalu klik **Upload**.

Tidak ada kode yang perlu diubah.

### 3. Sambungkan ke WiFi

1. Colok adaptor. Alat membuat WiFi bernama `SAKLAR-XXXX`. Empat huruf terakhirnya beda di tiap alat.
2. Sambungkan HP ke WiFi itu. Halaman setup terbuka sendiri. Kalau tidak, buka `http://192.168.4.1`.
3. Tekan **Configure WiFi**, pilih WiFi rumah, isi password, lalu simpan.
4. Kembalikan HP ke WiFi rumah, lalu buka `http://saklar-xxxx.local`, sesuai nama WiFi tadi.

> [!NOTE]
> ESP8266 cuma bisa WiFi 2,4 GHz. Di sebagian HP Android, alamat `.local` tidak terbuka. Pakai alamat IP-nya, yang bisa dilihat di daftar perangkat router atau di Serial Monitor (baud 115200).

### 4. Tempel di saklar

<p align="center"><img src="docs/pemasangan.svg" alt="Servo ditempel di samping saklar, lengannya mendatar di tengah tombol" width="760"></p>

1. Nyalakan alat dulu. Servo selalu pindah ke posisi tengah saat alat menyala.
2. Baru pasang lengannya mendatar, lalu tempel servo di samping saklar.
3. Pastikan lengan tidak menekan tombol saat diam.

> [!WARNING]
> Alat ini menekan saklar dari luar. Jangan buka saklar dan jangan sambungkan NodeMCU ke kabel listrik PLN.

## Kalibrasi

Tiap saklar beda ukuran dan beda keras, jadi tekanannya perlu dicocokkan sekali di awal.

1. **Posisi tengah.** Geser sampai lengan diam di tengah dan tidak menyentuh saklar.
2. **Tekanan nyala.** Mulai dari saklar posisi mati. Tekan **Tes nyalakan**, lalu jawab pertanyaannya. Jawaban "Belum, tambah tekanan" menaikkan 3° dan langsung mengetes lagi.
3. **Tekanan mati.** Caranya sama, mulai dari saklar posisi nyala.
4. **Simpan.** Angka baru dipakai setelah kamu tekan **Simpan**. Sebelum itu, bebas coba-coba.

<p align="center"><img src="docs/kalibrasi.gif" alt="Contoh kalibrasi: tes, tambah tekanan, pas, simpan" width="300"></p>

**Masih belum pas?**

| Yang terjadi | Yang diubah |
| :--- | :--- |
| Saklar tidak pindah | Naikkan tekanan di sisi itu, 2 sampai 3° sekali naik |
| Sudah kena, tapi saklar balik lagi | Naikkan **lama menekan** |
| Servo mendengung atau bracket terdorong | Turunkan tekanan |
| Tes nyalakan malah mematikan | Centang **Tukar arah nyala dan mati** |
| Tekanan sudah mentok, saklar belum pindah | Dekatkan servo atau pakai lengan yang lebih panjang |

<details>
<summary><b>Nilai bawaan dan batasnya</b></summary>
<br>

| Setelan | Bawaan | Batas |
| :--- | :--- | :--- |
| Posisi tengah | 90° | 20 sampai 160° |
| Tekanan nyala | 35° (sudut 55°) | 1 sampai 90° |
| Tekanan mati | 45° (sudut 135°) | 1 sampai 90° |
| Lama menekan | 550 ms | 50 sampai 2000 ms |

Angka derajat di sini adalah perintah ke servo. Gerak aslinya bisa lebih kecil, tergantung servo. Kalau tekanan sudah mentok dan servo sudah dekat, lebarkan `SERVO_MIN_US` dan `SERVO_MAX_US` di [`config.h`](firmware/saklar-servo/config.h).

</details>

## Jadwal dan hitung mundur

| | Hitung mundur | Jadwal |
| :--- | :--- | :--- |
| Buat apa | Sekali jalan, misalnya mati 30 menit lagi | Rutin, misalnya nyala tiap 18:00 |
| Letaknya | Tab **Kontrol** | Tab **Jadwal** |
| Batas | 1 menit sampai 24 jam, satu per satu | 10 jadwal, hari bebas dipilih |
| Kalau listrik mati | Lanjut lagi. Kalau telatnya lebih dari 10 menit, dibatalkan | Jadwal yang lewat saat listrik mati dilewati |

Keduanya disimpan di alat, jadi HP boleh dimatikan atau dibawa pergi.

> [!NOTE]
> Jadwal butuh jam yang benar. Alat mengambilnya dari internet tiap kali menyala. Kalau tidak ada internet, buka halaman webnya sekali dari HP, dan alat memakai jam HP kamu sampai listriknya mati.

Zona waktu bawaannya WIB. Kalau HP kamu WITA, WIT, atau zona lain, tab **Jadwal** menampilkan tombol **Samakan dengan HP**.

## Ganti jadi merek sendiri

| Yang diganti | Caranya |
| :--- | :--- |
| Judul "RFP SAKLAR" di halaman web | Tab **Setelan → Judul halaman** |
| Nama alat, alamat `.local`, dan ID di MQTT | Tab **Setelan → Nama alat** |
| Judul bawaan, kalau mau bikin banyak alat | `APP_TITLE` di [`config.h`](firmware/saklar-servo/config.h) |
| Logo dan warna | [`web_page.h`](firmware/saklar-servo/web_page.h). Warna ada di bagian `:root`, logo di bagian `<header>` |

## Kontrol dari luar rumah (MQTT)

Bagian ini opsional. Tanpa tambahan apa pun, alat bisa dikontrol dari semua perangkat di WiFi rumah.

Buat mengontrolnya dari mana saja, pilih salah satu:

| Cara | Yang dibutuhkan | Cocok buat |
| :--- | :--- | :--- |
| VPN ke rumah, misalnya Tailscale atau WireGuard | Satu perangkat di rumah yang selalu menyala, misalnya PC, Raspberry Pi, atau router yang mendukung | Yang mau halaman ini tampil sama persis. Buka lewat alamat IP alat |
| Home Assistant | Home Assistant yang sudah bisa dibuka dari luar, ditambah MQTT | Yang sudah punya banyak alat pintar |
| Panel web sendiri | Broker MQTT, ditambah web di hosting atau VPS | Yang bisa membuat web. Panelnya tidak termasuk di repo ini |

> [!WARNING]
> Sambungan MQTT alat ini tidak terenkripsi. Kalau brokernya ada di internet, pakai username dan password khusus buat alat ini, lalu batasi izinnya ke topic alat ini saja.

### Menyambungkan ke MQTT

Centang **Pakai MQTT** di tab **Setelan**, lalu isi alamat broker kamu.

| Topic | Arah | Isi |
| :--- | :--- | :--- |
| `switch/<nama>/cmd` | ke alat | `{"cmd_id":123,"state":"on"}` atau `"off"` |
| `switch/<nama>/ack` | dari alat | `{"cmd_id":123,"state":"on"}` |
| `switch/<nama>/state` | dari alat | `on` atau `off`, perintah terakhir dari mana pun, termasuk jadwal. Retained |
| `switch/<nama>/status` | dari alat | `online` atau `offline`, retained |

`cmd_id` bebas diisi. Alat mengirimkannya balik supaya pengirim tahu perintah mana yang diterima. Kata `switch` di depan bisa diganti di Setelan.

<details>
<summary><b>Contoh buat Home Assistant</b></summary>
<br>

```yaml
mqtt:
  switch:
    - name: Lampu kamar
      command_topic: switch/SAKLAR-XXXX/cmd
      payload_on: '{"cmd_id":1,"state":"on"}'
      payload_off: '{"cmd_id":1,"state":"off"}'
      state_topic: switch/SAKLAR-XXXX/state
      state_on: 'on'
      state_off: 'off'
      availability_topic: switch/SAKLAR-XXXX/status
```

</details>

## Yang perlu kamu tahu

- **Alat tidak bisa melihat lampu.** Status di layar adalah perintah terakhir. Kalau saklar dipencet tangan, statusnya tidak ikut berubah.
- **Halaman web awalnya tanpa password.** Siapa pun di WiFi kamu bisa membukanya. Isi password di tab Setelan kalau perlu.
- **Jangan buka port alat ini ke internet.** Halaman web dan MQTT-nya tidak terenkripsi. Dari luar rumah, pakai salah satu cara di [bagian ini](#kontrol-dari-luar-rumah-mqtt).
- **Lupa password?** Saat alat menyala dan tersambung WiFi, tahan tombol **FLASH** di NodeMCU selama 5 detik. WiFi, password, dan kalibrasi terhapus, lalu setel lagi dari awal.

## Masalah umum

| Masalah | Coba ini |
| :--- | :--- |
| NodeMCU restart saat servo menekan | Dayanya kurang. Ganti adaptor atau kabel USB, lalu pasang kapasitor |
| Servo tidak bergerak sama sekali | Cek kabel sinyal di D1, dan pastikan GND servo tersambung ke GND NodeMCU |
| WiFi `SAKLAR-XXXX` tidak muncul | Tunggu 1 menit. Alat mencoba WiFi lama dulu sebelum membuat WiFi sendiri |
| Halaman tidak bisa dibuka | HP harus di WiFi yang sama. Matikan data seluler, lalu coba alamat IP |
| Jadwal tidak jalan | Lihat **Jam alat** di tab Jadwal. Jam dan zona waktunya harus benar |
| MQTT tidak tersambung | Cek alamat, port, username, dan password. Serial Monitor menampilkan kode gagalnya |

Belum ketemu solusinya? Buka [Issues](../../issues), lalu ceritakan jenis board, servo, adaptor, dan isi Serial Monitor.

## Coba tanpa alat

Butuh [Node.js](https://nodejs.org) 18 ke atas. Servonya pura-pura, halamannya asli.

```bash
node tools/simulator.mjs
```

Lalu buka `http://localhost:8080` di browser.

## Ikut mengembangkan

Kode, perbaikan README, dan foto pemasangan kamu semuanya diterima lewat pull request.

```
firmware/saklar-servo/
├── saklar-servo.ino    servo, web server, WiFi, MQTT
├── calibration.h       hitungan sudut dan batas aman
├── schedule.h          hitungan jadwal
├── web_page.h          halaman web
└── config.h            judul, pin, zona waktu, dan rentang pulsa servo
tools/simulator.mjs     alat pura-pura
test/                   tes hitungan dan API
```

Jalankan tiga tes ini sebelum mengirim perubahan:

```bash
c++ -std=c++17 test/calibration_test.cpp -o /tmp/calibration_test && /tmp/calibration_test
```

```bash
c++ -std=c++17 test/schedule_test.cpp -o /tmp/schedule_test && /tmp/schedule_test
```

```bash
node test/api_test.mjs
```

<details>
<summary><b>API web</b></summary>
<br>

Semua `POST` memakai form (`application/x-www-form-urlencoded`) dan membalas status terbaru dalam JSON. Kalau password diisi, pakai Basic Auth dengan username `admin`.

| Alamat | Isi | Fungsi |
| :--- | :--- | :--- |
| `GET /api/state` | | Status, jadwal, hitung mundur, kalibrasi, WiFi, MQTT |
| `POST /api/switch` | `state=on` atau `off` | Tekan saklar |
| `POST /api/timer` | `state`, `minutes` (1 sampai 1440) | Mulai hitung mundur |
| `POST /api/timer/cancel` | | Batalkan hitung mundur |
| `POST /api/schedule` | `minute` (0 sampai 1439), `days`, `state`, `enabled` | Tambah jadwal. Tambahkan `id` buat mengubah yang sudah ada |
| `POST /api/schedule/delete` | `id` | Hapus jadwal |
| `POST /api/clock` | `epoch` | Titip jam. Diabaikan kalau alat sudah punya jam |
| `POST /api/calibration` | `neutral`, `onPress`, `offPress`, `reversed`, `holdMs`, `settleMs` | Simpan kalibrasi |
| `POST /api/calibration/test` | sama, ditambah `state` | Coba tekan tanpa menyimpan |
| `POST /api/calibration/neutral` | `neutral` | Gerakkan ke posisi tengah tanpa menyimpan |
| `POST /api/settings` | `title`, `name`, `tz`, `webPass`, `mqttOn`, `mqttHost`, dan lainnya | Simpan setelan |
| `POST /api/restart` | | Restart |
| `POST /api/wifi/reset` | | Hapus WiFi lalu restart |

`days` adalah jumlah dari hari yang dipilih: Minggu 1, Senin 2, Selasa 4, Rabu 8, Kamis 16, Jumat 32, Sabtu 64. Setiap hari berarti 127.

```bash
curl -d state=on http://saklar-xxxx.local/api/switch
```

</details>

## Lisensi

[MIT](LICENSE). Bebas dipakai, diubah, dan dibagikan, termasuk buat jualan. Cukup sertakan file lisensinya.
