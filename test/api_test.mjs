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
