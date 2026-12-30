<div align="center">

<img src="docs/banner.png" alt="RFP SAKLAR. Saklar lampu biasa, ditekan servo, dikontrol dari HP." width="100%">

[![Tes](../../actions/workflows/tes.yml/badge.svg)](../../actions/workflows/tes.yml)
![Board: NodeMCU ESP8266](https://img.shields.io/badge/board-NodeMCU%20ESP8266-f0a92b?labelColor=17211e)
![Arduino IDE](https://img.shields.io/badge/Arduino-IDE-f0a92b?labelColor=17211e&logo=arduino&logoColor=white)
![MQTT: opsional](https://img.shields.io/badge/MQTT-opsional-f0a92b?labelColor=17211e)
[![Lisensi: MIT](https://img.shields.io/badge/lisensi-MIT-f0a92b?labelColor=17211e)](LICENSE)

**[Tampilan](#tampilan)** &nbsp;·&nbsp;
**[Bahan](#bahan)** &nbsp;·&nbsp;
**[Cara pasang](#cara-pasang)** &nbsp;·&nbsp;
**[Kalibrasi](#kalibrasi)** &nbsp;·&nbsp;
**[Ganti merek](#ganti-jadi-merek-sendiri)** &nbsp;·&nbsp;
**[MQTT](#kontrol-dari-luar-rumah-mqtt)** &nbsp;·&nbsp;
**[Masalah umum](#masalah-umum)**

</div>

---

Servo ditempel di samping saklar dinding, lalu menekan tombolnya saat kamu pencet **Nyala** atau **Mati** di HP. Saklarnya tidak dibongkar, kabel listriknya tidak disentuh, dan tombolnya tetap bisa dipencet tangan.

## Fitur

- **Tekanan bisa diatur dari HP.** Saklar kecil, besar, atau keras tinggal disesuaikan. Tidak perlu upload ulang kode.
- **Kalibrasi dipandu.** Tes, jawab "saklarnya pindah?", lalu simpan.
- **Jalan tanpa internet.** Cukup WiFi rumah. Tidak ada akun dan tidak ada server luar.
- **WiFi disetel dari HP.** Password WiFi tidak ditulis di dalam kode.
- **Servo istirahat saat diam.** Lebih awet, tidak panas, dan tidak bergetar.
- **Bisa masuk Home Assistant** atau panel lain lewat MQTT.

## Tampilan

<table>
  <tr>
    <td align="center" width="33%"><img src="docs/kontrol.png" alt="Tab Kontrol dengan tombol Nyala dan Mati"></td>
    <td align="center" width="33%"><img src="docs/kalibrasi.png" alt="Tab Kalibrasi dengan busur gerak servo dan pengatur tekanan"></td>
    <td align="center" width="33%"><img src="docs/setelan.png" alt="Tab Setelan untuk judul, nama alat, password, dan MQTT"></td>
  </tr>
  <tr>
    <td align="center"><b>Kontrol</b><br>Nyalakan dan matikan lampu</td>
    <td align="center"><b>Kalibrasi</b><br>Atur tekanan servo</td>
    <td align="center"><b>Setelan</b><br>Judul, password, MQTT</td>
  </tr>
</table>

Mau coba halamannya dulu sebelum beli alat? Lihat [Coba tanpa alat](#coba-tanpa-alat).

## Bahan

| Bahan | Jumlah | Catatan |
| :--- | :---: | :--- |
| NodeMCU ESP8266 | 1 | V2 atau V3 |
| Servo 180° | 1 | Yang kecil cukup buat saklar ringan. Saklar keras butuh servo yang lebih kuat |
| Adaptor 5V minimal 1A | 1 | Charger HP bisa. Jangan pakai port USB laptop buat pemakaian harian |
| Kapasitor 1000 µF 16V | 1 | Disarankan, supaya NodeMCU tidak restart saat servo menekan |
| Kabel jumper | 3 | |
| Double tape atau bracket | | Buat menempelkan servo |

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

## Ganti jadi merek sendiri

| Yang diganti | Caranya |
| :--- | :--- |
| Judul "RFP SAKLAR" di halaman web | Tab **Setelan → Judul halaman** |
| Nama alat, alamat `.local`, dan ID di MQTT | Tab **Setelan → Nama alat** |
| Judul bawaan, kalau mau bikin banyak alat | `APP_TITLE` di [`config.h`](firmware/saklar-servo/config.h) |
| Logo dan warna | [`web_page.h`](firmware/saklar-servo/web_page.h). Warna ada di bagian `:root`, logo di bagian `<header>` |

## Kontrol dari luar rumah (MQTT)

Bagian ini opsional. Tanpa MQTT, alat tetap jalan di WiFi rumah.

Centang **Pakai MQTT** di tab **Setelan**, lalu isi alamat broker kamu.

| Topic | Arah | Isi |
| :--- | :--- | :--- |
| `switch/<nama>/cmd` | ke alat | `{"cmd_id":123,"state":"on"}` atau `"off"` |
| `switch/<nama>/ack` | dari alat | `{"cmd_id":123,"state":"on"}` |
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
      state_topic: switch/SAKLAR-XXXX/ack
      value_template: '{{ value_json.state }}'
      state_on: 'on'
      state_off: 'off'
      availability_topic: switch/SAKLAR-XXXX/status
```

</details>

## Yang perlu kamu tahu

- **Alat tidak bisa melihat lampu.** Status di layar adalah perintah terakhir. Kalau saklar dipencet tangan, statusnya tidak ikut berubah.
- **Halaman web awalnya tanpa password.** Siapa pun di WiFi kamu bisa membukanya. Isi password di tab Setelan kalau perlu.
- **Jangan buka port alat ini ke internet.** Halaman web dan MQTT-nya tidak terenkripsi. Dari luar rumah, pakai VPN atau broker di jaringan yang kamu percaya.
- **Lupa password?** Saat alat menyala dan tersambung WiFi, tahan tombol **FLASH** di NodeMCU selama 5 detik. WiFi, password, dan kalibrasi terhapus, lalu setel lagi dari awal.

## Masalah umum

| Masalah | Coba ini |
| :--- | :--- |
| NodeMCU restart saat servo menekan | Dayanya kurang. Ganti adaptor atau kabel USB, lalu pasang kapasitor |
| Servo tidak bergerak sama sekali | Cek kabel sinyal di D1, dan pastikan GND servo tersambung ke GND NodeMCU |
| WiFi `SAKLAR-XXXX` tidak muncul | Tunggu 1 menit. Alat mencoba WiFi lama dulu sebelum membuat WiFi sendiri |
| Halaman tidak bisa dibuka | HP harus di WiFi yang sama. Matikan data seluler, lalu coba alamat IP |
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
├── web_page.h          halaman web
└── config.h            judul, pin, dan rentang pulsa servo
tools/simulator.mjs     alat pura-pura
test/                   tes hitungan dan API
```

Jalankan dua tes ini sebelum mengirim perubahan:

```bash
c++ -std=c++17 test/calibration_test.cpp -o /tmp/calibration_test && /tmp/calibration_test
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
| `GET /api/state` | | Status, kalibrasi, WiFi, MQTT |
| `POST /api/switch` | `state=on` atau `off` | Tekan saklar |
| `POST /api/calibration` | `neutral`, `onPress`, `offPress`, `reversed`, `holdMs`, `settleMs` | Simpan kalibrasi |
| `POST /api/calibration/test` | sama, ditambah `state` | Coba tekan tanpa menyimpan |
| `POST /api/calibration/neutral` | `neutral` | Gerakkan ke posisi tengah tanpa menyimpan |
| `POST /api/settings` | `title`, `name`, `webPass`, `mqttOn`, `mqttHost`, dan lainnya | Simpan setelan |
| `POST /api/restart` | | Restart |
| `POST /api/wifi/reset` | | Hapus WiFi lalu restart |

```bash
curl -d state=on http://saklar-xxxx.local/api/switch
```

</details>

## Lisensi

[MIT](LICENSE). Bebas dipakai, diubah, dan dibagikan, termasuk buat jualan. Cukup sertakan file lisensinya.
