#pragma once
/* ============================================================================
 *  schedule.h — hitungan jadwal, tanpa ketergantungan ke Arduino supaya bisa
 *  dites di komputer (lihat test/schedule_test.cpp).
 *
 *  Waktu di sini memakai "menit lokal": jumlah menit sejak 1 Januari 1970,
 *  sudah ditambah selisih zona waktu.
 * ============================================================================ */

struct Schedule {
  int  days    = 0;     // bit 0 = Minggu, bit 1 = Senin, ... bit 6 = Sabtu. 0 = slot kosong
  int  minute  = 0;     // menit dalam sehari, 0 sampai 1439
  bool on      = true;  // true = nyalakan, false = matikan
  bool enabled = true;
};

const int MAX_SCHEDULES     = 10;
const int TIMER_MAX_MINUTES = 24 * 60;

// Hitung mundur yang terlewat karena listrik mati masih dijalankan kalau
// telatnya tidak lebih dari ini. Lebih lama dari itu, dibatalkan.
const int TIMER_LATE_SECONDS = 10 * 60;

// 0 = Minggu. 1 Januari 1970 adalah hari Kamis.
inline int weekdayOf(long localMinute) { return (int)((localMinute / 1440 + 4) % 7); }

// Jadwal yang jatuh di menit itu: 1 = nyalakan, 0 = matikan, -1 = tidak ada.
// Kalau ada dua di menit yang sama, yang paling bawah yang dipakai.
inline int scheduledState(const Schedule *list, int count, long localMinute) {
  int state = -1;
  for (int i = 0; i < count; i++) {
    const Schedule &s = list[i];
    if (s.enabled && (s.days >> weekdayOf(localMinute) & 1) && s.minute == localMinute % 1440) state = s.on;
  }
  return state;
}

// Menit pertama yang belum diperiksa. Biasanya last + 1, jadi tidak ada menit
// yang terlewat atau dijalankan dua kali walau jam digeser sedikit oleh internet.
// Baru menyala atau jam melompat jauh = mulai dari menit sekarang.
inline long firstMinuteToCheck(long last, long now) {
  long gap = now - last;
  return last < 0 || gap > 5 || gap < -5 ? now : last + 1;
}
