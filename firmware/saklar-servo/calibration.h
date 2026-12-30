#pragma once
/* ============================================================================
 *  calibration.h — semua hitungan kalibrasi, tanpa ketergantungan ke Arduino
 *  supaya bisa dites di komputer (lihat test/calibration_test.cpp).
 *
 *  Istilah:
 *    neutral   sudut diam. Lengan servo tidak menyentuh saklar.
 *    onPress   tekanan ke sisi NYALA: seberapa jauh lengan bergerak dari neutral.
 *    offPress  tekanan ke sisi MATI.
 *    reversed  tukar arah, buat servo yang terpasang terbalik.
 *    holdMs    lama lengan menekan sebelum balik.
 *    settleMs  waktu buat balik ke neutral sebelum servo dilepas.
 *
 *      0 ----------- neutral ----------- 180
 *          <- onPress       offPress ->          (reversed = false)
 *          <- offPress      onPress ->           (reversed = true)
 * ============================================================================ */

struct Calibration {
  int  neutral  = 90;
  int  onPress  = 35;  // 90 - 35 = sudut 55
  int  offPress = 45;  // 90 + 45 = sudut 135
  bool reversed = false;
  int  holdMs   = 550;
  int  settleMs = 400;
};

const int NEUTRAL_MIN = 20,  NEUTRAL_MAX = 160;
const int PRESS_MIN   = 1,   PRESS_MAX   = 90;
const int HOLD_MIN    = 50,  HOLD_MAX    = 2000;
const int SETTLE_MIN  = 200, SETTLE_MAX  = 2000;

// true kalau sisi itu bergerak ke arah sudut yang mengecil
inline bool movesDown(const Calibration &c, bool on) { return on != c.reversed; }

// Tekanan terbesar yang masih muat sebelum mentok di 0 atau 180
inline int pressLimit(const Calibration &c, bool on) {
  int room = movesDown(c, on) ? c.neutral : 180 - c.neutral;
  return room < PRESS_MAX ? room : PRESS_MAX;
}

// Sudut servo saat menekan sisi nyala (on = true) atau mati (on = false)
inline int pressAngle(const Calibration &c, bool on) {
  int press = on ? c.onPress : c.offPress;
  int angle = movesDown(c, on) ? c.neutral - press : c.neutral + press;
  return angle < 0 ? 0 : angle > 180 ? 180 : angle;
}

// nullptr = aman dipakai. Selain itu, isinya alasan penolakan.
inline const char *calibrationError(const Calibration &c) {
  if (c.neutral < NEUTRAL_MIN || c.neutral > NEUTRAL_MAX)              return "Posisi tengah harus 20 sampai 160";
  if (c.onPress < PRESS_MIN || c.onPress > pressLimit(c, true))        return "Tekanan nyala melewati batas gerak servo";
  if (c.offPress < PRESS_MIN || c.offPress > pressLimit(c, false))     return "Tekanan mati melewati batas gerak servo";
  if (c.holdMs < HOLD_MIN || c.holdMs > HOLD_MAX)                      return "Lama menekan harus 50 sampai 2000 ms";
  if (c.settleMs < SETTLE_MIN || c.settleMs > SETTLE_MAX)              return "Waktu balik harus 200 sampai 2000 ms";
  return nullptr;
}
