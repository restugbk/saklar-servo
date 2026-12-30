/* ============================================================================
 *  RFP SAKLAR (saklar-servo)
 *  Saklar lampu dinding yang ditekan servo, dikontrol dari web.
 *  Bahan: NodeMCU ESP8266 + servo 180 derajat. Tanpa bongkar instalasi listrik.
 *
 *  Kabel:
 *    Servo sinyal (oranye/kuning) -> D1 (GPIO5)
 *    Servo +5V    (merah)         -> VIN, dari adaptor 5V minimal 1A
 *    Servo GND    (cokelat/hitam) -> GND
 *
 *  Library (Library Manager Arduino IDE):
 *    WiFiManager (tzapu), PubSubClient (Nick O'Leary), ArduinoJson 7 (Benoit Blanchon)
 *
 *  Tidak ada yang perlu diedit sebelum upload. WiFi, kalibrasi, dan MQTT diatur
 *  dari browser. Panduan lengkap ada di README.md.
 * ============================================================================ */
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <WiFiManager.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <Servo.h>
#include <Schedule.h>
#include <sys/time.h>

#include "config.h"
#include "calibration.h"
#include "schedule.h"
#include "web_page.h"

#define FIRMWARE_VERSION "1.1.0"
#define CONFIG_FILE      "/config.json"
#define TIMER_FILE       "/timer.json"

// ─────────────────────────── SETELAN TERSIMPAN ───────────────────────────
struct Settings {
  String      title = APP_TITLE;  // judul di halaman web
  String      name;             // nama alat, alamat .local, dan ID di MQTT
  String      webPass;          // kosong = halaman web tanpa password
  bool        mqttOn   = false;
  String      mqttHost;
  int         mqttPort = 1883;
  String      mqttUser;
  String      mqttPass;
  String      mqttPrefix = "switch";
  Calibration cal;
  int         tz = DEFAULT_TZ_MINUTES;     // menit dari UTC
  Schedule    schedules[MAX_SCHEDULES];    // nomor jadwal = posisi + 1
};
Settings cfg;

// Huruf, angka, dan strip saja: nama ini dipakai buat alamat web dan topic MQTT
bool validName(const String &s) {
  if (s.length() < 1 || s.length() > 24 || s[0] == '-' || s[s.length() - 1] == '-') return false;
  for (size_t i = 0; i < s.length(); i++) if (!isalnum((unsigned char)s[i]) && s[i] != '-') return false;
  return true;
}

bool validTz(int minutes) { return minutes >= -12 * 60 && minutes <= 14 * 60; }

bool validTitle(const String &s) {
  return s.length() >= 1 && s.length() <= 64;  // 64 byte, cukup buat 32 huruf plus emoji
}

String defaultName() {
  char id[16];
  snprintf(id, sizeof(id), "SAKLAR-%04X", (unsigned)(ESP.getChipId() & 0xFFFF));
  return id;
}

void loadSettings() {
  cfg = Settings();
  cfg.name = defaultName();

  File f = LittleFS.open(CONFIG_FILE, "r");
  if (!f) { Serial.println("[CFG] belum ada setelan, pakai bawaan"); return; }
  JsonDocument d;
  DeserializationError err = deserializeJson(d, f);
  f.close();
  if (err) { Serial.printf("[CFG] file rusak (%s), pakai bawaan\n", err.c_str()); return; }

  String title = d["title"] | "";
  if (validTitle(title)) cfg.title = title;
  String name = d["name"] | "";
  if (validName(name)) cfg.name = name;
  cfg.webPass    = d["webPass"]  | "";
  cfg.mqttOn     = d["mqttOn"]   | false;
  cfg.mqttHost   = d["mqttHost"] | "";
  cfg.mqttPort   = d["mqttPort"] | 1883;
  cfg.mqttUser   = d["mqttUser"] | "";
  cfg.mqttPass   = d["mqttPass"] | "";
  cfg.mqttPrefix = d["mqttPrefix"] | "switch";

  Calibration c;
  c.neutral  = d["neutral"]  | c.neutral;
  c.onPress  = d["onPress"]  | c.onPress;
  c.offPress = d["offPress"] | c.offPress;
  c.reversed = d["reversed"] | c.reversed;
  c.holdMs   = d["holdMs"]   | c.holdMs;
  c.settleMs = d["settleMs"] | c.settleMs;
  if (!calibrationError(c)) cfg.cal = c;

  int tz = d["tz"] | cfg.tz;
  if (validTz(tz)) cfg.tz = tz;
  for (JsonObject o : d["schedules"].as<JsonArray>()) {
    int id = o["id"] | 0, days = o["days"] | 0, minute = o["minute"] | -1;
    if (id < 1 || id > MAX_SCHEDULES || days < 1 || days > 127 || minute < 0 || minute > 1439) continue;
    Schedule &s = cfg.schedules[id - 1];
    s.days    = days;
    s.minute  = minute;
    s.on      = o["on"] | true;
    s.enabled = o["enabled"] | true;
  }
}

void putSchedules(JsonArray list) {
  for (int i = 0; i < MAX_SCHEDULES; i++) {
    const Schedule &s = cfg.schedules[i];
    if (!s.days) continue;
    JsonObject o = list.add<JsonObject>();
    o["id"]      = i + 1;
    o["days"]    = s.days;
    o["minute"]  = s.minute;
    o["on"]      = s.on;
    o["enabled"] = s.enabled;
  }
}

// Tulis ke file sementara dulu. Listrik mati di tengah jalan = setelan lama utuh.
bool saveSettings() {
  JsonDocument d;
  d["title"]      = cfg.title;
  d["name"]       = cfg.name;
  d["webPass"]    = cfg.webPass;
  d["mqttOn"]     = cfg.mqttOn;
  d["mqttHost"]   = cfg.mqttHost;
  d["mqttPort"]   = cfg.mqttPort;
  d["mqttUser"]   = cfg.mqttUser;
  d["mqttPass"]   = cfg.mqttPass;
  d["mqttPrefix"] = cfg.mqttPrefix;
  d["neutral"]    = cfg.cal.neutral;
  d["onPress"]    = cfg.cal.onPress;
  d["offPress"]   = cfg.cal.offPress;
  d["reversed"]   = cfg.cal.reversed;
  d["holdMs"]     = cfg.cal.holdMs;
  d["settleMs"]   = cfg.cal.settleMs;
  d["tz"]         = cfg.tz;
  putSchedules(d["schedules"].to<JsonArray>());

  File f = LittleFS.open("/config.tmp", "w");
  if (!f) return false;
  size_t n = serializeJson(d, f);
  f.close();
  return n > 0 && LittleFS.rename("/config.tmp", CONFIG_FILE);
}

// ─────────────────────────── GERAKAN SERVO ───────────────────────────
// Tekan -> balik ke tengah -> servo dilepas. Tanpa delay(), jadi web dan MQTT
// tetap jalan. Servo dilepas saat diam supaya tidak panas, boros, atau bergetar.
enum Phase { IDLE, PRESSING, RETURNING };
Servo         servo;
Phase         phase = IDLE;
unsigned long phaseEnd = 0;
Calibration   moving;              // kalibrasi yang dipakai gerakan sekarang
String        lastState;           // "on", "off", atau kosong kalau belum pernah
String        lastSource;

void publishState();

void moveServo(int angle) {
  if (servo.attached()) servo.write(angle);
  else                  servo.attach(SERVO_PIN, SERVO_MIN_US, SERVO_MAX_US, angle);
}

void goNeutral(const Calibration &c) {
  phase = IDLE;  // moveServo bisa menjalankan releaseSwitch, jangan sampai saling timpa
  moveServo(c.neutral);
  phase    = RETURNING;
  phaseEnd = millis() + c.settleMs;
}

void pressSwitch(bool on, const Calibration &c, const char *source) {
  phase  = IDLE;
  moving = c;
  moveServo(pressAngle(c, on));
  phase      = PRESSING;
  phaseEnd   = millis() + c.holdMs;
  lastState  = on ? "on" : "off";
  lastSource = source;
  Serial.printf("[SERVO] tekan %s, sudut %d, %d ms (%s)\n", lastState.c_str(), pressAngle(c, on), c.holdMs, source);
  publishState();
}

// Dijadwalkan tiap 10 ms dan tetap jalan walau loop() sedang menunggu jaringan,
// jadi HP yang koneksinya putus di tengah jalan tidak bikin saklar tertekan terus.
bool releaseSwitch() {
  if (phase == PRESSING && (long)(millis() - phaseEnd) >= 0) goNeutral(moving);
  return true;
}

void serviceServo() {
  releaseSwitch();
  if (phase != RETURNING || (long)(millis() - phaseEnd) < 0) return;
  servo.detach();
  phase = IDLE;
}

// ─────────────────────────── JAM, HITUNG MUNDUR, JADWAL ───────────────────────────
// ESP8266 lupa jam tiap kali mati. Jam diambil dari internet, atau dari HP yang
// membuka halaman web kalau tidak ada internet.
bool          timerOn     = false;   // hitung mundur sedang jalan
bool          timerTarget = false;   // akan menyalakan (true) atau mematikan (false)
unsigned long timerEnd    = 0;

// Detik sejak 1970 (UTC). 0 = jam belum tersetel.
long clockNow() {
  time_t t = time(nullptr);
  return t > 1700000000 ? (long)t : 0;
}

// Disimpan supaya hitung mundur lanjut lagi setelah listrik mati sebentar
void saveTimer() {
  if (!timerOn) { LittleFS.remove(TIMER_FILE); return; }
  if (!clockNow()) return;
  JsonDocument d;
  d["on"] = timerTarget;
  d["at"] = clockNow() + (long)(timerEnd - millis()) / 1000;
  File f = LittleFS.open(TIMER_FILE, "w");
  if (!f) return;
  serializeJson(d, f);
  f.close();
}

void startTimer(bool on, unsigned long seconds) {
  timerOn     = true;
  timerTarget = on;
  timerEnd    = millis() + seconds * 1000;
}

void stopTimer() {
  timerOn = false;
  saveTimer();
}

void restoreTimer() {
  File f = LittleFS.open(TIMER_FILE, "r");
  if (!f) return;
  JsonDocument d;
  bool ok = !deserializeJson(d, f);
  f.close();
  long left = (d["at"] | 0L) - clockNow();
  if (ok && left >= -TIMER_LATE_SECONDS && left <= TIMER_MAX_MINUTES * 60L) {
    startTimer(d["on"] | false, left > 0 ? left : 0);
    Serial.printf("[TIMER] lanjut, sisa %ld detik\n", left > 0 ? left : 0);
  } else {
    LittleFS.remove(TIMER_FILE);
  }
}

// Perintah nyala atau mati yang sebenarnya, dari mana pun datangnya.
// Tujuan hitung mundur sudah tercapai = hitung mundurnya selesai.
void command(bool on, const char *source) {
  pressSwitch(on, cfg.cal, source);
  if (timerOn && timerTarget == on) stopTimer();
}

void serviceTimers() {
  static unsigned long checkedAt    = 0;
  static bool          clockSeen    = false;
  static long          checkedMinute = -1;
  if (phase != IDLE || millis() - checkedAt < 250) return;
  checkedAt = millis();

  long now = clockNow();
  if (now && !clockSeen) {
    clockSeen = true;
    Serial.println("[JAM] tersetel");
    if (timerOn) saveTimer();
    else         restoreTimer();
  }

  if (timerOn && (long)(millis() - timerEnd) >= 0) {
    command(timerTarget, "Hitung mundur");
    return;
  }

  if (!now) return;
  long minute = (now + cfg.tz * 60L) / 60;
  for (long m = firstMinuteToCheck(checkedMinute, minute); m <= minute; m++) {
    checkedMinute = m;
    int state = scheduledState(cfg.schedules, MAX_SCHEDULES, m);
    if (state < 0) continue;
    command(state, "Jadwal");
    return;  // sisa menitnya diperiksa setelah servo selesai bergerak
  }
}

// ─────────────────────────── MQTT (opsional) ───────────────────────────
//  <prefix>/<nama>/cmd     masuk   {"cmd_id":123,"state":"on"}
//  <prefix>/<nama>/ack     keluar  {"cmd_id":123,"state":"on"}
//  <prefix>/<nama>/state   keluar  "on" / "off", perintah terakhir (retained)
//  <prefix>/<nama>/status  keluar  "online" / "offline" (retained)
WiFiClient    net;
PubSubClient  mqtt(net);
unsigned long mqttRetryAt   = 0;
unsigned long mqttRetryWait = 5000;

String topic(const char *leaf) { return cfg.mqttPrefix + "/" + cfg.name + "/" + leaf; }

void publishState() {
  if (lastState.length() && mqtt.connected()) mqtt.publish(topic("state").c_str(), lastState.c_str(), true);
}

void onMqttMessage(char *t, byte *payload, unsigned int len) {
  if (topic("cmd") != t) return;
  JsonDocument d;
  if (deserializeJson(d, payload, len)) { Serial.println("[MQTT] perintah bukan JSON, diabaikan"); return; }
  String state = d["state"] | "";
  if (state != "on" && state != "off") { Serial.println("[MQTT] state harus on atau off, diabaikan"); return; }

  command(state == "on", "MQTT");

  JsonDocument a;
  a["cmd_id"] = d["cmd_id"];  // dikembalikan apa adanya, angka maupun teks
  a["state"]  = state;
  String out;
  serializeJson(a, out);
  mqtt.publish(topic("ack").c_str(), out.c_str());
}

void stopMqtt() {
  if (mqtt.connected()) mqtt.publish(topic("status").c_str(), "offline", true);
  mqtt.disconnect();
}

void startMqtt() {
  mqtt.setServer(cfg.mqttHost.c_str(), cfg.mqttPort);
  mqttRetryAt   = millis();
  mqttRetryWait = 5000;
}

void serviceMqtt() {
  if (mqtt.connected()) { mqtt.loop(); return; }
  if (!cfg.mqttOn || !cfg.mqttHost.length() || WiFi.status() != WL_CONNECTED) return;
  // Menyambung bisa makan 2 detik. Jangan pernah dilakukan saat servo menekan,
  // nanti saklarnya ketahan lebih lama dari holdMs.
  if (phase != IDLE || (long)(millis() - mqttRetryAt) < 0) return;

  String id     = "saklar-servo-" + String(ESP.getChipId(), HEX);
  String status = topic("status");
  const char *user = cfg.mqttUser.length() ? cfg.mqttUser.c_str() : nullptr;
  const char *pass = cfg.mqttUser.length() ? cfg.mqttPass.c_str() : nullptr;
  if (mqtt.connect(id.c_str(), user, pass, status.c_str(), 1, true, "offline")) {
    mqtt.publish(status.c_str(), "online", true);
    mqtt.subscribe(topic("cmd").c_str(), 1);
    publishState();
    mqttRetryWait = 5000;
    Serial.printf("[MQTT] tersambung, dengar di %s\n", topic("cmd").c_str());
  } else {
    Serial.printf("[MQTT] gagal (rc=%d), coba lagi %lu detik lagi\n", mqtt.state(), mqttRetryWait / 1000);
    mqttRetryAt   = millis() + mqttRetryWait;
    mqttRetryWait = mqttRetryWait * 2 > 60000 ? 60000 : mqttRetryWait * 2;
  }
}

// ─────────────────────────── WEB ───────────────────────────
ESP8266WebServer server(WEB_PORT);
unsigned long    restartAt = 0;

String hostName() { String h = cfg.name; h.toLowerCase(); return h; }

void sendJson(int code, const JsonDocument &d) {
  String out;
  serializeJson(d, out);
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", out);
}
void sendError(int code, const char *message) {
  JsonDocument d;
  d["ok"]    = false;
  d["error"] = message;
  sendJson(code, d);
}

// Dipanggil di awal semua halaman. false = permintaan sudah ditolak.
bool allowed() {
  if (cfg.webPass.length() && !server.authenticate("admin", cfg.webPass.c_str())) {
    server.requestAuthentication(BASIC_AUTH, APP_TITLE);
    return false;
  }
  // Tolak perintah yang dikirim diam-diam oleh situs lain lewat browser kamu
  if (server.method() == HTTP_POST) {
    String origin = server.header("Origin");
    if (origin.length() && origin.substring(origin.indexOf("://") + 3) != server.hostHeader()) {
      sendError(403, "Permintaan dari situs lain ditolak");
      return false;
    }
  }
  return true;
}

void putCalibration(JsonObject o, const Calibration &c) {
  o["neutral"]  = c.neutral;
  o["onPress"]  = c.onPress;
  o["offPress"] = c.offPress;
  o["reversed"] = c.reversed;
  o["holdMs"]   = c.holdMs;
  o["settleMs"] = c.settleMs;
}

void sendState() {
  JsonDocument d;
  d["ok"]      = true;
  d["version"] = FIRMWARE_VERSION;
  d["title"]   = cfg.title;
  d["name"]    = cfg.name;
  d["state"]   = lastState;
  d["source"]  = lastSource;
  d["busy"]    = phase != IDLE;
  putCalibration(d["cal"].to<JsonObject>(), cfg.cal);
  putCalibration(d["defaults"].to<JsonObject>(), Calibration());
  d["hasWebPass"] = cfg.webPass.length() > 0;

  JsonObject m = d["mqtt"].to<JsonObject>();
  m["on"]        = cfg.mqttOn;
  m["connected"] = mqtt.connected();
  m["host"]      = cfg.mqttHost;
  m["port"]      = cfg.mqttPort;
  m["user"]      = cfg.mqttUser;
  m["hasPass"]   = cfg.mqttPass.length() > 0;  // password-nya sendiri tidak pernah dikirim
  m["prefix"]    = cfg.mqttPrefix;

  JsonObject w = d["wifi"].to<JsonObject>();
  w["ssid"] = WiFi.SSID();
  w["rssi"] = WiFi.RSSI();
  w["ip"]   = WiFi.localIP().toString();
  w["host"] = hostName() + ".local";
  JsonObject t = d["clock"].to<JsonObject>();
  t["epoch"] = clockNow();  // 0 = belum tersetel
  t["tz"]    = cfg.tz;
  if (timerOn) {
    long left = (long)(timerEnd - millis());
    JsonObject h = d["timer"].to<JsonObject>();
    h["on"]   = timerTarget;
    h["left"] = left > 0 ? (left + 999) / 1000 : 0;
  } else {
    d["timer"] = nullptr;
  }
  putSchedules(d["schedules"].to<JsonArray>());
  d["uptime"] = millis() / 1000;
  sendJson(200, d);
}

// Baca angka dari form. Tidak dikirim = nilai lama. Bukan angka = false.
bool readInt(const char *key, int &out) {
  if (!server.hasArg(key)) return true;
  String s = server.arg(key);
  s.trim();
  size_t digits = s[0] == '-' ? 1 : 0;
  if (s.length() == digits || s.length() > 6) return false;
  for (size_t i = digits; i < s.length(); i++) if (!isdigit((unsigned char)s[i])) return false;
  out = s.toInt();
  return true;
}
bool readBool(const char *key, bool current) {
  return server.hasArg(key) ? (server.arg(key) == "1" || server.arg(key) == "true") : current;
}

// Ambil kalibrasi dari form di atas nilai yang sekarang, lalu periksa.
bool readCalibration(Calibration &c) {
  c = cfg.cal;
  c.reversed = readBool("reversed", c.reversed);
  if (!readInt("neutral", c.neutral) || !readInt("onPress", c.onPress) || !readInt("offPress", c.offPress) ||
      !readInt("holdMs", c.holdMs) || !readInt("settleMs", c.settleMs)) {
    sendError(400, "Nilai kalibrasi harus angka");
    return false;
  }
  const char *err = calibrationError(c);
  if (err) sendError(400, err);
  return !err;
}

bool readSide(bool &on) {
  String s = server.arg("state");
  if (s != "on" && s != "off") { sendError(400, "state harus on atau off"); return false; }
  on = s == "on";
  return true;
}

void handleSwitch() {
  bool on;
  if (!allowed() || !readSide(on)) return;
  command(on, "Web");
  sendState();
}

void handleTimer() {
  bool on;
  int  minutes = 0;
  if (!allowed() || !readSide(on)) return;
  if (!readInt("minutes", minutes) || minutes < 1 || minutes > TIMER_MAX_MINUTES) {
    sendError(400, "Hitung mundur harus 1 menit sampai 24 jam");
    return;
  }
  startTimer(on, minutes * 60UL);
  saveTimer();
  Serial.printf("[TIMER] %s dalam %d menit\n", on ? "nyala" : "mati", minutes);
  sendState();
}

void handleTimerCancel() {
  if (!allowed()) return;
  stopTimer();
  sendState();
}

// Tanpa id = jadwal baru. Dengan id = ubah yang sudah ada.
void handleSchedule() {
  if (!allowed()) return;
  int id = 0;
  if (!readInt("id", id) || id < 0 || id > MAX_SCHEDULES || (id && !cfg.schedules[id - 1].days)) {
    sendError(404, "Jadwal tidak ditemukan");
    return;
  }
  for (int i = 0; !id && i < MAX_SCHEDULES; i++) if (!cfg.schedules[i].days) id = i + 1;
  if (!id) { sendError(400, "Jadwal sudah penuh, maksimal 10"); return; }

  Schedule before = cfg.schedules[id - 1], s = before;
  if (!readInt("minute", s.minute) || s.minute < 0 || s.minute > 1439) { sendError(400, "Jam tidak valid"); return; }
  if (!readInt("days", s.days) || s.days < 1 || s.days > 127)          { sendError(400, "Pilih minimal satu hari"); return; }
  if (server.hasArg("state") && !readSide(s.on)) return;
  s.enabled = readBool("enabled", s.enabled);

  cfg.schedules[id - 1] = s;
  if (!saveSettings()) { cfg.schedules[id - 1] = before; sendError(500, "Gagal menyimpan ke memori alat"); return; }
  sendState();
}

void handleScheduleDelete() {
  if (!allowed()) return;
  int id = 0;
  if (!readInt("id", id) || id < 1 || id > MAX_SCHEDULES || !cfg.schedules[id - 1].days) {
    sendError(404, "Jadwal tidak ditemukan");
    return;
  }
  Schedule before = cfg.schedules[id - 1];
  cfg.schedules[id - 1] = Schedule();
  if (!saveSettings()) { cfg.schedules[id - 1] = before; sendError(500, "Gagal menyimpan ke memori alat"); return; }
  sendState();
}

// Jam dari HP, cuma dipakai kalau alat belum dapat jam dari internet
void handleClock() {
  if (!allowed()) return;
  long epoch = server.arg("epoch").toInt();
  if (epoch < 1700000000) { sendError(400, "Jam tidak valid"); return; }
  if (!clockNow()) {
    timeval tv = { epoch, 0 };
    settimeofday(&tv, nullptr);
    Serial.println("[JAM] diambil dari HP");
  }
  sendState();
}

// Coba tekan pakai nilai yang dikirim, TANPA menyimpannya
void handleTest() {
  bool on;
  Calibration c;
  if (!allowed() || !readSide(on) || !readCalibration(c)) return;
  pressSwitch(on, c, "Tes kalibrasi");
  sendState();
}

// Gerakkan lengan ke calon posisi tengah, TANPA menyimpannya
void handleNeutral() {
  if (!allowed()) return;
  Calibration c = cfg.cal;
  if (!server.hasArg("neutral") || !readInt("neutral", c.neutral) || c.neutral < NEUTRAL_MIN || c.neutral > NEUTRAL_MAX) {
    sendError(400, "Posisi tengah harus 20 sampai 160");
    return;
  }
  if (phase != PRESSING) goNeutral(c);
  sendState();
}

void handleCalibration() {
  Calibration c;
  if (!allowed() || !readCalibration(c)) return;
  Calibration before = cfg.cal;
  cfg.cal = c;
  if (!saveSettings()) { cfg.cal = before; sendError(500, "Gagal menyimpan ke memori alat"); return; }
  Serial.println("[CFG] kalibrasi disimpan");
  sendState();
}

void handleSettings() {
  if (!allowed()) return;
  Settings s = cfg;
  if (server.hasArg("title"))      { s.title = server.arg("title"); s.title.trim(); }
  if (server.hasArg("name"))       { s.name = server.arg("name"); s.name.trim(); }
  if (server.hasArg("mqttHost"))   { s.mqttHost = server.arg("mqttHost"); s.mqttHost.trim(); }
  if (server.hasArg("mqttUser"))   { s.mqttUser = server.arg("mqttUser"); s.mqttUser.trim(); }
  if (server.hasArg("mqttPrefix")) { s.mqttPrefix = server.arg("mqttPrefix"); s.mqttPrefix.trim(); }
  if (server.arg("mqttPass").length()) s.mqttPass = server.arg("mqttPass");  // kosong = tidak diubah
  if (server.arg("webPass").length())  s.webPass  = server.arg("webPass");
  if (readBool("clearWebPass", false)) s.webPass  = "";
  if (!s.mqttUser.length())            s.mqttPass = "";
  s.mqttOn = readBool("mqttOn", s.mqttOn);
  if (!readInt("tz", s.tz) || !validTz(s.tz)) { sendError(400, "Zona waktu tidak valid"); return; }

  if (!validTitle(s.title))                              { sendError(400, "Judul harus 1 sampai 32 huruf"); return; }
  if (!validName(s.name))                                { sendError(400, "Nama cuma boleh huruf, angka, dan strip, maksimal 24"); return; }
  if (!readInt("mqttPort", s.mqttPort) || s.mqttPort < 1 || s.mqttPort > 65535) { sendError(400, "Port MQTT harus 1 sampai 65535"); return; }
  if (s.mqttOn && !s.mqttHost.length())                  { sendError(400, "Alamat broker MQTT belum diisi"); return; }
  if (!s.mqttPrefix.length() || s.mqttPrefix.length() > 48 || s.mqttPrefix.indexOf('#') >= 0 || s.mqttPrefix.indexOf('+') >= 0) {
    sendError(400, "Awalan topic MQTT tidak valid");
    return;
  }
  if (s.webPass.length() > 64 || s.mqttPass.length() > 128 || s.mqttHost.length() > 100 || s.mqttUser.length() > 64) {
    sendError(400, "Isian terlalu panjang");
    return;
  }

  Settings before  = cfg;
  bool     renamed = s.name != cfg.name;
  stopMqtt();  // pamit di topic lama dulu
  cfg = s;
  bool saved = saveSettings();
  if (!saved) cfg = before;
  startMqtt();
  if (!saved) { sendError(500, "Gagal menyimpan ke memori alat"); return; }
  if (renamed) restartAt = millis() + 1500;  // nama dipakai buat alamat .local dan MQTT
  Serial.println("[CFG] setelan disimpan");
  sendState();
}

void handleRestart() {
  if (!allowed()) return;
  restartAt = millis() + 1000;
  sendState();
}

void handleWifiReset() {
  if (!allowed()) return;
  sendState();
  delay(500);
  Serial.println("[WiFi] WiFi dihapus, restart");
  WiFiManager wm;
  wm.resetSettings();
  delay(200);
  ESP.restart();
}

void setupWeb() {
  server.collectHeaders("Origin");
  server.on("/", HTTP_GET, []() {
    if (!allowed()) return;
    server.sendHeader("Cache-Control", "no-cache");
    server.send_P(200, "text/html; charset=utf-8", WEB_PAGE);
  });
  server.on("/api/state", HTTP_GET, []() { if (allowed()) sendState(); });
  server.on("/api/switch", HTTP_POST, handleSwitch);
  server.on("/api/timer", HTTP_POST, handleTimer);
  server.on("/api/timer/cancel", HTTP_POST, handleTimerCancel);
  server.on("/api/schedule", HTTP_POST, handleSchedule);
  server.on("/api/schedule/delete", HTTP_POST, handleScheduleDelete);
  server.on("/api/clock", HTTP_POST, handleClock);
  server.on("/api/calibration", HTTP_POST, handleCalibration);
  server.on("/api/calibration/test", HTTP_POST, handleTest);
  server.on("/api/calibration/neutral", HTTP_POST, handleNeutral);
  server.on("/api/settings", HTTP_POST, handleSettings);
  server.on("/api/restart", HTTP_POST, handleRestart);
  server.on("/api/wifi/reset", HTTP_POST, handleWifiReset);
  server.onNotFound([]() { sendError(404, "Alamat tidak ada"); });
  server.begin();
}

// ─────────────────────────── TOMBOL FLASH ───────────────────────────
// Tahan 5 detik = hapus WiFi, password, dan kalibrasi. Jalan keluar kalau lupa password.
void serviceButton() {
#if BUTTON_PIN >= 0
  static bool          held  = false;
  static unsigned long since = 0;
  if (digitalRead(BUTTON_PIN) == HIGH) {
    if (held) digitalWrite(LED_BUILTIN, HIGH);
    held = false;
    return;
  }
  if (!held) { held = true; since = millis(); }
  digitalWrite(LED_BUILTIN, (millis() / 120) % 2);  // LED berkedip selama ditahan
  if (millis() - since < FACTORY_RESET_MS) return;
  Serial.println("[RESET] semua setelan dihapus");
  LittleFS.remove(CONFIG_FILE);
  LittleFS.remove(TIMER_FILE);
  WiFiManager wm;
  wm.resetSettings();
  delay(200);
  ESP.restart();
#endif
}

// ─────────────────────────── MULAI ───────────────────────────
void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n\n== " APP_TITLE " " FIRMWARE_VERSION " ==");

#if BUTTON_PIN >= 0
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);  // LED NodeMCU menyala saat LOW
#endif

  if (!LittleFS.begin()) Serial.println("[CFG] memori gagal dibuka, setelan tidak akan tersimpan");
  loadSettings();
  schedule_recurrent_function_us(releaseSwitch, 10000);

  // Pastikan lengan di tengah dulu, lalu lepas servo
  goNeutral(cfg.cal);
  while (phase != IDLE) { serviceServo(); delay(10); }

  // Belum ada WiFi tersimpan = alat bikin WiFi sendiri buat setup
  WiFi.mode(WIFI_STA);
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.hostname(hostName());
  WiFiManager wm;
  String title = cfg.title;  // WiFiManager memasangnya mentah ke HTML
  title.replace("&", "&amp;");
  title.replace("<", "&lt;");
  wm.setTitle(title);
  wm.setConfigPortalTimeout(WIFI_PORTAL_SECONDS);
  Serial.printf("[WiFi] kalau belum disetel, sambungkan HP ke WiFi \"%s\"\n", cfg.name.c_str());
  if (!wm.autoConnect(cfg.name.c_str())) {
    Serial.println("[WiFi] belum tersambung, restart dan coba lagi");
    delay(500);
    ESP.restart();
  }

  configTime(0, 0, "id.pool.ntp.org", "pool.ntp.org", "time.google.com");
  if (MDNS.begin(hostName())) MDNS.addService("http", "tcp", WEB_PORT);
  setupWeb();

  net.setTimeout(2000);
  mqtt.setSocketTimeout(2);
  mqtt.setBufferSize(512);
  mqtt.setCallback(onMqttMessage);
  startMqtt();

  Serial.println("[WEB] siap. Buka salah satu di browser:");
  Serial.printf("        http://%s\n", WiFi.localIP().toString().c_str());
  Serial.printf("        http://%s.local\n", hostName().c_str());
}

void loop() {
  serviceServo();
  server.handleClient();
  serviceTimers();
  serviceMqtt();
  MDNS.update();
  serviceButton();
  if (restartAt && phase == IDLE && (long)(millis() - restartAt) >= 0) ESP.restart();
}
