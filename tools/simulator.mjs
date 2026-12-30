// Alat pura-pura: coba halaman webnya di komputer, tanpa NodeMCU dan tanpa servo.
//   node tools/simulator.mjs        lalu buka http://localhost:8080
// Butuh Node.js 18 ke atas. Tidak ada yang perlu di-install.
// Halamannya dibaca langsung dari web_page.h, jadi edit file itu lalu refresh browser.
import http from 'node:http';
import { readFileSync } from 'node:fs';

const PORT = Number(process.env.PORT) || 8080;
const firmware = name => readFileSync(new URL('../firmware/saklar-servo/' + name, import.meta.url), 'utf8');
const page = () => firmware('web_page.h').match(/R"HTML\(([\s\S]*)\)HTML"/)[1];

const DEFAULTS = { neutral: 90, onPress: 35, offPress: 45, reversed: false, holdMs: 550, settleMs: 400 };
const cfg = {
  title: firmware('config.h').match(/#define APP_TITLE "(.*)"/)[1], name: 'SAKLAR-DEMO', webPass: '', cal: { ...DEFAULTS },
  tz: 420, schedules: [],
  mqtt: { on: false, host: '', port: 1883, user: '', pass: '', prefix: 'switch' },
};
let last = { state: '', source: '' }, busyUntil = 0, started = Date.now(), timer = null;

// Aturannya sama dengan calibration.h
const down = (c, on) => on !== c.reversed;
const limit = (c, on) => Math.min(90, down(c, on) ? c.neutral : 180 - c.neutral);
const angle = (c, on) => c.neutral + (down(c, on) ? -1 : 1) * (on ? c.onPress : c.offPress);
function calibrationError(c) {
  if (c.neutral < 20 || c.neutral > 160) return 'Posisi tengah harus 20 sampai 160';
  if (c.onPress < 1 || c.onPress > limit(c, true)) return 'Tekanan nyala melewati batas gerak servo';
  if (c.offPress < 1 || c.offPress > limit(c, false)) return 'Tekanan mati melewati batas gerak servo';
  if (c.holdMs < 50 || c.holdMs > 2000) return 'Lama menekan harus 50 sampai 2000 ms';
  if (c.settleMs < 200 || c.settleMs > 2000) return 'Waktu balik harus 200 sampai 2000 ms';
  return null;
}

class Refuse extends Error { constructor(code, message) { super(message); this.code = code; } }
const number = (form, key, old) => {
  if (!form.has(key)) return old;
  const s = form.get(key).trim();
  if (!/^-?\d+$/.test(s) || s.length > 6) throw new Refuse(400, key === 'mqttPort' ? 'Port MQTT harus 1 sampai 65535' : 'Nilai kalibrasi harus angka');
  return Number(s);
};
const bool = (form, key, old) => (form.has(key) ? ['1', 'true'].includes(form.get(key)) : old);
function calibration(form) {
  const c = { reversed: bool(form, 'reversed', cfg.cal.reversed) };
  for (const k of ['neutral', 'onPress', 'offPress', 'holdMs', 'settleMs']) c[k] = number(form, k, cfg.cal[k]);
  const err = calibrationError(c);
  if (err) throw new Refuse(400, err);
  return c;
}
function side(form) {
  if (!['on', 'off'].includes(form.get('state'))) throw new Refuse(400, 'state harus on atau off');
  return form.get('state') === 'on';
}
function press(on, cal, source) {
  busyUntil = Date.now() + cal.holdMs + cal.settleMs;
  last = { state: on ? 'on' : 'off', source };
  console.log(`servo: tekan ${last.state} ke sudut ${angle(cal, on)} selama ${cal.holdMs} ms (${source})`);
}

function command(on, source) {
  press(on, cfg.cal, source);
  if (timer?.on === on) timer = null;
}

// Jadwal dan hitung mundur, aturannya sama dengan schedule.h
let checked = -1;
setInterval(() => {
  if (timer && Date.now() >= timer.end) command(timer.on, 'Hitung mundur');
  const minute = Math.floor(Date.now() / 60000) + cfg.tz;
  if (minute === checked) return;
  checked = minute;
  const weekday = (Math.floor(minute / 1440) + 4) % 7;
  const due = cfg.schedules.filter(s => s.enabled && s.days >> weekday & 1 && s.minute === minute % 1440).pop();
  if (due) command(due.on, 'Jadwal');
}, 250);
const findSchedule = form => {
  const s = cfg.schedules.find(x => x.id === number(form, 'id', 0));
  if (!s) throw new Refuse(404, 'Jadwal tidak ditemukan');
  return s;
};

const post = {
  '/api/switch': f => command(side(f), 'Web'),
  '/api/timer': f => {
    const on = side(f), minutes = number(f, 'minutes', 0);
    if (minutes < 1 || minutes > 1440) throw new Refuse(400, 'Hitung mundur harus 1 menit sampai 24 jam');
    timer = { on, end: Date.now() + minutes * 60000 };
  },
  '/api/timer/cancel': () => { timer = null; },
  '/api/schedule': f => {
    const isNew = !number(f, 'id', 0);
    if (isNew && cfg.schedules.length >= 10) throw new Refuse(400, 'Jadwal sudah penuh, maksimal 10');
    const old = isNew ? { days: 0, minute: 0, on: true, enabled: true } : findSchedule(f);
    const s = { ...old, minute: number(f, 'minute', old.minute), days: number(f, 'days', old.days), enabled: bool(f, 'enabled', old.enabled) };
    if (s.minute < 0 || s.minute > 1439) throw new Refuse(400, 'Jam tidak valid');
    if (s.days < 1 || s.days > 127) throw new Refuse(400, 'Pilih minimal satu hari');
    if (f.has('state')) s.on = side(f);
    if (isNew) for (s.id = 1; cfg.schedules.some(x => x.id === s.id);) s.id++;
    cfg.schedules = [...cfg.schedules.filter(x => x.id !== s.id), s].sort((a, b) => a.id - b.id);
  },
  '/api/schedule/delete': f => { const s = findSchedule(f); cfg.schedules = cfg.schedules.filter(x => x !== s); },
  '/api/clock': f => { if (!(Number(f.get('epoch')) >= 1700000000)) throw new Refuse(400, 'Jam tidak valid'); },
  '/api/calibration/test': f => { const on = side(f); press(on, calibration(f), 'Tes kalibrasi'); },
  '/api/calibration/neutral': f => {
    const n = f.has('neutral') ? Number(f.get('neutral')) : NaN;
    if (!(n >= 20 && n <= 160)) throw new Refuse(400, 'Posisi tengah harus 20 sampai 160');
    busyUntil = Date.now() + cfg.cal.settleMs;
    console.log(`servo: ke tengah, sudut ${n}`);
  },
  '/api/calibration': f => { cfg.cal = calibration(f); console.log('kalibrasi disimpan', cfg.cal); },
  '/api/settings': f => {
    const text = (k, old) => (f.has(k) ? f.get(k).trim() : old), m = cfg.mqtt;
    const name = text('name', cfg.name), title = text('title', cfg.title);
    const next = { on: bool(f, 'mqttOn', m.on), host: text('mqttHost', m.host), user: text('mqttUser', m.user), pass: f.get('mqttPass') || m.pass, prefix: text('mqttPrefix', m.prefix) };
    if (!title || Buffer.byteLength(title) > 64) throw new Refuse(400, 'Judul harus 1 sampai 32 huruf');
    if (!/^(?!-)[A-Za-z0-9-]{1,24}(?<!-)$/.test(name)) throw new Refuse(400, 'Nama cuma boleh huruf, angka, dan strip, maksimal 24');
    next.port = number(f, 'mqttPort', m.port);
    if (next.port < 1 || next.port > 65535) throw new Refuse(400, 'Port MQTT harus 1 sampai 65535');
    if (next.on && !next.host) throw new Refuse(400, 'Alamat broker MQTT belum diisi');
    if (!next.prefix || next.prefix.length > 48 || /[#+]/.test(next.prefix)) throw new Refuse(400, 'Awalan topic MQTT tidak valid');
    const tz = number(f, 'tz', cfg.tz);
    if (tz < -720 || tz > 840) throw new Refuse(400, 'Zona waktu tidak valid');
    if (!next.user) next.pass = '';
    cfg.tz = tz;
    cfg.title = title;
    cfg.name = name;
    cfg.mqtt = next;
    if (f.get('webPass')) cfg.webPass = f.get('webPass');
    if (bool(f, 'clearWebPass', false)) cfg.webPass = '';
  },
  '/api/restart': () => { started = Date.now(); last = { state: '', source: '' }; },
  '/api/wifi/reset': () => {},
};

const state = () => ({
  ok: true, version: 'simulator', title: cfg.title, name: cfg.name, ...last, busy: Date.now() < busyUntil,
  cal: cfg.cal, defaults: DEFAULTS, hasWebPass: !!cfg.webPass,
  mqtt: { on: cfg.mqtt.on, connected: false, host: cfg.mqtt.host, port: cfg.mqtt.port, user: cfg.mqtt.user, hasPass: !!cfg.mqtt.pass, prefix: cfg.mqtt.prefix },
  wifi: { ssid: 'WiFi-Rumah', rssi: -58, ip: '192.168.1.50', host: cfg.name.toLowerCase() + '.local' },
  clock: { epoch: Math.floor(Date.now() / 1000), tz: cfg.tz },
  timer: timer && { on: timer.on, left: Math.max(0, Math.ceil((timer.end - Date.now()) / 1000)) },
  schedules: cfg.schedules,
  uptime: Math.floor((Date.now() - started) / 1000),
});

http.createServer(async (req, res) => {
  const json = (code, d) => { res.writeHead(code, { 'Content-Type': 'application/json', 'Cache-Control': 'no-store' }); res.end(JSON.stringify(d)); };
  let body = '';
  for await (const part of req) body += part;
  const path = req.url.split('?')[0];
  try {
    const known = req.method === 'GET' ? ['/', '/api/state'].includes(path) : req.method === 'POST' && path in post;
    if (!known) throw new Refuse(404, 'Alamat tidak ada');
    if (cfg.webPass && req.headers.authorization !== 'Basic ' + Buffer.from('admin:' + cfg.webPass).toString('base64')) {
      res.writeHead(401, { 'WWW-Authenticate': 'Basic realm="Saklar"' });
      return res.end();
    }
    if (path === '/') { res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8', 'Cache-Control': 'no-cache' }); return res.end(page()); }
    if (req.method === 'POST') {
      const origin = req.headers.origin;
      if (origin && origin.replace(/^.*?:\/\//, '') !== req.headers.host) throw new Refuse(403, 'Permintaan dari situs lain ditolak');
      post[path](new URLSearchParams(body));
    }
    json(200, state());
  } catch (e) {
    json(e.code || 500, { ok: false, error: e.message });
  }
}).listen(PORT, () => console.log(`Buka http://localhost:${PORT}`));
