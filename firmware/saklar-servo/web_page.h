#pragma once
/* Halaman web alat. Edit langsung di sini, tidak perlu build tool apa pun.
 * Mau coba tampilannya tanpa alat? Jalankan: node tools/simulator.mjs
 * Semua serba lokal (tanpa CDN atau font online) supaya jalan walau internet mati. */
#include <pgmspace.h>

static const char WEB_PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<title>Saklar</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Crect width='32' height='32' rx='8' fill='%2317211e'/%3E%3Cpath d='M6 21a10 10 0 0 1 10-10' fill='none' stroke='%23f0a92b' stroke-width='4'/%3E%3Cpath d='M16 11a10 10 0 0 1 10 10' fill='none' stroke='%238aa6f5' stroke-width='4'/%3E%3Cpath d='M16 21l-4-6' stroke='white' stroke-width='3' stroke-linecap='round'/%3E%3C/svg%3E">
<style>
:root{color-scheme:light dark;--bg:#eef2f1;--card:#fff;--soft:#e3eae8;--line:#cdd8d5;--ink:#17211e;--mute:#53625d;--on:#f0a92b;--on-ink:#2b1c00;--off:#3d62c9;--off-ink:#fff;--bad-bg:#fde3de;--bad:#8c2413;--ok:#1c7a52;--focus:#3d62c9}
@media(prefers-color-scheme:dark){:root{--bg:#0f1513;--card:#1a2320;--soft:#27332f;--line:#384742;--ink:#eaf1ee;--mute:#a3b3ad;--off:#8aa6f5;--off-ink:#0b1533;--bad-bg:#46201a;--bad:#ffc5ba;--ok:#7bd8aa;--focus:#8aa6f5}}
*{box-sizing:border-box;margin:0}[hidden]{display:none!important}
body{background:var(--bg);color:var(--ink);font:400 16px/1.5 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;padding:0 16px calc(env(safe-area-inset-bottom,0px) + 32px);-webkit-text-size-adjust:100%}
.wrap{max-width:560px;margin:0 auto}
button,input{font:inherit;color:inherit}button{border:0;background:none;cursor:pointer;touch-action:manipulation}button:disabled{opacity:.5;cursor:default}
:focus-visible{outline:3px solid var(--focus);outline-offset:2px}
h1{font-size:19px;line-height:1.25;overflow-wrap:anywhere}h2{font-size:18px;line-height:1.3}
header{display:flex;align-items:center;gap:12px;padding:18px 2px 14px}
.logo{width:42px;height:42px;flex:none}header div{flex:1;min-width:0}
header p{font-size:14px;line-height:1.35;color:var(--mute);overflow-wrap:anywhere}#link{max-width:40%;text-align:right}
nav{display:grid;grid-template-columns:repeat(3,1fr);gap:4px;padding:4px;margin-bottom:16px;background:var(--soft);border-radius:14px}
nav button{min-height:44px;border-radius:11px;font-weight:600;font-size:15px;color:var(--mute)}
nav button[aria-current]{background:var(--card);color:var(--ink)}
.card{background:var(--card);border-radius:18px;padding:18px;margin-bottom:12px}
.mute{color:var(--mute);font-size:15px}
.alert{background:var(--bad-bg);color:var(--bad);border-radius:12px;padding:11px 14px;margin-bottom:12px;font-size:15px}
.btn{display:inline-flex;align-items:center;justify-content:center;min-height:46px;padding:8px 16px;border-radius:12px;background:var(--soft);font-weight:600}
.btn.main{background:var(--ink);color:var(--card)}.btn.on{background:var(--on);color:var(--on-ink)}.btn.off{background:var(--off);color:var(--off-ink)}
.row{display:flex;gap:10px;flex-wrap:wrap}.row>*{flex:1}
.power{display:grid;gap:12px}
.power button{min-height:132px;border-radius:18px;font-size:26px;font-weight:700;background:var(--card);border:3px solid var(--line)}
.power .on[aria-pressed=true]{background:var(--on);border-color:var(--on);color:var(--on-ink)}
.power .off[aria-pressed=true]{background:var(--off);border-color:var(--off);color:var(--off-ink)}
.status{margin:14px 2px 0;color:var(--mute);font-size:15px}
.dial{display:block;width:100%;max-width:400px;margin:0 auto}
.dial text{fill:var(--mute);font-size:9px;font-weight:600;text-anchor:middle}
.dial .needle{transition:transform .22s ease-out;transform-origin:120px 118px}
.legend{display:flex;justify-content:center;gap:18px;font-size:14px;color:var(--mute);margin-top:4px}
.legend i{display:inline-block;width:12px;height:12px;border-radius:4px;margin-right:6px;vertical-align:-1px}
.step h2 span{display:inline-block;color:var(--mute);font-weight:600;margin-right:4px}
.step .mute{margin:4px 0 14px}
.adjust{display:grid;grid-template-columns:52px 1fr 52px;gap:10px;align-items:center}
.adjust .btn{min-height:52px;padding:0;font-size:24px}
.adjust output{text-align:center;font-size:40px;font-weight:700;line-height:1;font-variant-numeric:tabular-nums}
.adjust output small{font-size:16px;font-weight:600;color:var(--mute);margin-left:3px}
input[type=range]{width:100%;height:44px;margin:6px 0 4px;accent-color:var(--ink)}
.test{width:100%}
.ask{margin-top:12px;padding-top:14px;border-top:1px solid var(--line)}.ask p{font-weight:600;margin-bottom:10px}
.ask .row>*{flex:1 1 130px;font-size:15px}
.check{display:flex;align-items:center;gap:12px;min-height:44px;font-weight:600;cursor:pointer}
.check input{width:24px;height:24px;accent-color:var(--ink);flex:none}
.savebar{position:sticky;bottom:12px;display:flex;align-items:center;gap:10px;background:var(--ink);color:var(--card);border-radius:16px;padding:10px 10px 10px 16px;margin-bottom:12px}
.savebar p{flex:1;font-size:15px;font-weight:600;line-height:1.3}
.savebar .btn{background:transparent;color:inherit}.savebar .btn.on{background:var(--on);color:var(--on-ink)}
label.field{display:block;font-size:14px;font-weight:600;color:var(--mute);margin-top:14px}
label.field input{display:block;width:100%;min-height:48px;margin-top:6px;padding:0 13px;border:1px solid var(--line);border-radius:12px;background:var(--bg);color:var(--ink);font-size:16px}
.two{display:grid;grid-template-columns:2fr 1fr;gap:10px}
dl{display:grid;grid-template-columns:auto 1fr;gap:6px 16px;margin:10px 0 16px;font-size:15px}dt{color:var(--mute)}dd{margin:0;text-align:right;overflow-wrap:anywhere}
code{font-family:ui-monospace,Menlo,Consolas,monospace;font-size:.92em;overflow-wrap:anywhere}
.toast{position:fixed;left:16px;right:16px;bottom:calc(env(safe-area-inset-bottom,0px) + 84px);max-width:460px;margin:0 auto;padding:13px 16px;border-radius:14px;background:var(--ink);color:var(--card);font-size:15px;font-weight:600;text-align:center}
.toast.bad{background:var(--bad-bg);color:var(--bad)}
/* Busur ikut terlihat saat menggeser ke langkah 2 dan 3 */
@media(min-height:740px){.dialcard{position:sticky;top:8px;z-index:1;padding:12px 18px;box-shadow:0 -12px 0 var(--bg),0 10px 18px -12px rgba(0,0,0,.35)}.dialcard .dial{max-width:270px}}
@media(min-width:520px){.power{grid-template-columns:1fr 1fr}}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
</style>
</head>
<body>
<div class="wrap">
<header>
  <svg class="logo" viewBox="0 0 32 32" aria-hidden="true"><rect width="32" height="32" rx="8" fill="#17211e"/><path d="M6 21a10 10 0 0 1 10-10" fill="none" stroke="#f0a92b" stroke-width="4"/><path d="M16 11a10 10 0 0 1 10 10" fill="none" stroke="#8aa6f5" stroke-width="4"/><path d="M16 21l-4-6" stroke="#fff" stroke-width="3" stroke-linecap="round"/><circle cx="16" cy="21" r="2.6" fill="#fff"/></svg>
  <div><h1 id="title">&nbsp;</h1><p id="name">&nbsp;</p></div>
  <p id="link" role="status">Menghubungkan</p>
</header>
<p class="alert" id="offline" hidden>Alat tidak merespons. Cek listriknya, dan pastikan HP di WiFi yang sama. Mencoba lagi otomatis.</p>
<nav aria-label="Menu">
  <button type="button" data-tab="control" aria-current="page">Kontrol</button>
  <button type="button" data-tab="calibrate">Kalibrasi</button>
  <button type="button" data-tab="settings">Setelan</button>
</nav>

<main>
<section id="tab-control">
  <div class="power" role="group" aria-label="Lampu">
    <button type="button" class="on" data-switch="on" disabled>Nyala</button>
    <button type="button" class="off" data-switch="off" disabled>Mati</button>
  </div>
  <p class="status" id="last" role="status"></p>
</section>

<section id="tab-calibrate" hidden>
  <div class="card dialcard">
    <svg class="dial" viewBox="0 -8 240 144" role="img" aria-labelledby="dialText">
      <title id="dialText">Busur gerak servo</title>
      <path d="M20 118a100 100 0 0 1 200 0" fill="none" stroke="var(--soft)" stroke-width="16"/>
      <path id="arcOff" fill="none" stroke="var(--off)" stroke-width="16"/>
      <path id="arcOn" fill="none" stroke="var(--on)" stroke-width="16"/>
      <g id="ticks" stroke="var(--mute)" stroke-width="1.2"></g>
      <text x="20" y="133">0</text><text x="120" y="3">90</text><text x="220" y="133">180</text>
      <g class="needle" id="needle"><path d="M120 118V30" stroke="var(--ink)" stroke-width="5" stroke-linecap="round"/></g>
      <circle cx="120" cy="118" r="9" fill="var(--ink)"/>
    </svg>
    <p class="legend"><span><i style="background:var(--on)"></i>Tekan nyala: <b id="angleOn"></b></span><span><i style="background:var(--off)"></i>Tekan mati: <b id="angleOff"></b></span></p>
  </div>

  <div class="card step">
    <h2><span>1.</span> Posisi tengah</h2>
    <p class="mute">Lengan harus diam di tengah dan tidak menyentuh saklar. Servo ikut bergerak saat angkanya diubah.</p>
    <div data-adjust="neutral" data-unit="°" data-label="posisi tengah"></div>
  </div>

  <div class="card step">
    <h2><span>2.</span> Tekanan nyala</h2>
    <p class="mute">Mulai dari saklar posisi mati. Makin besar angkanya, makin dalam saklar ditekan.</p>
    <div data-adjust="onPress" data-unit="°" data-label="tekanan nyala"></div>
    <button type="button" class="btn on test" data-test="on">Tes nyalakan</button>
    <div class="ask" data-ask="on" hidden><p>Saklarnya pindah ke nyala?</p><div class="row">
      <button type="button" class="btn" data-more="on">Belum, tambah tekanan</button>
      <button type="button" class="btn" data-less="on">Terlalu keras</button>
      <button type="button" class="btn" data-fit="on">Pas</button></div></div>
  </div>

  <div class="card step">
    <h2><span>3.</span> Tekanan mati</h2>
    <p class="mute">Mulai dari saklar posisi nyala. Angkanya boleh beda dari sisi nyala.</p>
    <div data-adjust="offPress" data-unit="°" data-label="tekanan mati"></div>
    <button type="button" class="btn off test" data-test="off">Tes matikan</button>
    <div class="ask" data-ask="off" hidden><p>Saklarnya pindah ke mati?</p><div class="row">
      <button type="button" class="btn" data-more="off">Belum, tambah tekanan</button>
      <button type="button" class="btn" data-less="off">Terlalu keras</button>
      <button type="button" class="btn" data-fit="off">Pas</button></div></div>
  </div>

  <div class="card step">
    <h2><span>4.</span> Arah dan lama menekan</h2>
    <p class="mute">Centang kalau tes nyalakan malah mematikan lampu.</p>
    <label class="check"><input type="checkbox" id="reversed"> Tukar arah nyala dan mati</label>
    <p class="mute" style="margin:16px 0 10px">Lama menekan. Saklar keras biasanya butuh lebih lama.</p>
    <div data-adjust="holdMs" data-unit="ms" data-label="lama menekan"></div>
  </div>

  <div class="savebar" id="savebar" hidden>
    <p>Belum disimpan</p>
    <button type="button" class="btn" id="calCancel">Batalkan</button>
    <button type="button" class="btn on" id="calSave">Simpan</button>
  </div>
  <button type="button" class="btn" id="calReset">Pakai nilai bawaan</button>
</section>

<section id="tab-settings" hidden>
  <form class="card" id="form">
    <h2>Alat</h2>
    <label class="field">Judul halaman<input name="title" maxlength="32" autocomplete="off" required></label>
    <p class="mute" style="margin-top:6px">Bebas diganti, misalnya Saklar Kamar.</p>
    <label class="field">Nama alat<input name="name" maxlength="24" pattern="[A-Za-z0-9]([A-Za-z0-9\-]*[A-Za-z0-9])?" title="Huruf, angka, dan strip" autocapitalize="none" autocomplete="off" required></label>
    <p class="mute" style="margin-top:6px">Dipakai buat alamat <code id="hostHint"></code> dan ID di MQTT.</p>
    <label class="field"><span id="webPassLabel">Password halaman ini</span><input name="webPass" type="password" maxlength="64" autocomplete="new-password"></label>
    <p class="mute" style="margin-top:6px">Username saat diminta login: <code>admin</code></p>
    <label class="check" id="clearRow" hidden><input type="checkbox" name="clearWebPass"> Hapus password</label>

    <h2 style="margin-top:26px">MQTT</h2>
    <p class="mute">Boleh dilewati. Dipakai kalau saklar mau dikontrol dari panel lain, Home Assistant, atau dari luar rumah.</p>
    <label class="check" style="margin-top:8px"><input type="checkbox" name="mqttOn"> Pakai MQTT</label>
    <div id="mqttFields" hidden>
      <div class="two">
        <label class="field">Alamat broker<input name="mqttHost" maxlength="100" placeholder="192.168.1.10" autocapitalize="none" autocomplete="off" spellcheck="false"></label>
        <label class="field">Port<input name="mqttPort" inputmode="numeric" maxlength="5"></label>
      </div>
      <label class="field">Username<input name="mqttUser" maxlength="64" autocapitalize="none" autocomplete="off" spellcheck="false"></label>
      <label class="field"><span id="mqttPassLabel">Password</span><input name="mqttPass" type="password" maxlength="128" autocomplete="new-password"></label>
      <label class="field">Awalan topic<input name="mqttPrefix" maxlength="48" autocapitalize="none" autocomplete="off" spellcheck="false"></label>
      <p class="mute" style="margin-top:10px">Topic perintah: <code id="topicHint"></code><br><span id="mqttState"></span></p>
    </div>
    <p class="alert" id="formError" role="alert" style="margin:16px 0 0" hidden></p>
    <button type="submit" class="btn main" style="width:100%;margin-top:18px">Simpan setelan</button>
  </form>
  <div class="card">
    <h2>Info</h2>
    <dl><dt>WiFi</dt><dd id="iSsid"></dd><dt>Sinyal</dt><dd id="iRssi"></dd><dt>Alamat IP</dt><dd id="iIp"></dd><dt>Nyala selama</dt><dd id="iUp"></dd><dt>Versi</dt><dd id="iVer"></dd></dl>
    <div class="row">
      <button type="button" class="btn" id="restart">Restart alat</button>
      <button type="button" class="btn" id="wifiReset">Ganti WiFi</button>
    </div>
  </div>
</section>
</main>
</div>
<div class="toast" id="toast" role="status" hidden></div>

<script>
'use strict';
const $=id=>document.getElementById(id),$$=s=>[...document.querySelectorAll(s)];
const LIMIT={neutral:[20,160,1],holdMs:[50,2000,50]};
let S=null,D=null,dirty=false,tab='control',pending=0,misses=0,filled=false;

// ── Komunikasi ke alat ──
async function api(path,body){
  const o={cache:'no-store'};
  if(body){o.method='POST';o.body=new URLSearchParams(body)}
  let r;
  pending++;
  try{r=await fetch('/api/'+path,o)}
  catch(e){misses++;$('offline').hidden=misses<2;throw new Error('Alat tidak merespons')}
  finally{pending--}
  misses=0;$('offline').hidden=true;
  const d=await r.json().catch(()=>({error:'Jawaban alat tidak bisa dibaca'}));
  if(!r.ok||!d.ok)throw new Error(d.error||'Gagal, kode '+r.status);
  if(d.cal)take(d);
  return d;
}
function take(d){S=d;if(!dirty)D={...d.cal};render()}
let toastT;
function toast(t,bad){clearTimeout(toastT);$('toast').textContent=t;$('toast').className='toast'+(bad?' bad':'');$('toast').hidden=false;toastT=setTimeout(()=>$('toast').hidden=true,bad?6000:2600)}
const run=f=>async e=>{try{await f(e)}catch(x){toast(x.message,true)}};

// ── Hitungan sudut: sama persis dengan calibration.h ──
const down=on=>on!==D.reversed;
const limit=on=>Math.min(90,down(on)?D.neutral:180-D.neutral);
const angle=on=>{const p=on?D.onPress:D.offPress;return Math.min(180,Math.max(0,down(on)?D.neutral-p:D.neutral+p))};
const range=k=>k==='onPress'?[1,limit(true),1]:k==='offPress'?[1,limit(false),1]:LIMIT[k];

// ── Busur ──
const pt=(a,r)=>{const t=a*Math.PI/180;return (120-r*Math.cos(t)).toFixed(2)+' '+(118-r*Math.sin(t)).toFixed(2)};
const arc=(a,b)=>{const[x,y]=a<b?[a,b]:[b,a];return 'M'+pt(x,100)+'A100 100 0 0 1 '+pt(y,100)};
$('ticks').innerHTML=Array.from({length:19},(_,i)=>'<path d="M'+pt(i*10,i%9?87:84)+'L'+pt(i*10,90)+'"/>').join('');
let needleT;
function needle(a){$('needle').style.transform='rotate('+(a-90)+'deg)'}
function swing(on){clearTimeout(needleT);needle(angle(on));needleT=setTimeout(()=>needle(D.neutral),D.holdMs)}

// ── Pengatur angka ──
$$('[data-adjust]').forEach(b=>{
  const k=b.dataset.adjust,l=b.dataset.label;
  b.innerHTML='<div class="adjust"><button type="button" class="btn" aria-label="Kurangi '+l+'">−</button><output></output><button type="button" class="btn" aria-label="Tambah '+l+'">+</button></div><input type="range" aria-label="Geser '+l+'">';
  const[m,p]=b.querySelectorAll('button');
  m.onclick=()=>change(k,D[k]-range(k)[2]);p.onclick=()=>change(k,D[k]+range(k)[2]);
  b.querySelector('input').oninput=e=>change(k,Number(e.target.value));
});
function change(k,v){
  if(!D)return;
  const[lo,hi]=range(k);
  D[k]=Math.min(hi,Math.max(lo,v));
  fit();mark();
  if(k==='neutral'){needle(D.neutral);moveNeutral()}
}
function fit(){D.onPress=Math.min(D.onPress,limit(true));D.offPress=Math.min(D.offPress,limit(false))}
function mark(){dirty=JSON.stringify(D)!==JSON.stringify(S.cal);render()}
let moving=false,nextMove=null;
async function moveNeutral(){ // satu perintah sekali jalan, posisi terakhir pasti terkirim
  nextMove=D.neutral;
  if(moving)return;
  moving=true;
  try{while(nextMove!==null){const n=nextMove;nextMove=null;await api('calibration/neutral',{neutral:n})}}
  catch(x){nextMove=null;toast(x.message,true)}
  finally{moving=false}
}

// ── Tes tekanan ──
const form=()=>({...D,reversed:D.reversed?1:0});
const test=async on=>{const s=on?'on':'off';swing(on);await api('calibration/test',{...form(),state:s});$$('[data-ask]').forEach(a=>a.hidden=a.dataset.ask!==s)};
$$('[data-test]').forEach(b=>b.onclick=run(()=>test(b.dataset.test==='on')));
$$('[data-more]').forEach(b=>b.onclick=run(async()=>{
  const on=b.dataset.more==='on',k=on?'onPress':'offPress';
  if(D[k]>=limit(on)){toast('Tekanan sudah maksimal. Dekatkan servo ke saklar atau pakai lengan yang lebih panjang.',true);return}
  change(k,D[k]+3);await test(on);
}));
$$('[data-less]').forEach(b=>b.onclick=()=>{
  const on=b.dataset.less==='on';change(on?'onPress':'offPress',(on?D.onPress:D.offPress)-3);
  toast('Dikurangi 3°. Balikkan saklarnya dulu, lalu tes lagi.');
});
$$('[data-fit]').forEach(b=>b.onclick=()=>{b.closest('.ask').hidden=true;toast(dirty?'Sip. Jangan lupa tekan Simpan.':'Sip, sudah pas.')});
$('reversed').onchange=e=>{D.reversed=e.target.checked;fit();mark()};
$('calSave').onclick=run(async()=>{const d=form();const r=await api('calibration',d);dirty=false;take(r);$$('[data-ask]').forEach(a=>a.hidden=true);toast('Kalibrasi tersimpan')});
$('calCancel').onclick=run(async()=>{dirty=false;D={...S.cal};render();needle(D.neutral);await moveNeutral()});
$('calReset').onclick=()=>{D={...S.defaults};mark();needle(D.neutral);moveNeutral();toast(dirty?'Nilai bawaan dipasang. Tekan Simpan kalau cocok.':'Sudah memakai nilai bawaan.')};

// ── Kontrol ──
$$('[data-switch]').forEach(b=>b.onclick=run(async()=>{await api('switch',{state:b.dataset.switch})}));

// ── Setelan ──
const F=$('form').elements;
function fill(){F.title.value=S.title;F.name.value=S.name;F.mqttOn.checked=S.mqtt.on;F.mqttHost.value=S.mqtt.host;F.mqttPort.value=S.mqtt.port;F.mqttUser.value=S.mqtt.user;F.mqttPrefix.value=S.mqtt.prefix;F.webPass.value=F.mqttPass.value='';F.clearWebPass.checked=false;hints()}
function hints(){
  $('hostHint').textContent='http://'+(F.name.value||'nama').toLowerCase()+'.local';
  $('topicHint').textContent=F.mqttPrefix.value+'/'+F.name.value+'/cmd';
  $('mqttFields').hidden=!F.mqttOn.checked;
}
$('form').oninput=hints;
$('form').onsubmit=async e=>{
  e.preventDefault();$('formError').hidden=true;
  const old=S.name,b={title:F.title.value,name:F.name.value,mqttOn:F.mqttOn.checked?1:0,mqttHost:F.mqttHost.value,mqttPort:F.mqttPort.value,mqttUser:F.mqttUser.value,mqttPrefix:F.mqttPrefix.value,webPass:F.webPass.value,mqttPass:F.mqttPass.value,clearWebPass:F.clearWebPass.checked?1:0};
  try{const d=await api('settings',b);fill();toast(d.name!==old?'Tersimpan. Alat restart, alamat barunya '+d.wifi.host:'Setelan tersimpan')}
  catch(x){$('formError').textContent=x.message;$('formError').hidden=false}
};
$('restart').onclick=run(async()=>{await api('restart',{ok:1});toast('Alat sedang restart')});
$('wifiReset').onclick=run(async()=>{if(!confirm('Hapus WiFi yang tersimpan? Alat akan membuat WiFi bernama '+S.name+' buat disetel ulang.'))return;await api('wifi/reset',{ok:1});toast('Sambungkan HP ke WiFi '+S.name)});

// ── Gambar layar ──
function render(){
  if(!S)return;
  document.title=S.title;
  $('title').textContent=S.title;$('name').textContent=S.name;
  $('link').textContent=S.mqtt.on?(S.mqtt.connected?'MQTT tersambung':'MQTT belum tersambung'):'Tersambung';
  $$('[data-switch]').forEach(b=>{b.disabled=false;b.setAttribute('aria-pressed',S.state===b.dataset.switch)});
  $('last').textContent=S.state?'Perintah terakhir: '+(S.state==='on'?'nyala':'mati')+', dari '+S.source+'.':'Belum ada perintah sejak alat dinyalakan.';
  $$('[data-adjust]').forEach(b=>{
    const k=b.dataset.adjust,[lo,hi,st]=range(k),[m,p]=b.querySelectorAll('button'),i=b.querySelector('input');
    b.querySelector('output').innerHTML=D[k]+(b.dataset.unit==='ms'?'<small>ms</small>':'°');
    i.min=lo;i.max=hi;i.step=st;i.value=D[k];m.disabled=D[k]<=lo;p.disabled=D[k]>=hi;
  });
  $('reversed').checked=D.reversed;
  $('arcOn').setAttribute('d',arc(D.neutral,angle(true)));$('arcOff').setAttribute('d',arc(D.neutral,angle(false)));
  $('angleOn').textContent=angle(true)+'°';$('angleOff').textContent=angle(false)+'°';
  $('dialText').textContent='Tengah '+D.neutral+' derajat, tekan nyala '+angle(true)+', tekan mati '+angle(false);
  if(!S.busy)needle(D.neutral);
  $('savebar').hidden=!dirty;
  $('webPassLabel').textContent=S.hasWebPass?'Ganti password halaman ini (kosongkan kalau tidak diganti)':'Password halaman ini (boleh kosong)';
  $('mqttPassLabel').textContent=S.mqtt.hasPass?'Ganti password (kosongkan kalau tidak diganti)':'Password';
  $('clearRow').hidden=!S.hasWebPass;
  $('mqttState').textContent=S.mqtt.on?(S.mqtt.connected?'Status: tersambung':'Status: belum tersambung, mencoba lagi otomatis'):'';
  $('iSsid').textContent=S.wifi.ssid;$('iRssi').textContent=S.wifi.rssi+' dBm'+(S.wifi.rssi>-67?' (bagus)':S.wifi.rssi>-78?' (cukup)':' (lemah)');
  $('iIp').textContent=S.wifi.ip;$('iVer').textContent=S.version;
  const u=S.uptime,h=Math.floor(u/3600);$('iUp').textContent=h>=24?Math.floor(h/24)+' hari '+h%24+' jam':h?h+' jam '+Math.floor(u%3600/60)+' mnt':Math.floor(u/60)+' mnt';
  if(!filled){filled=true;fill()}
}
$$('[data-tab]').forEach(b=>b.onclick=()=>{
  tab=b.dataset.tab;
  $$('[data-tab]').forEach(x=>x===b?x.setAttribute('aria-current','page'):x.removeAttribute('aria-current'));
  ['control','calibrate','settings'].forEach(t=>$('tab-'+t).hidden=t!==tab);
  if(tab==='settings'&&S)fill();
  scrollTo(0,0);
});
addEventListener('beforeunload',e=>{if(dirty)e.preventDefault()});
(async function poll(){
  if(!document.hidden&&!pending)await api('state').catch(()=>{if(!S)$('link').textContent='Tidak tersambung'});
  setTimeout(poll,3000);
})();
</script>
</body>
</html>
)HTML";
