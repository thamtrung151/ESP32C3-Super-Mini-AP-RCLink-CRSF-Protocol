#pragma once

#include <pgmspace.h>

namespace rclink {

static const char WEB_HTML[] PROGMEM = R"RCLINK(<!doctype html>
<html lang="vi">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="theme-color" content="#090c10">
<title>C3_RCLink · CRSF</title>
<link rel="icon" href="data:,">
<link rel="stylesheet" href="/app.css">
<script src="/app.js" defer></script>
</head>
<body>
<div class="transmitter">
 <div class="neon-strip" aria-hidden="true"></div>
 <header>
  <div class="brand-mark" aria-hidden="true">
   <svg viewBox="0 0 24 24"><path d="M5 12a7 7 0 0 1 14 0M8.5 12a3.5 3.5 0 0 1 7 0M12 12v7M9 19h6"/></svg>
  </div>
  <div class="brand">
   <strong>C3_RCLink</strong>
   <span>CRSF 420K · MODE 2</span>
  </div>
  <div class="telem-bar" aria-label="Telemetry">
   <div class="rf-box" id="telem-rf" data-level="none" aria-label="Link Quality and RSSI">
    <span class="rf-item"><small>LQ</small><b id="rf-lq">--%</b></span>
    <i></i>
    <span class="rf-item"><small>RSSI</small><b id="rf-rssi">--dBm</b></span>
   </div>
   <span class="telem-pill" id="telem-batt" data-level="none">--.-V</span>
   <span class="telem-pill" id="telem-mode" data-fc="0">NO FC</span>
  </div>
  <div id="link-state" role="status" aria-live="polite" data-state="connecting"><i></i><span>Connecting</span></div>
  <button id="fullscreen" aria-label="Fullscreen">
   <svg viewBox="0 0 24 24"><path d="M8 3H3v5m13-5h5v5M3 16v5h5m13-5v5h-5"/></svg>
  </button>
 </header>

 <main id="controller" aria-label="CRSF RC transmitter">
  <section class="channel" aria-label="Left controls">
   <div class="slider-head">
    <label for="aux0">AUX 7 · CH11</label>
    <div class="aux-amount">
     <input id="aux-value0" class="aux-value" type="text" inputmode="numeric" maxlength="3" value="0" aria-label="AUX 7 (%)" disabled>
     <span>%</span>
    </div>
   </div>
   <input id="aux0" class="aux-slider" type="range" min="0" max="100" step="1" value="0" aria-label="AUX 7 Slider" disabled>

   <div class="button-row">
    <button class="control-button btn-arm" id="btn-arm" data-btn="arm" aria-label="ARM CH5" aria-pressed="false" disabled>
     <span class="btn-main">A</span>
     <small class="btn-sub" id="sub-arm">ARM</small>
     <kbd>1</kbd>
    </button>
    <button class="control-button btn-mode" id="btn-mode" data-btn="mode" data-pos="0" aria-label="MODE CH6 3-pos" disabled>
     <span class="btn-main">B</span>
     <small class="btn-sub" id="sub-mode">M1</small>
     <span class="pos-dots" aria-hidden="true"><i></i><i></i><i></i></span>
     <kbd>2</kbd>
    </button>
    <button class="control-button" data-btn="aux3" data-bit="0" aria-label="AUX3 CH7" aria-pressed="false" disabled>
     <span class="btn-main">C</span>
     <small class="btn-sub">CH7</small>
     <kbd>3</kbd>
    </button>
   </div>

   <div class="stick-wrap">
    <div class="stick-label">
     <span>L · THR / YAW</span>
     <span class="stick-readout" id="readout0">T 0% <i></i> Y 0</span>
    </div>
    <div class="stick stick-thr" data-stick="0" role="group" aria-label="Throttle and Yaw joystick" tabindex="0">
     <div class="stick-ring ring-one"></div>
     <div class="stick-ring ring-two"></div>
     <div class="crosshair horizontal"></div>
     <div class="crosshair vertical"></div>
     <div class="thr-track" aria-hidden="true"><div class="thr-fill" id="thr-fill"></div></div>
     <span class="key key-up">W</span>
     <span class="key key-left">A</span>
     <span class="key key-down">S</span>
     <span class="key key-right">D</span>
     <div class="thumb"><span></span></div>
    </div>
   </div>
  </section>

  <section class="channel" aria-label="Right controls">
   <div class="slider-head">
    <label for="aux1">AUX 8 · CH12</label>
    <div class="aux-amount">
     <input id="aux-value1" class="aux-value" type="text" inputmode="numeric" maxlength="3" value="0" aria-label="AUX 8 (%)" disabled>
     <span>%</span>
    </div>
   </div>
   <input id="aux1" class="aux-slider" type="range" min="0" max="100" step="1" value="0" aria-label="AUX 8 Slider" disabled>

   <div class="button-row">
    <button class="control-button" data-btn="aux4" data-bit="1" aria-label="AUX4 CH8" aria-pressed="false" disabled>
     <span class="btn-main">D</span>
     <small class="btn-sub">CH8</small>
     <kbd>4</kbd>
    </button>
    <button class="control-button" data-btn="aux5" data-bit="2" aria-label="AUX5 CH9" aria-pressed="false" disabled>
     <span class="btn-main">E</span>
     <small class="btn-sub">CH9</small>
     <kbd>5</kbd>
    </button>
    <button class="control-button" data-btn="aux6" data-bit="3" aria-label="AUX6 CH10" aria-pressed="false" disabled>
     <span class="btn-main">F</span>
     <small class="btn-sub">CH10</small>
     <kbd>6</kbd>
    </button>
   </div>

   <div class="stick-wrap">
    <div class="stick-label">
     <span>R · ROLL / PITCH</span>
     <span class="stick-readout" id="readout1">R 0 <i></i> P 0</span>
    </div>
    <div class="stick" data-stick="1" role="group" aria-label="Roll and Pitch joystick" tabindex="0">
     <div class="stick-ring ring-one"></div>
     <div class="stick-ring ring-two"></div>
     <div class="crosshair horizontal"></div>
     <div class="crosshair vertical"></div>
     <span class="key key-up">↑</span>
     <span class="key key-left">←</span>
     <span class="key key-down">↓</span>
     <span class="key key-right">→</span>
     <div class="thumb"><span></span></div>
    </div>
   </div>
  </section>
 </main>

 <footer>
  <span id="footer-info">C3_RCLINK · AETR1234 · 192.168.4.1</span>
  <span class="footer-indicator" aria-hidden="true"><i></i><i></i><i></i></span>
 </footer>
</div>
</body>
</html>)RCLINK";

static const char WEB_CSS[] PROGMEM = R"RCLINK(:root{
 color-scheme:dark;
 --bg:#090c10;
 --panel:#10151c;
 --line:#252e39;
 --text:#e8edf2;
 --muted:#7d8b9b;
 --cyan:#75e1f2;
 --warn:#dfb679;
 --arm:#ff6b6b;
 --joy-size:clamp(132px,min(34vw,46dvh),286px);
 font-family:Bahnschrift,"Segoe UI",Arial,sans-serif;
}
*{box-sizing:border-box}
body{
 margin:0;
 background:var(--bg);
 color:var(--text);
 height:100vh;
 height:100dvh;
 overflow:hidden;
 -webkit-user-select:none;
 user-select:none;
 -webkit-tap-highlight-color:transparent;
 touch-action:none;
}
button,input{font:inherit}
button{color:inherit;cursor:pointer}
button:focus-visible,.stick:focus-visible,input:focus-visible{outline:2px solid var(--cyan);outline-offset:4px}

.transmitter{
 position:relative;
 isolation:isolate;
 display:flex;
 flex-direction:column;
 max-width:1200px;
 height:100%;
 margin:auto;
 padding:env(safe-area-inset-top) max(20px,env(safe-area-inset-right)) env(safe-area-inset-bottom) max(20px,env(safe-area-inset-left));
 background:radial-gradient(ellipse at 50% -10%,#18243166,transparent 65%);
}
.neon-strip{
 position:absolute;
 top:0;left:0;right:0;
 height:3px;
 background:linear-gradient(90deg,#5477ff,#6ee3f2 30%,#a2b4ff 65%,#a17af5);
 box-shadow:0 0 15px #6ee3f233;
}
body.armed .neon-strip{
 background:linear-gradient(90deg,#ff5a5a,#ff9b54 50%,#ff5a5a);
 box-shadow:0 0 16px #ff5a5a55;
}

header{
 display:flex;
 align-items:center;
 gap:10px;
 padding:16px 2px 14px;
 border-bottom:1px solid var(--line);
 flex-shrink:0;
}
.brand-mark{
 width:30px;height:30px;
 display:grid;place-items:center;
 border:1px solid #48656d;
 border-radius:7px;
 color:var(--cyan);
 flex-shrink:0;
}
svg{width:20px;height:20px;fill:none;stroke:currentColor;stroke-width:1.5;stroke-linecap:round;stroke-linejoin:round}
.brand{display:grid;gap:3px;min-width:0}
.brand strong{font-size:17px;font-weight:550;letter-spacing:.2px;white-space:nowrap}
.brand>span{font-size:8px;letter-spacing:1.8px;color:var(--muted);white-space:nowrap}

.telem-bar{
 display:flex;
 align-items:center;
 gap:8px;
 margin-left:auto;
}
.rf-box{
 display:flex;
 align-items:center;
 gap:10px;
 padding:5px 12px;
 border:1px solid #324455;
 border-radius:7px;
 background:linear-gradient(#161f29,#10161e);
 box-shadow:inset 0 1px #ffffff08,0 2px 6px #0005;
 white-space:nowrap;
}
.rf-box>i{height:18px;border-left:1px solid #2b3a48}
.rf-item{display:flex;align-items:baseline;gap:5px}
.rf-item small{font-size:9px;letter-spacing:1.1px;color:var(--muted)}
.rf-item b{font-size:15px;font-weight:600;font-variant-numeric:tabular-nums;letter-spacing:.3px;color:#9fb0c0}
.rf-box[data-level=ok]{border-color:#355964;box-shadow:inset 0 0 12px #75e1f212,0 2px 6px #0005}
.rf-box[data-level=ok] .rf-item b{color:var(--cyan)}
.rf-box[data-level=warn]{border-color:#695434;background:linear-gradient(#231e16,#17140f)}
.rf-box[data-level=warn] .rf-item b{color:var(--warn)}
.rf-box[data-level=crit]{border-color:#74353a;background:linear-gradient(#29161a,#1b1013)}
.rf-box[data-level=crit] .rf-item b{color:var(--arm)}
.telem-pill{
 padding:6px 9px;
 border:1px solid #2b3847;
 border-radius:6px;
 background:#111922;
 font-size:12px;
 font-variant-numeric:tabular-nums;
 letter-spacing:.5px;
 color:#9fb0c0;
 white-space:nowrap;
}
#telem-batt[data-level=ok]{color:var(--cyan);border-color:#355964}
#telem-batt[data-level=warn]{color:var(--warn);border-color:#695434}
#telem-batt[data-level=crit]{color:var(--arm);border-color:#74353a;background:#261418}
#telem-mode[data-fc="1"]{color:#d5e4f0;border-color:#3a4c5e}

#link-state{
 display:flex;
 align-items:center;
 gap:7px;
 margin-left:6px;
 font-size:11px;
 letter-spacing:.3px;
 color:var(--muted);
 white-space:nowrap;
}
#link-state>i{width:5px;height:5px;border-radius:50%;background:#8491a1;flex-shrink:0}
#link-state[data-state=live]{color:var(--cyan)}
#link-state[data-state=live]>i{background:var(--cyan);box-shadow:0 0 8px #75e1f255}
#link-state[data-state=busy]{color:var(--warn)}
#link-state[data-state=busy]>i{background:var(--warn)}
#link-state[data-state=offline]{color:#c99a9a}
#link-state[data-state=offline]>i{background:#c99a9a}
#fullscreen{border:0;background:transparent;display:grid;place-items:center;padding:6px;margin-left:2px;color:#a5b1bd}

#controller{
 display:grid;
 grid-template-columns:1fr 1fr;
 gap:clamp(22px,8vw,140px);
 flex:1;
 min-height:0;
 padding:clamp(16px,3.5dvh,38px) clamp(0px,2vw,20px) 0;
}
.channel{display:flex;flex-direction:column;justify-content:flex-end;min-width:0}

.slider-head{display:flex;justify-content:space-between;align-items:center;margin:0 4px 6px}
.slider-head>label{font-size:10px;letter-spacing:1.6px;color:var(--muted)}
.aux-amount{display:flex;align-items:center;gap:3px;font-size:11px;color:var(--muted)}
.aux-value{
 width:42px;padding:2px 4px;
 border:1px solid #354455;border-radius:4px;
 background:#141c26;color:#e0e9f2;
 font:inherit;font-size:14px;font-variant-numeric:tabular-nums;text-align:right;
}
.aux-value:focus{outline:1px solid #7ae4fa}
.aux-value:disabled{opacity:.55}
.aux-slider{
 --fill:0%;
 -webkit-appearance:none;appearance:none;
 width:100%;height:26px;margin:0;
 background:transparent;cursor:ew-resize;touch-action:none;
}
.aux-slider::-webkit-slider-runnable-track{height:4px;border-radius:3px;background:linear-gradient(to right,#6cbacb var(--fill),#293440 var(--fill))}
.aux-slider::-webkit-slider-thumb{-webkit-appearance:none;width:20px;height:26px;border:1px solid #657b89;border-radius:4px;background:linear-gradient(90deg,#27333e,#3d4c59 50%,#27333e);margin-top:-11px;box-shadow:0 2px 5px #0008}
.aux-slider::-moz-range-track{height:4px;border-radius:3px;background:#293440}
.aux-slider::-moz-range-progress{height:4px;background:#6cbacb}
.aux-slider::-moz-range-thumb{width:18px;height:24px;border:1px solid #657b89;border-radius:4px;background:#344552}

.button-row{
 display:grid;
 grid-template-columns:repeat(3,1fr);
 gap:10px;
 margin-top:clamp(10px,2.5dvh,24px);
}
.control-button{
 position:relative;
 display:flex;
 flex-direction:column;
 align-items:center;
 justify-content:center;
 gap:1px;
 min-height:52px;
 padding:4px 2px;
 background:linear-gradient(#1b232d,#141b23);
 border:1px solid #34414f;
 border-radius:7px;
 box-shadow:inset 0 1px #ffffff07,0 3px 5px #0003;
 touch-action:none;
 transition:background .1s,border-color .1s,box-shadow .1s;
}
.control-button .btn-main{font-size:16px;font-weight:550;letter-spacing:.8px;color:#c8d3df;line-height:1.05}
.control-button .btn-sub{font-size:8px;letter-spacing:1.1px;color:#738494;line-height:1}
.control-button kbd{display:none;position:absolute;top:4px;right:6px;font:10px "Segoe UI",sans-serif;color:#8ea5b4}
.desktop .control-button kbd{display:block}
.control-button.pressed{background:#203940;border-color:var(--cyan);box-shadow:inset 0 0 16px #75e1f218}
.control-button.pressed .btn-main{color:#b9f5ff}
.control-button.pressed .btn-sub{color:var(--cyan)}

.btn-arm.armed{background:#3a191f;border-color:var(--arm);box-shadow:inset 0 0 18px #ff6b6b28,0 0 10px #ff6b6b22}
.btn-arm.armed .btn-main{color:#ffd0d0}
.btn-arm.armed .btn-sub{color:var(--arm)}
.btn-arm.blocked{background:#3a2c16;border-color:var(--warn)}
.btn-arm.blocked .btn-sub{color:var(--warn)}

.pos-dots{display:flex;gap:4px;margin-top:3px}
.pos-dots i{width:9px;height:2px;border-radius:1px;background:#344452;transition:background .1s}
.btn-mode[data-pos="0"] .pos-dots i:nth-child(1){background:var(--cyan)}
.btn-mode[data-pos="1"] .pos-dots i:nth-child(2){background:var(--warn)}
.btn-mode[data-pos="2"] .pos-dots i:nth-child(3){background:#a98bff}
.btn-mode[data-pos="1"]{border-color:#68573b;background:#24211b}
.btn-mode[data-pos="1"] .btn-sub{color:var(--warn)}
.btn-mode[data-pos="2"]{border-color:#5b4d82;background:#1f1c2b}
.btn-mode[data-pos="2"] .btn-sub{color:#c0aaff}

.control-button:disabled,.aux-slider:disabled{opacity:.42;cursor:default}

.stick-wrap{
 align-self:center;
 width:var(--joy-size);
 margin-top:clamp(12px,2.5dvh,24px);
 padding-top:clamp(10px,1.8dvh,18px);
}
.stick-label{display:flex;justify-content:space-between;align-items:center;margin:0 4px 10px}
.stick-label>span:first-child{font-size:10px;letter-spacing:1px;color:#b6c5d3}
.stick-readout{display:flex;gap:6px;align-items:center;font-size:9px;font-variant-numeric:tabular-nums;letter-spacing:.6px;color:#6f8494}
.stick-readout i{height:8px;border-left:1px solid #3b4c59}

.stick{
 position:relative;
 width:var(--joy-size);
 height:var(--joy-size);
 border:1px solid #3b4855;
 border-radius:50%;
 background:radial-gradient(circle,#171f29,#0c1118 72%);
 box-shadow:inset 0 2px 14px #0008,0 1px #ffffff0a;
 touch-action:none;
 overflow:hidden;
 outline-offset:4px;
}
.stick-ring{position:absolute;inset:13%;border:1px solid #273440;border-radius:50%;pointer-events:none}
.ring-two{inset:27%;border-color:#22303c}
.crosshair{position:absolute;background:#36445288;pointer-events:none}
.crosshair.horizontal{top:50%;left:6%;right:6%;height:1px}
.crosshair.vertical{left:50%;top:6%;bottom:6%;width:1px}

.thr-track{
 position:absolute;
 left:50%;
 top:17%;
 bottom:17%;
 width:3px;
 margin-left:-1.5px;
 background:#22303c;
 border-radius:2px;
 pointer-events:none;
 overflow:hidden;
}
.thr-fill{
 position:absolute;
 left:0;right:0;bottom:0;
 height:0%;
 background:linear-gradient(to top,#4f9aa8,var(--cyan));
}

.thumb{
 position:absolute;
 left:50%;top:50%;
 width:34%;height:34%;
 margin-left:-17%;margin-top:-17%;
 border:1px solid #6e8b99;
 border-radius:50%;
 background:radial-gradient(circle at 45% 35%,#344550,#18242f 75%);
 box-shadow:0 5px 12px #0008,inset 0 1px #c8e8f228;
 display:grid;place-items:center;
 pointer-events:none;
 will-change:transform;
}
.thumb>span{width:20%;height:20%;border:1px solid #7ca9b4;border-radius:50%;box-shadow:0 0 0 6px #11212a55}
.stick.engaged .thumb{border-color:var(--cyan);box-shadow:0 4px 12px #0008,0 0 14px #75e1f215}

.key{position:absolute;z-index:1;display:none;color:#6f8494;font-size:10px;pointer-events:none}
.desktop .key{display:block}
.key-up{top:6px;left:50%;transform:translateX(-50%)}
.key-down{bottom:6px;left:50%;transform:translateX(-50%)}
.key-left{left:8px;top:50%;transform:translateY(-50%)}
.key-right{right:8px;top:50%;transform:translateY(-50%)}
body:not(.live) .stick{opacity:.45}

footer{
 display:flex;
 justify-content:space-between;
 align-items:center;
 flex-shrink:0;
 padding:14px 3px 12px;
 color:#51616e;
 font-size:8px;
 letter-spacing:1.5px;
}
.footer-indicator{display:flex;gap:4px}
.footer-indicator i{width:9px;height:2px;background:#283943}
.footer-indicator i:first-child{background:#587f8d}
body.live .footer-indicator i:first-child{background:var(--cyan)}
body.armed .footer-indicator i:nth-child(2){background:var(--arm)}

@media(max-width:540px){
 .transmitter{padding-left:14px;padding-right:14px}
 header{flex-wrap:wrap;gap:6px 8px;padding-top:12px;padding-bottom:10px}
 .brand strong{font-size:14px}
 .brand>span{display:none}
 #link-state{font-size:10px;margin-left:auto}
 #fullscreen{margin:0;padding:4px}
 .telem-bar{order:10;flex-basis:100%;margin-left:0;gap:6px;padding-top:4px}
 .rf-box{flex:1;justify-content:center;padding:4px 9px;gap:8px}
 .rf-item b{font-size:13px}
 .telem-pill{font-size:11px;padding:4px 7px}
 #controller{gap:18px;padding-top:14px}
 .button-row{gap:6px}
 .control-button{min-height:46px}
 .control-button .btn-main{font-size:15px}
 .stick-label{margin-bottom:8px}
 .stick-label>span:first-child{font-size:9px}
 .stick-readout{font-size:8px;letter-spacing:0}
 .stick-wrap{margin-bottom:clamp(10px,5dvh,48px)}
 footer{font-size:7px;letter-spacing:1px}
}
@media(max-height:480px){
 header{padding:7px 2px;gap:8px;flex-wrap:nowrap}
 .brand strong{font-size:14px}
 .brand>span{display:none}
 .brand-mark{width:26px;height:26px}
 .telem-bar{order:0;flex-basis:auto;margin-left:auto;padding-top:0;gap:6px}
 .rf-box{flex:0 0 auto;padding:3px 9px;gap:8px}
 .rf-box>i{height:14px}
 .rf-item small{font-size:8px}
 .rf-item b{font-size:13px}
 .telem-pill{font-size:11px;padding:3px 7px}
 #link-state{margin-left:4px}
 #controller{padding-top:7px;gap:clamp(28px,12vw,160px)}
 .slider-head{margin-bottom:0}
 .aux-slider{height:22px}
 .button-row{margin-top:5px;gap:8px}
 .control-button{min-height:42px}
 .control-button .btn-main{font-size:14px}
 .stick-wrap{padding-top:4px;margin-top:5px;margin-bottom:0;width:clamp(112px,min(28vw,42dvh),200px)}
 .stick-label{margin-bottom:5px}
 .stick{--joy-size:clamp(112px,min(28vw,42dvh),200px)}
 footer{padding:6px 3px;font-size:7px}
}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
)RCLINK";

static const char WEB_JS[] PROGMEM = R"RCLINK((()=>{
'use strict';
const $=s=>document.querySelector(s);
const statusEl=$('#link-state');
const rfBox=$('#telem-rf');
const rfLqEl=$('#rf-lq');
const rfRssiEl=$('#rf-rssi');
const battEl=$('#telem-batt');
const modeEl=$('#telem-mode');
const footerEl=$('#footer-info');
const armBtn=$('#btn-arm');
const armSub=$('#sub-arm');
const modeBtn=$('#btn-mode');
const modeSub=$('#sub-mode');
const thrFill=$('#thr-fill');

const vi=navigator.language.startsWith('vi');
const words=vi
 ?{connecting:'Đang kết nối',live:'Đã kết nối',busy:'Đang được dùng',offline:'Mất kết nối'}
 :{connecting:'Connecting',live:'Connected',busy:'In use',offline:'Disconnected'};

if(matchMedia('(hover:hover) and (pointer:fine)').matches)document.body.classList.add('desktop');

const pads=[...document.querySelectorAll('.stick')].map(el=>({el,pointer:null,nx:0,ny:0}));
// Left stick initializes at bottom (Throttle 0%, Yaw 0)
pads[0].ny=-1;

const auxToggleBtns=[...document.querySelectorAll('[data-bit]')];
const sliders=[...document.querySelectorAll('.aux-slider')];
const sliderInputs=[...document.querySelectorAll('.aux-value')];
const sliderValues=sliders.map(s=>Number(s.value));
const allButtons=[armBtn,modeBtn,...auxToggleBtns];
const keys=new Set();

// Control state (AETR1234 + AUX)
let thr=0;       // 0..1000 (NO SPRING)
let yaw=0;       // -1000..1000 (spring)
let roll=0;      // -1000..1000 (spring)
let pitch=0;     // -1000..1000 (spring)
let arm=0;       // 0..1 (CH5 toggle)
let mode3=0;     // 0..2 (CH6 3-pos)
let auxMask=0;   // bit0..3 (CH7..CH10 toggles)

let live=false;
let active=!document.hidden;
let ws=null;
let seq=0;
let lastRxMs=0;
let retryTimer=0;
let armWarnTimer=0;
let lq=0;
let rssi=50;

const clamp=(v,lo,hi)=>v<lo?lo:(v>hi?hi:v);

function setStatus(state){
 live=state==='live';
 document.body.classList.toggle('live',live);
 if(statusEl.dataset.state!==state||statusEl.lastElementChild.textContent!==words[state]){
  statusEl.dataset.state=state;
  statusEl.lastElementChild.textContent=words[state];
 }
 for(const el of [...allButtons,...sliders,...sliderInputs])el.disabled=!live;
 if(!live){
  document.body.classList.remove('armed');
  rfBox.dataset.level='none';
  rfLqEl.textContent='--%';
  rfRssiEl.textContent='--dBm';
 }
}

function flashArmBlocked(){
 armBtn.classList.add('blocked');
 armSub.textContent='THR>0';
 clearTimeout(armWarnTimer);
 armWarnTimer=setTimeout(()=>{
  armBtn.classList.remove('blocked');
  render();
 },900);
}

function resetControls(){
 keys.clear();
 thr=0;yaw=0;roll=0;pitch=0;
 arm=0;mode3=0;auxMask=0;
 pads[0].pointer=null;pads[0].nx=0;pads[0].ny=-1;
 pads[1].pointer=null;pads[1].nx=0;pads[1].ny=0;
 sliders.forEach((s,i)=>{
  sliderValues[i]=0;
  s.value='0';
  sliderInputs[i].value='0';
  s.dataset.dragging='false';
 });
 render();
}

function squareToCircle(nx,ny){
 const vx=nx*Math.sqrt(Math.max(0,1-(ny*ny)/2));
 const vy=ny*Math.sqrt(Math.max(0,1-(nx*nx)/2));
 return [vx,vy];
}

function syncKeyboardAxes(){
 const fine=keys.has('ShiftLeft')||keys.has('ShiftRight');
 // Left stick keyboard: W/S smoothly adjust throttle (no spring), A/D = yaw (spring)
 if(pads[0].pointer===null){
  const step=fine?6:18;
  if(keys.has('KeyW'))thr=clamp(thr+step,0,1000);
  if(keys.has('KeyS'))thr=clamp(thr-step,0,1000);
  const yRate=fine?500:1000;
  yaw=((keys.has('KeyD')?1:0)-(keys.has('KeyA')?1:0))*yRate;
  pads[0].nx=yaw/1000;
  pads[0].ny=thr/500-1;
 }
 // Right stick keyboard: Arrow keys = roll/pitch (spring)
 if(pads[1].pointer===null){
  const rRate=fine?500:1000;
  roll=((keys.has('ArrowRight')?1:0)-(keys.has('ArrowLeft')?1:0))*rRate;
  pitch=((keys.has('ArrowUp')?1:0)-(keys.has('ArrowDown')?1:0))*rRate;
  pads[1].nx=roll/1000;
  pads[1].ny=pitch/1000;
 }
}

function render(){
 // Left stick (Throttle non-centering + Yaw spring)
 {
  const pad=pads[0];
  const r=pad.el.clientWidth*0.33;
  const nx=yaw/1000;
  const ny=thr/500-1;
  const [vx,vy]=squareToCircle(nx,ny);
  pad.el.querySelector('.thumb').style.transform=`translate(${(vx*r).toFixed(1)}px,${(-vy*r).toFixed(1)}px)`;
  pad.el.classList.toggle('engaged',pad.pointer!==null||thr>0||yaw!==0);
  const thrPct=Math.round(thr/10);
  thrFill.style.height=thrPct+'%';
  $('#readout0').innerHTML=`T ${thrPct}% <i></i> Y ${Math.round(yaw/10)}`;
 }
 // Right stick (Roll + Pitch spring)
 {
  const pad=pads[1];
  const r=pad.el.clientWidth*0.33;
  const nx=roll/1000;
  const ny=pitch/1000;
  const [vx,vy]=squareToCircle(nx,ny);
  pad.el.querySelector('.thumb').style.transform=`translate(${(vx*r).toFixed(1)}px,${(-vy*r).toFixed(1)}px)`;
  pad.el.classList.toggle('engaged',pad.pointer!==null||roll!==0||pitch!==0);
  $('#readout1').innerHTML=`R ${Math.round(roll/10)} <i></i> P ${Math.round(pitch/10)}`;
 }
 // ARM button A (CH5)
 document.body.classList.toggle('armed',live&&arm===1);
 armBtn.classList.toggle('armed',arm===1);
 armBtn.setAttribute('aria-pressed',String(arm===1));
 if(!armBtn.classList.contains('blocked')){
  armSub.textContent=arm===1?'ARMED':'ARM';
 }
 // MODE button B (CH6 3-pos)
 modeBtn.dataset.pos=String(mode3);
 modeSub.textContent=mode3===0?'M1':(mode3===1?'M2':'M3');
 // AUX3..AUX6 toggle buttons C..F
 auxToggleBtns.forEach(btn=>{
  const bit=Number(btn.dataset.bit);
  const on=(auxMask&(1<<bit))!==0;
  btn.classList.toggle('pressed',on);
  btn.setAttribute('aria-pressed',String(on));
 });
 // Sliders CH11..CH12
 sliders.forEach((s,i)=>{
  s.style.setProperty('--fill',s.value+'%');
  if(document.activeElement!==sliderInputs[i])sliderInputs[i].value=s.value;
 });
}

function updateStickFromPointer(index,event){
 const pad=pads[index];
 const b=pad.el.getBoundingClientRect();
 const r=b.width*0.33;
 const nx=clamp((event.clientX-b.left-b.width/2)/r,-1,1);
 const ny=clamp(-(event.clientY-b.top-b.height/2)/r,-1,1);
 pad.nx=nx;
 pad.ny=ny;
 if(index===0){
  yaw=Math.round(nx*1000);
  thr=Math.round((ny+1)*500);
 }else{
  roll=Math.round(nx*1000);
  pitch=Math.round(ny*1000);
 }
 render();
}

pads.forEach((pad,index)=>{
 pad.el.addEventListener('pointerdown',e=>{
  if(!live||pad.pointer!==null||e.button>0)return;
  e.preventDefault();
  pad.pointer=e.pointerId;
  pad.el.setPointerCapture(e.pointerId);
  updateStickFromPointer(index,e);
  sendControl(true);
 });
 pad.el.addEventListener('pointermove',e=>{
  if(pad.pointer!==e.pointerId)return;
  e.preventDefault();
  updateStickFromPointer(index,e);
 });
 const release=e=>{
  if(pad.pointer!==e.pointerId)return;
  pad.pointer=null;
  if(index===0){
   // Mode 2 left stick: Yaw returns to center, Throttle stays where released (NO SPRING)
   yaw=0;
   pad.nx=0;
  }else{
   // Right stick: Roll and Pitch return to center
   roll=0;pitch=0;
   pad.nx=0;pad.ny=0;
  }
  render();
  sendControl(true);
 };
 for(const t of ['pointerup','pointercancel','lostpointercapture'])pad.el.addEventListener(t,release);
});

function toggleArm(){
 if(!live)return;
 if(arm===0){
  if(thr>50){flashArmBlocked();return;}
  arm=1;
 }else{
  arm=0;
 }
 render();
 sendControl(true);
}

function cycleMode(){
 if(!live)return;
 mode3=(mode3+1)%3;
 render();
 sendControl(true);
}

function toggleAuxBit(bit){
 if(!live)return;
 auxMask^=(1<<bit);
 render();
 sendControl(true);
}

function bindButton(btn,action){
 btn.addEventListener('pointerdown',e=>{
  if(!live||e.button>0)return;
  e.preventDefault();
  btn.blur();
  action();
 });
 btn.addEventListener('keydown',e=>{
  if(!live||e.repeat||e.code!=='Enter')return;
  e.preventDefault();
  action();
 });
}

bindButton(armBtn,toggleArm);
bindButton(modeBtn,cycleMode);
auxToggleBtns.forEach(btn=>bindButton(btn,()=>toggleAuxBit(Number(btn.dataset.bit))));

function setSlider(index,val){
 const clamped=clamp(Math.round(Number(val)||0),0,100);
 sliderValues[index]=clamped;
 sliders[index].value=String(clamped);
 sliderInputs[index].value=String(clamped);
 render();
 sendControl(true);
}

sliders.forEach((s,i)=>{
 s.addEventListener('pointerdown',()=>{s.dataset.dragging=String(live);});
 for(const t of ['pointerup','pointercancel','lostpointercapture'])s.addEventListener(t,()=>{s.dataset.dragging='false';});
 s.addEventListener('input',()=>{
  if(live&&s.dataset.dragging==='true')setSlider(i,s.value);
  else s.value=String(sliderValues[i]);
 });
});

sliderInputs.forEach((inp,i)=>{
 const commit=()=>{
  const txt=inp.value.trim();
  const val=live&&/^\d{1,3}$/.test(txt)?Math.min(100,Number(txt)):sliderValues[i];
  setSlider(i,val);
 };
 inp.addEventListener('change',commit);
 inp.addEventListener('keydown',e=>{
  if(e.key==='Enter'){e.preventDefault();commit();inp.blur();}
  if(e.key==='Escape'){inp.value=String(sliderValues[i]);inp.blur();}
 });
});

const handledKey=/^(Key[WASDX]|Arrow(Up|Down|Left|Right)|Digit[1-6]|Numpad[1-6]|Space|Shift(Left|Right))$/;
addEventListener('keydown',e=>{
 if(!handledKey.test(e.code))return;
 if(e.target instanceof HTMLInputElement&&e.target.classList.contains('aux-value'))return;
 if(e.ctrlKey||e.metaKey||e.altKey)return;
 e.preventDefault();
 if(!live)return;
 if((e.code==='Space'||e.code==='KeyX')&&!e.repeat){
  // Emergency kill: cut throttle to 0% and disarm immediately
  thr=0;arm=0;pads[0].ny=-1;render();sendControl(true);return;
 }
 const m=/^(?:Digit|Numpad)([1-6])$/.exec(e.code);
 if(m){
  if(!e.repeat){
   const n=Number(m[1]);
   if(n===1)toggleArm();
   else if(n===2)cycleMode();
   else toggleAuxBit(n-3);
  }
  return;
 }
 keys.add(e.code);
});
addEventListener('keyup',e=>{
 if(!handledKey.test(e.code))return;
 keys.delete(e.code);
 if(live){syncKeyboardAxes();render();}
});
document.addEventListener('contextmenu',e=>{if(e.target.closest('.stick,.control-button'))e.preventDefault();});

function updateTelemetryUI(d){
 if(typeof d.lq==='number')lq=d.lq;
 if(typeof d.rs==='number')rssi=d.rs;
 if(d.blk===1){
  arm=0;
  flashArmBlocked();
 }else if(typeof d.arm==='number'&&d.arm!==arm&&d.arm===0){
  arm=0;
 }
 const fcAlive=d.fc===1;
 modeEl.dataset.fc=fcAlive?'1':'0';
 modeEl.textContent=fcAlive?(d.fm||'FC OK'):'NO FC';
 if(fcAlive&&typeof d.v==='number'&&d.v>=0){
  const v=d.v/10;
  const cells=d.v<46?1:(d.v<90?2:(d.v<134?3:(d.v<178?4:6)));
  const perCell=v/cells;
  battEl.dataset.level=perCell<3.3?'crit':(perCell<3.5?'warn':'ok');
  battEl.textContent=d.p>0?`${v.toFixed(1)}V · ${d.p}%`:`${v.toFixed(1)}V`;
 }else{
  battEl.dataset.level='none';
  battEl.textContent='--.-V';
 }
 rfLqEl.textContent=`${lq}%`;
 rfRssiEl.textContent=`-${rssi}dBm`;
 rfBox.dataset.level=(lq<50||rssi>82)?'crit':((lq<80||rssi>70)?'warn':'ok');
 footerEl.textContent='C3_RCLINK · CRSF 420K · AETR1234 · 192.168.4.1';
 render();
}

function sendControl(force){
 if(!live||!ws||ws.readyState!==WebSocket.OPEN)return;
 // Avoid piling up frames in browser TCP send buffer when WiFi stalls
 if(!force&&ws.bufferedAmount>256)return;
 const frame=`C,${++seq},${roll},${pitch},${thr},${yaw},${arm},${mode3},${auxMask},${sliderValues[0]},${sliderValues[1]}`;
 try{ws.send(frame);}catch{}
}

function scheduleReconnect(delayMs){
 clearTimeout(retryTimer);
 if(!active)return;
 retryTimer=setTimeout(connectWs,delayMs);
}

function closeWs(sendRelease){
 const s=ws;
 ws=null;
 if(s){
  s.onopen=s.onmessage=s.onerror=s.onclose=null;
  if(sendRelease&&s.readyState===WebSocket.OPEN){
   try{s.send('R');}catch{}
  }
  try{s.close();}catch{}
 }
}

function connectWs(){
 if(!active)return;
 closeWs(false);
 setStatus('connecting');
 const proto=location.protocol==='https:'?'wss:':'ws:';
 let sock;
 try{sock=new WebSocket(`${proto}//${location.hostname}:81/ws`);}
 catch{setStatus('offline');footerEl.textContent='C3_RCLINK · OFFLINE (WS INIT)';scheduleReconnect(600);return;}
 ws=sock;
 sock.onopen=()=>{
  if(ws!==sock)return;
  seq=0;
  resetControls();
  lastRxMs=performance.now();
  try{sock.send('H');}catch{}
 };
 sock.onmessage=ev=>{
  if(ws!==sock||typeof ev.data!=='string')return;
  lastRxMs=performance.now();
  let msg;
  try{msg=JSON.parse(ev.data);}catch{return;}
  if(msg.t==='busy'){
   setStatus('busy');
   closeWs(false);
   scheduleReconnect(800);
   return;
  }
  if(msg.t==='ok'){
   setStatus('live');
   updateTelemetryUI(msg);
   sendControl(true);
   return;
  }
  if(msg.t==='tm'){
   updateTelemetryUI(msg);
  }
 };
 sock.onerror=()=>{try{sock.close();}catch{}};
 sock.onclose=ev=>{
  if(ws!==sock)return;
  ws=null;
  resetControls();
  if(statusEl.dataset.state!=='busy'){
   setStatus('offline');
   footerEl.textContent=`C3_RCLINK · OFFLINE (WS ${ev.code})`;
   scheduleReconnect(500);
  }
 };
}

function suspend(ev){
 active=false;
 clearTimeout(retryTimer);
 closeWs(true);
 resetControls();
 setStatus('offline');
 const why=ev&&ev.type?ev.type.toUpperCase():'PAUSE';
 footerEl.textContent=`C3_RCLINK · PAUSED (${why})`;
}
function resume(){
 if(document.hidden)return;
 active=true;
 connectWs();
}

addEventListener('blur',suspend);
addEventListener('focus',resume);
addEventListener('pagehide',suspend);
addEventListener('pageshow',resume);
addEventListener('resize',render);
document.addEventListener('visibilitychange',()=>document.hidden?suspend({type:'hidden'}):resume());

const full=$('#fullscreen');
if(!document.documentElement.requestFullscreen)full.hidden=true;
else full.addEventListener('click',()=>{
 const work=document.fullscreenElement?document.exitFullscreen():document.documentElement.requestFullscreen();
 work?.catch(()=>{});
});

// 40 Hz control transmission + keyboard throttle integration + browser link watchdog
setInterval(()=>{
 if(!active)return;
 if(live){
  if(performance.now()-lastRxMs>1500){
   closeWs(false);
   resetControls();
   setStatus('offline');
   footerEl.textContent='C3_RCLINK · OFFLINE (TIMEOUT)';
   scheduleReconnect(500);
   return;
  }
  if(keys.size>0){syncKeyboardAxes();render();}
  sendControl(false);
 }
},25);

setStatus('connecting');
render();
connectWs();
})();)RCLINK";

}  // namespace rclink
