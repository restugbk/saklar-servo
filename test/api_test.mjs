// Tes API halaman web. Tanpa argumen, tes ini menjalankan simulator sendiri:
//   node test/api_test.mjs
// JANGAN diarahkan ke alat yang sudah terpasang: tes ini menggerakkan servo dan mengubah setelan.
import { spawn } from 'node:child_process';
import { once } from 'node:events';

let base = process.argv[2], sim;
if (!base) {
  sim = spawn(process.execPath, [new URL('../tools/simulator.mjs', import.meta.url).pathname], { env: { ...process.env, PORT: '18080' }, stdio: ['ignore', 'pipe', 'inherit'] });
  await once(sim.stdout, 'data');
  base = 'http://127.0.0.1:18080';
}
let failed = 0, total = 0;
const check = (what, ok, got) => { total++; if (!ok) { failed++; console.log('GAGAL:', what, got ?? ''); } };
const auth = p => ({ Authorization: 'Basic ' + Buffer.from('admin:' + p).toString('base64') });
async function call(path, body, headers = {}) {
  const r = await fetch(base + path, body ? { method: 'POST', body: new URLSearchParams(body), headers } : { headers });
  const text = await r.text();
  let d = null;
  try { d = JSON.parse(text); } catch {}
  return { code: r.status, d, text };
}

try {
  let r = await call('/api/state');
  check('kalibrasi bawaan', JSON.stringify(r.d.cal) === '{"neutral":90,"onPress":35,"offPress":45,"reversed":false,"holdMs":550,"settleMs":400}', r.d.cal);
  check('judul bawaan', r.d.title === 'RFP SAKLAR', r.d.title);
  check('MQTT mati dari awal', r.d.mqtt.on === false && r.d.mqtt.host === '');
  r = await call('/');
  check('halaman utama', r.code === 200 && r.text.includes('Kalibrasi') && r.text.trimEnd().endsWith('</html>'), r.code);

  r = await call('/api/switch', { state: 'on' });
  check('nyalakan', r.code === 200 && r.d.state === 'on' && r.d.busy, r.d);
  check('state ngawur ditolak', (await call('/api/switch', { state: 'maybe' })).code === 400);
  check('GET tidak bisa memerintah', (await call('/api/switch?state=off')).code === 404);
  check('situs lain ditolak', (await call('/api/switch', { state: 'off' }, { Origin: 'http://jahat.example' })).code === 403);
  check('situs sendiri diterima', (await call('/api/switch', { state: 'off' }, { Origin: base })).code === 200);

  r = await call('/api/calibration/test', { state: 'on', onPress: 60, holdMs: 100, settleMs: 200 });
  check('tes tidak ikut menyimpan', r.code === 200 && r.d.cal.onPress === 35, r.d);
  for (const bad of [{ onPress: 91 }, { onPress: 0 }, { onPress: -5 }, { onPress: '1.5' }, { onPress: 'abc' }, { onPress: '' }, { onPress: '99999999999' },
    { neutral: 19 }, { neutral: 161 }, { neutral: 30, onPress: 31 }, { neutral: 150, offPress: 31 }, { holdMs: 2001 }, { holdMs: 10 }, { settleMs: 100 }]) {
    r = await call('/api/calibration', bad);
    check('ditolak ' + JSON.stringify(bad), r.code === 400 && !!r.d.error, r.d);
  }
  check('nilai lama utuh', (await call('/api/state')).d.cal.onPress === 35);
  check('tengah di luar batas ditolak', (await call('/api/calibration/neutral', { neutral: 5 })).code === 400);
  r = await call('/api/calibration', { neutral: 90, onPress: 75, offPress: 75, reversed: 1, holdMs: 200, settleMs: 500 });
  check('simpan kalibrasi', r.code === 200 && r.d.cal.onPress === 75 && r.d.cal.reversed === true && r.d.cal.holdMs === 200, r.d);

  // Hitung mundur
  r = await call('/api/timer', { state: 'off', minutes: 30 });
  check('hitung mundur jalan', r.code === 200 && r.d.timer?.on === false && r.d.timer.left > 1795 && r.d.timer.left <= 1800, r.d.timer);
  check('hitung mundur tidak langsung menekan', r.d.state === 'on' && r.d.source !== 'Hitung mundur', r.d.source);
  for (const bad of [{ state: 'off' }, { state: 'off', minutes: 0 }, { state: 'off', minutes: 1441 }, { state: 'off', minutes: -5 }, { state: 'off', minutes: '-' }, { state: 'x', minutes: 5 }])
    check('hitung mundur ditolak ' + JSON.stringify(bad), (await call('/api/timer', bad)).code === 400);
  check('yang ditolak tidak mengubah hitung mundur', (await call('/api/state')).d.timer?.left > 1790);
  check('nyalakan tidak membatalkan "matikan"', (await call('/api/switch', { state: 'on' })).d.timer !== null);
  check('sudah dimatikan = hitung mundur selesai', (await call('/api/switch', { state: 'off' })).d.timer === null);
  await call('/api/timer', { state: 'on', minutes: 1440 });
  check('batalkan hitung mundur', (await call('/api/timer/cancel', { ok: 1 })).d.timer === null);

  // Jadwal
  r = await call('/api/schedule', { minute: 1080, days: 127, state: 'on', enabled: 1 });
  check('tambah jadwal', r.code === 200 && r.d.schedules.length === 1 && r.d.schedules[0].id === 1 && r.d.schedules[0].minute === 1080 && r.d.schedules[0].on, r.d.schedules);
  r = await call('/api/schedule', { minute: 330, days: 62, state: 'off' });
  check('jadwal kedua', r.d.schedules.length === 2 && r.d.schedules[1].id === 2 && r.d.schedules[1].on === false && r.d.schedules[1].enabled, r.d.schedules);
  r = await call('/api/schedule', { id: 2, enabled: 0 });
  check('matikan jadwal tanpa mengubah isinya', r.d.schedules[1].enabled === false && r.d.schedules[1].minute === 330 && r.d.schedules[1].days === 62, r.d.schedules);
  for (const bad of [{ minute: 1440, days: 1 }, { minute: -1, days: 1 }, { minute: 'x', days: 1 }, { minute: 5, days: 0 }, { minute: 5, days: 128 }, { minute: 5 }, { minute: 5, days: 1, state: 'x' }])
    check('jadwal ditolak ' + JSON.stringify(bad), (await call('/api/schedule', bad)).code === 400);
  check('ubah jadwal yang tidak ada', (await call('/api/schedule', { id: 9, minute: 5 })).code === 404 && (await call('/api/schedule/delete', { id: 99 })).code === 404);
  r = await call('/api/schedule/delete', { id: 1 });
  check('hapus jadwal', r.d.schedules.length === 1 && r.d.schedules[0].id === 2, r.d.schedules);
  for (let i = 0; i < 9; i++) r = await call('/api/schedule', { minute: i, days: 1, state: 'on' });
  check('nomor kosong dipakai lagi, sampai 10', r.code === 200 && r.d.schedules.length === 10 && r.d.schedules.map(s => s.id).join() === '1,2,3,4,5,6,7,8,9,10', r.d.schedules?.map(s => s.id));
  check('jadwal ke-11 ditolak', (await call('/api/schedule', { minute: 1, days: 1, state: 'on' })).code === 400);
  check('zona waktu', (await call('/api/settings', { tz: -210 })).d.clock.tz === -210 && (await call('/api/settings', { tz: 900 })).code === 400);
  check('jam ngawur ditolak', (await call('/api/clock', { epoch: 5 })).code === 400);
  const clock = (await call('/api/clock', { epoch: 1800000000 })).d.clock.epoch;
  check('jam HP tidak menimpa jam yang sudah benar', Math.abs(clock - Date.now() / 1000) < 5, clock);

  for (const bad of [{ title: '' }, { title: '   ' }, { title: 'x'.repeat(65) }, { name: '' }, { name: 'ada spasi' }, { name: 'a/b' }, { name: '-a' }, { name: 'x'.repeat(25) }, { mqttOn: 1, mqttHost: '' }, { mqttPort: 0 }, { mqttPort: 70000 }, { mqttPort: 'x' }, { mqttPrefix: 'a/#' }, { mqttPrefix: '' }])
    check('setelan ditolak ' + JSON.stringify(bad), (await call('/api/settings', bad)).code === 400);
  r = await call('/api/settings', { title: 'Saklar <b>Kamar</b> & "Ibu" 💡' });
  check('judul bebas diganti', r.code === 200 && r.d.title === 'Saklar <b>Kamar</b> & "Ibu" 💡', r.d);
  r = await call('/api/settings', { mqttHost: '127.0.0.1', mqttPort: 1999, mqttUser: 'u', mqttPass: 'RAHASIA-MQTT', mqttPrefix: 'rumah/saklar', webPass: 'RAHASIA-WEB' });
  check('setelan tersimpan', r.code === 200 && r.d.title.startsWith('Saklar') && r.d.mqtt.port === 1999 && r.d.mqtt.hasPass && r.d.hasWebPass, r.d);
  check('password tidak pernah dikirim balik', !r.text.includes('RAHASIA'));
  check('tanpa password ditolak', (await call('/api/state')).code === 401 && (await call('/')).code === 401 && (await call('/api/switch', { state: 'on' })).code === 401);
  check('password salah ditolak', (await call('/api/state', null, auth('salah'))).code === 401);
  r = await call('/api/settings', { mqttPass: '', webPass: '', mqttUser: 'u' }, auth('RAHASIA-WEB'));
  check('password kosong berarti tidak diubah', r.code === 200 && r.d.mqtt.hasPass && r.d.hasWebPass, r.d);
  r = await call('/api/settings', { clearWebPass: 1 }, auth('RAHASIA-WEB'));
  check('hapus password', r.code === 200 && !r.d.hasWebPass && (await call('/api/state')).code === 200);
} finally {
  sim?.kill();
}
console.log(`${total - failed} dari ${total} pemeriksaan lolos`);
process.exit(failed ? 1 : 0);
