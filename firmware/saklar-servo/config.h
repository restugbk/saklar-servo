#pragma once
/* ============================================================================
 *  config.h — setelan yang ditanam saat upload.
 *
 *  Kalibrasi, judul, nama alat, dan MQTT TIDAK diatur di sini. Semuanya diatur dari
 *  halaman web alatnya. Ubah file ini cuma kalau rangkaian kamu beda.
 * ============================================================================ */

// Judul bawaan di halaman web. Bisa juga diganti kapan saja dari tab Setelan,
// tanpa upload ulang.
#ifndef APP_TITLE
#define APP_TITLE "RFP SAKLAR"
#endif

// Kabel sinyal servo. GPIO5 = pin D1 di NodeMCU.
#ifndef SERVO_PIN
#define SERVO_PIN 5
#endif

// Rentang pulsa servo. 1000-2000 adalah bawaan library Servo ESP8266 dan aman
// buat hampir semua servo, tapi gerak fisiknya cuma sekitar setengah dari
// kemampuan servo 180 derajat.
// Tekanan sudah mentok di 90 tapi saklar belum pindah? Lebarkan pelan-pelan,
// misal 800-2200. Setelah diubah, kalibrasi ulang dari awal.
#ifndef SERVO_MIN_US
#define SERVO_MIN_US 1000
#endif
#ifndef SERVO_MAX_US
#define SERVO_MAX_US 2000
#endif

// Tombol FLASH bawaan NodeMCU (GPIO0). Tahan 5 detik = reset semua setelan.
// Isi -1 kalau tidak mau dipakai.
#ifndef BUTTON_PIN
#define BUTTON_PIN 0
#endif
#define FACTORY_RESET_MS 5000

// Lama halaman setup WiFi menunggu sebelum alat restart dan mencoba lagi.
#define WIFI_PORTAL_SECONDS 180

// Zona waktu bawaan dalam menit dari UTC: WIB 420, WITA 480, WIT 540.
// Bisa diganti dari tab Setelan.
#ifndef DEFAULT_TZ_MINUTES
#define DEFAULT_TZ_MINUTES 420
#endif

#ifndef WEB_PORT
#define WEB_PORT 80
#endif
