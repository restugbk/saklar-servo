// Tes hitungan jadwal di komputer, tanpa alat:
//   c++ -std=c++17 -Wall test/schedule_test.cpp -o /tmp/schedule_test && /tmp/schedule_test
#include "../firmware/saklar-servo/schedule.h"
#include <cstdio>
#include <ctime>

static int failed = 0, total = 0;
#define CHECK(x) do { total++; if (!(x)) { failed++; printf("GAGAL baris %d: %s\n", __LINE__, #x); } } while (0)

int main() {
  // Nama hari cocok dengan kalender komputer, 60 tahun ke depan
  for (long day = 19700; day < 19700 + 60 * 366; day++) {
    time_t t = day * 86400L;
    CHECK(weekdayOf(day * 1440) == gmtime(&t)->tm_wday);
    CHECK(weekdayOf(day * 1440 + 1439) == gmtime(&t)->tm_wday);
  }

  // Kamis 31 Desember 2026, 18:00
  const long thu = 1798675200L / 1440 / 60 * 1440, t1800 = thu + 18 * 60;
  CHECK(weekdayOf(thu) == 4);
  Schedule list[MAX_SCHEDULES];
  CHECK(scheduledState(list, MAX_SCHEDULES, thu) == -1);       // slot kosong jam 00:00 tidak jalan
  list[0].days = 1 << 4; list[0].minute = 18 * 60; list[0].on = true;
  CHECK(scheduledState(list, MAX_SCHEDULES, t1800) == 1);
  CHECK(scheduledState(list, MAX_SCHEDULES, t1800 - 1) == -1);
  CHECK(scheduledState(list, MAX_SCHEDULES, t1800 + 1) == -1);
  CHECK(scheduledState(list, MAX_SCHEDULES, t1800 + 1440) == -1);   // Jumat tidak dicentang
  CHECK(scheduledState(list, MAX_SCHEDULES, t1800 + 7 * 1440) == 1);
  list[0].enabled = false;
  CHECK(scheduledState(list, MAX_SCHEDULES, t1800) == -1);
  list[0].enabled = true;
  list[1] = list[0]; list[1].on = false;
  CHECK(scheduledState(list, MAX_SCHEDULES, t1800) == 0);           // menit sama, yang bawah menang

  // Tiap menit diperiksa tepat satu kali walau jam maju mundur sedikit
  CHECK(firstMinuteToCheck(-1, 1000) == 1000);    // baru menyala
  CHECK(firstMinuteToCheck(1000, 1000) == 1001);  // sudah diperiksa
  CHECK(firstMinuteToCheck(1000, 1003) == 1001);  // sempat macet 3 menit, disusul
  CHECK(firstMinuteToCheck(1000, 999) == 1001);   // jam mundur sedikit, tidak diulang
  CHECK(firstMinuteToCheck(1000, 1500) == 1500);  // jam melompat jauh
  CHECK(firstMinuteToCheck(1000, 500) == 500);

  // Seminggu penuh dengan jam yang goyang: jadwal harian jalan tepat 7 kali
  Schedule daily[1];
  daily[0].days = 127; daily[0].minute = 0;
  long last = -1; int runs = 0;
  for (long s = 0; s < 7 * 86400L; s += 10) {
    long now = thu + 5 + (s + (s / 10 % 7 == 3 ? -25 : 0)) / 60;
    for (long m = firstMinuteToCheck(last, now); m <= now; m++) { last = m; runs += scheduledState(daily, 1, m) == 1; }
  }
  CHECK(runs == 7);

  printf("%d dari %d pemeriksaan lolos\n", total - failed, total);
  return failed ? 1 : 0;
}
