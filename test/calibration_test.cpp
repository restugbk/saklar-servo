// Tes hitungan kalibrasi di komputer, tanpa alat:
//   c++ -std=c++17 -Wall test/calibration_test.cpp -o /tmp/calibration_test && /tmp/calibration_test
#include "../firmware/saklar-servo/calibration.h"
#include <cstdio>

static int failed = 0, total = 0;
#define CHECK(x) do { total++; if (!(x)) { failed++; printf("GAGAL baris %d: %s\n", __LINE__, #x); } } while (0)

int main() {
  // Nilai bawaan
  Calibration d;
  CHECK(!calibrationError(d));
  CHECK(pressAngle(d, true) == 55);
  CHECK(pressAngle(d, false) == 135);
  CHECK(d.holdMs == 550 && d.settleMs == 400);

  // Servo terpasang terbalik: nyala ke 165, mati ke 15
  Calibration r;
  r.onPress = r.offPress = 75;
  r.reversed = true;
  CHECK(!calibrationError(r));
  CHECK(pressAngle(r, true) == 165);
  CHECK(pressAngle(r, false) == 15);

  // Batas ditolak, tepat di batas diterima
  Calibration c = d;
  c.neutral = 40; c.onPress = 40;  CHECK(!calibrationError(c)); CHECK(pressAngle(c, true) == 0);
  c.onPress = 41;                  CHECK(calibrationError(c));
  c = d; c.onPress = 0;            CHECK(calibrationError(c));
  c = d; c.offPress = 91;          CHECK(calibrationError(c));
  c = d; c.holdMs = 49;            CHECK(calibrationError(c));
  c = d; c.holdMs = 2001;          CHECK(calibrationError(c));
  c = d; c.settleMs = 199;         CHECK(calibrationError(c));

  // Semua kombinasi: yang lolos pemeriksaan harus menekan sejauh yang diminta,
  // ke dua arah yang berlawanan. Yang ditolak pun tidak boleh keluar dari 0-180.
  for (int n = -10; n <= 190; n += 5)
    for (int on = -5; on <= 95; on += 5)
      for (int off = -5; off <= 95; off += 5)
        for (int rev = 0; rev < 2; rev++) {
          Calibration x;
          x.neutral = n; x.onPress = on; x.offPress = off; x.reversed = rev;
          int a = pressAngle(x, true), b = pressAngle(x, false);
          CHECK(a >= 0 && a <= 180 && b >= 0 && b <= 180);
          if (calibrationError(x)) continue;
          CHECK((a < n) != (b < n));
          CHECK((a < n ? n - a : a - n) == on);
          CHECK((b < n ? n - b : b - n) == off);
        }

  printf("%d dari %d pemeriksaan lolos\n", total - failed, total);
  return failed ? 1 : 0;
}
