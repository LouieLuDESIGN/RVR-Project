#pragma once
const char PAGE[] = R"HTML(<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Rover Project</title><link rel="icon" href="data:,"><style>
:root{color-scheme:dark;font-family:system-ui,sans-serif;color:#edf2f8;background:#0b1018}*{box-sizing:border-box}body{margin:0;padding:32px 20px}main{max-width:1080px;margin:auto}header{display:flex;align-items:center;justify-content:space-between;gap:16px;margin-bottom:24px}h1{font-size:27px;margin:0;letter-spacing:-.7px}.sub{color:#9baac0;font-size:13px;margin-top:5px}.badge{color:#ffcc80;border:1px solid #644b30;background:#261e16;padding:8px 12px;border-radius:20px;font-size:12px}.badge.live{color:#91efcf;border-color:#285b50;background:#122a25}.readings{display:grid;grid-template-columns:repeat(3,1fr);gap:14px;margin-bottom:18px}.card{background:#151e2b;border:1px solid #29364a;border-radius:12px;padding:18px 22px}.label{color:#a4b1c5;font-size:12px;letter-spacing:1.4px;text-transform:uppercase}.value{font-size:36px;font-weight:650;font-variant-numeric:tabular-nums;margin-top:7px;letter-spacing:-1px}#low{color:#9ed7ff}#high{color:#ffb292}.workspace{display:grid;grid-template-columns:minmax(0,1fr) 250px;gap:18px}.viewer,.controls{background:#151e2b;border:1px solid #29364a;border-radius:12px;overflow:hidden}.image{position:relative;background:#080c12;aspect-ratio:4/3}canvas{display:block;width:100%;height:100%}.overlay{position:absolute;inset:0;display:grid;place-items:center;padding:30px;text-align:center;background:#0b1018dd;color:#bdc9dc}.overlay[hidden]{display:none}.legend{padding:16px 18px}.gradient{height:8px;border-radius:5px;background:linear-gradient(90deg,#080c30,#35206f,#a32878,#ee642c,#fcb847,#fffaaf)}.range{display:flex;justify-content:space-between;font-size:12px;color:#acb9cc;margin-top:8px}.controls{padding:20px;align-self:start}.controls h2{font-size:14px;margin:0 0 18px}.control{margin:0 0 18px}.control label{display:block;font-size:13px;color:#b9c5d6;margin-bottom:8px}select,button{font:inherit;font-size:13px;border:1px solid #41516b;border-radius:7px;background:#202d41;color:#f0f4ff;padding:10px 12px;cursor:pointer}select{width:100%}button{width:100%;margin-top:8px}button:hover{background:#2d405a}button:disabled{opacity:.45;cursor:default}input{accent-color:#91efcf}.check{display:flex!important;align-items:center;gap:8px}.note{font-size:12px;line-height:1.6;color:#8fa0b8}.footer{display:flex;justify-content:space-between;gap:15px;flex-wrap:wrap;color:#8fa0b8;font-size:12px;margin-top:17px}button:focus-visible,select:focus-visible,input:focus-visible{outline:2px solid #91efcf;outline-offset:3px}@media(max-width:700px){body{padding:20px 12px}.workspace{grid-template-columns:1fr}.card{padding:14px 10px}.value{font-size:27px}.readings{gap:8px}.controls{display:grid;grid-template-columns:1fr 1fr;gap:12px}.controls h2,.note{grid-column:1/-1}.control{margin:0}h1{font-size:23px}.badge{white-space:nowrap}}
.extras{margin-top:24px}.extras h2{font-size:17px;margin:0 0 12px}.sensor-grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px}.sensor-grid .value{font-size:28px}.sensor-note{font-size:12px;color:#a4b1c5;line-height:1.6;margin-top:8px}.sensor-details{font-size:13px;color:#b9c5d6;line-height:1.8;margin-top:12px;overflow-wrap:anywhere}@media(max-width:700px){.sensor-grid{grid-template-columns:repeat(2,minmax(0,1fr))}.sensor-grid .value{font-size:25px}.sensor-grid .label{font-size:11px}}
[hidden]{display:none!important}
#capture{background:#151e2b;border:1px solid #29364a;border-radius:12px;padding:15px 18px;margin:0 0 16px}
.capture-top,.capture-actions{display:flex;align-items:center;gap:12px;justify-content:space-between}
.capture-top>div{min-width:0}.capture-top label{display:flex;align-items:center;gap:9px;font-size:13px;color:#b9c5d6;flex-shrink:0}
#destination{width:auto;min-height:42px}#recordState{font-size:16px;font-weight:650}
#recordMeta,#photoNote,#feedback,.capture-help{color:#b9c5d6;font-size:13px;line-height:1.5;margin:4px 0 0;overflow-wrap:anywhere}
#feedback:empty{display:none}#feedback{color:#91efcf}
.capture-actions{margin:12px 0 0;gap:10px}
.capture-actions button,#check,#export{display:flex;align-items:center;justify-content:center;gap:8px;font-weight:600;min-height:46px;margin:0;font-size:14px}
#record{background:#91efcf;color:#0d2924;border-color:#91efcf}
#record:before{content:"";width:11px;height:11px;border-radius:50%;background:currentColor;flex-shrink:0}
#record.stop{background:#ffb5ad;color:#422020;border-color:#ffb5ad}#record.stop:before{border-radius:2px}
.active #recordState{color:#ffb5ad}#capture.active{border-color:#a76562}
#sdSetup{margin-top:12px;border-radius:8px;background:#261e16;padding:12px;color:#ffdaa7;font-size:13px;line-height:1.55}
#sdSetup label{display:flex;align-items:center;gap:8px;margin:10px 0}#shifted{width:18px;height:18px;flex-shrink:0}
#check,#export{margin-top:10px}#export{color:#91efcf}#capture button:disabled{cursor:default}
.capture-help{font-size:12px;color:#a7b6c9}#save svg{flex-shrink:0}
@media(max-width:700px){#capture{padding:12px}.capture-top{display:grid;grid-template-columns:1fr auto;align-items:start;gap:8px}.capture-top label span{display:none}#destination{max-width:112px;padding:7px;font-size:14px}.capture-actions{gap:8px}.capture-actions button{padding:9px 4px;font-size:13px;gap:6px}#recordMeta{font-size:12px}.value{font-size:clamp(19px,6vw,27px)}.card{padding:13px 9px}.label{letter-spacing:1px}header{margin-bottom:16px}.readings{margin-bottom:12px}h1{font-size:23px}.sub{font-size:12px}.badge{padding:7px 9px}}
@media(max-width:360px){.capture-actions{flex-direction:column}#destination{max-width:97px}header{gap:6px}.card{padding:12px 7px}.label{font-size:10px}.sensor-grid .value{font-size:21px}}
</style></head><body><main><header><div><h1>Rover <span style="color:#91efcf">Project</span></h1><div class="sub">MLX90640 &nbsp;/&nbsp; 32 × 24 thermal sensor</div></div><span class="badge" id="status" role="status">Connecting</span></header>
<div class="readings"><div class="card"><div class="label">Low · L</div><div class="value" id="low">—</div></div><div class="card"><div class="label">Center · +</div><div class="value" id="center">—</div></div><div class="card"><div class="label">High · H</div><div class="value" id="high">—</div></div></div>
<section id="capture" aria-label="Recording and photos">
 <div class="capture-top">
  <div><div id="recordState" role="status">Save to phone</div><div id="recordMeta">Waiting for the rover…</div></div>
  <label><span>Save to</span><select id="destination" aria-label="Save to"><option value="phone" selected>Phone</option><option value="sd">SD card</option></select></label>
 </div>
 <div id="sdSetup" hidden>
  The regular 3.3V SparkFun board needs an SPI level shifter. Leave it disconnected until one is fitted.
  <label><input id="shifted" type="checkbox">I have a level shifter or a 5V-compatible SD module.</label>
  <button id="check" disabled>Check SD card</button>
 </div>
 <div class="capture-actions">
  <button id="record" disabled>Start recording</button>
  <button id="save" disabled><svg aria-hidden="true" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8"><path d="M3 6h4l2-3h6l2 3h4a1 1 0 0 1 1 1v12a1 1 0 0 1-1 1H3a1 1 0 0 1-1-1V7a1 1 0 0 1 1-1Z"/><circle cx="12" cy="13" r="4"/></svg>Thermal photo</button>
 </div>
 <div id="feedback" role="status"></div><div id="photoNote" hidden></div>
 <button id="export" hidden>Download CSV</button>
 <div class="capture-help" id="captureHelp">Stop to download your CSV. Photos save separately as PNG.</div>
</section>
<div class="workspace"><div class="viewer"><div class="image"><canvas id="view" width="640" height="480" aria-label="Live thermal image with hot, cold and center markers"></canvas><div class="overlay" id="overlay" role="status">Waiting for the camera…</div></div><div class="legend"><div class="gradient"></div><div class="range"><span id="scaleLow">Low</span><span id="scaleMode">Auto range</span><span id="scaleHigh">High</span></div></div></div>
<aside class="controls"><h2>Display controls</h2><div class="control"><label for="units">Temperature units</label><select id="units"><option value="C">Celsius · °C</option><option value="F">Fahrenheit · °F</option></select></div><div class="control"><label for="scale">Color range</label><select id="scale"><option value="auto">Auto · each frame</option><option value="lock">Lock current range</option></select></div><div class="control"><label class="check"><input id="smooth" type="checkbox" checked>Smooth image</label><label class="check"><input id="mirror" type="checkbox">Mirror image</label></div><div class="control"><button id="pause" disabled>Pause display</button></div><p class="note">Center is the mean of the four middle pixels. Smoothing changes the image appearance; measurements use the original 768 readings.</p></aside></div>
<section class="extras" aria-label="Additional sensors"><h2>Environment &amp; orientation</h2><div class="sensor-grid">
<div class="card"><div class="label">Distance</div><div class="value" id="distance">—</div><div class="sensor-note" id="rangeState">HC-SR04 · waiting</div></div>
<div class="card"><div class="label">Air temperature</div><div class="value" id="air">—</div><div class="sensor-note" id="dhtState">DHT11 · waiting</div></div>
<div class="card"><div class="label">Humidity</div><div class="value" id="humidity">—</div><div class="sensor-note">Relative humidity</div></div>
<div class="card"><div class="label">Magnetic heading</div><div class="value" id="heading">—</div><div class="sensor-note" id="bnoState">BNO055 · waiting</div></div>
</div><div class="sensor-details" id="orientation">Waiting for orientation readings</div><div class="sensor-note" id="calibration">Calibration: waiting</div></section>
<div class="footer"><span id="detail">Waiting for readings</span><span>Local Wi-Fi · Emissivity 0.95</span></div></main><script>
'use strict';
const $=id=>document.getElementById(id),canvas=$('view'),ctx=canvas.getContext('2d');
const small=document.createElement('canvas');small.width=32;small.height=24;const sc=small.getContext('2d');
const colors=[[8,12,48],[53,32,111],[163,40,120],[238,100,44],[252,184,71],[255,250,175]];
let history=[],historySeq=null;
let frame=null,paused=false,healthy=false,locked=null,lastSeq=null,lastChange=performance.now(),hz=0,lastArrival=0;
let sensors=null,lastSensorsPoll=-Infinity;
function temp(x){return ($('units').value==='F'?x*1.8+32:x).toFixed(1)+' °'+$('units').value}
function clearSensors(){sensors=null;for(const id of ['distance','air','humidity','heading'])$(id).textContent='—';$('rangeState').textContent='HC-SR04 · unavailable';$('dhtState').textContent='DHT11 · unavailable';$('bnoState').textContent='BNO055 · unavailable';$('orientation').textContent='Orientation unavailable';$('calibration').textContent='Calibration unavailable'}
function renderSensors(){
 if(!sensors)return;const d=sensors,ok=(flag,...v)=>flag===true&&v.every(Number.isFinite);
 const range=ok(d.range,d.distance),air=ok(d.dht,d.air,d.humidity),bno=ok(d.bno,d.heading,d.roll,d.pitch,d.mx,d.my,d.mz);
 $('distance').textContent=range?d.distance.toFixed(1)+' cm':'—';$('rangeState').textContent=range?'HC-SR04 · live':'No echo / out of range';
 $('air').textContent=air?temp(d.air):'—';$('humidity').textContent=air?d.humidity.toFixed(1)+' %':'—';$('dhtState').textContent=air?'DHT11 · live':'DHT11 · unavailable';
 $('heading').textContent=bno?d.heading.toFixed(1)+'°':'—';$('bnoState').textContent=bno?'BNO055 · live':'BNO055 · unavailable';
 $('orientation').textContent=bno?'Roll '+d.roll.toFixed(1)+'° · Pitch '+d.pitch.toFixed(1)+'° · Magnetic field X '+d.mx.toFixed(1)+', Y '+d.my.toFixed(1)+', Z '+d.mz.toFixed(1)+' µT':'Orientation unavailable';
 $('calibration').textContent=bno?'Calibration (0–3): system '+d.cal[0]+' · gyro '+d.cal[1]+' · accel '+d.cal[2]+' · magnetometer '+d.cal[3]+(d.cal[0]<3||d.cal[3]<3?' — heading is still calibrating.':' — calibrated.'):'Calibration unavailable';
}
// Recording is independent of display pause. SD writes run on the R4.
// The phone can keep a CSV while this page is open, even with SD disconnected.
const csvHeader='elapsed_ms,uptime_ms,frame,mode,low_C,center_C,high_C,object_C,ambient_C,distance_cm,air_C,humidity_pct,heading_deg,roll_deg,pitch_deg,mag_x_uT,mag_y_uT,mag_z_uT,cal_system,cal_gyro,cal_accel,cal_mag';
const fields=['low','center','high','object','ambient','distance','air','humidity','heading','roll','pitch','mx','my','mz'];
let sd=null,sdBusy=false,revision=0,connected=false,latest=null,seenAt=0,phoneLive=false,phoneRows=[],phoneName='',phoneStart=0,lastWrite=0,phoneMessage='',cached=true,phonePause=false;
const cacheKey='rover-project.csv.1';
function remember(){
 try{
  const key=cacheKey+'.'+phoneName,part=Math.floor((phoneRows.length-1)/60);
  localStorage.setItem(key+'.'+part,phoneRows.slice(part*60).join('\r\n'));
  const prior=JSON.parse(localStorage.getItem(cacheKey)||'null');
  localStorage.setItem(cacheKey,JSON.stringify({name:phoneName,count:phoneRows.length}));
  if(prior&&prior.name!==phoneName)for(let i=0;i<Math.ceil(prior.count/60);i++)localStorage.removeItem(cacheKey+'.'+prior.name+'.'+i);
 }catch(e){cached=false}
}
function recover(){
 try{
  const prior=JSON.parse(localStorage.getItem(cacheKey)||'null');
  if(!prior||!/^Rover-[0-9T-]+\.csv$/.test(prior.name)||!Number.isSafeInteger(prior.count)||prior.count<1||prior.count>1000000)return;
  let recovered=[];
  for(let i=0;i<Math.ceil(prior.count/60);i++){
   const part=localStorage.getItem(cacheKey+'.'+prior.name+'.'+i);
   if(!part)return;
   recovered.push(...part.split('\r\n'));
  }
  phoneRows=recovered.slice(0,prior.count);phoneName=prior.name;
  phoneMessage='Previous CSV available';
 }catch(e){cached=false}
}
function timestamp(){return new Date().toISOString().slice(0,23).replace(/[:.]/g,'-')}
function download(url,name){
 const a=document.createElement('a');a.href=url;a.download=name;
 document.body.appendChild(a);a.click();a.remove();
}
function exportLog(){
 if(!phoneRows.length)return;
 const blob=new Blob([csvHeader+'\r\n',phoneRows.join('\r\n'),'\r\n'],{type:'text/csv;charset=utf-8'});
 const url=URL.createObjectURL(blob);download(url,phoneName);setTimeout(()=>URL.revokeObjectURL(url),60000);
}
function usable(d){return d&&['center','object','distance','air','heading'].some(k=>Number.isFinite(d[k]))}
function addPhoneRow(d){
 const now=performance.now();
 if(!phoneLive||(phoneRows.length&&now-lastWrite<950))return;
 phonePause=!usable(d);
 if(phonePause)return;
 const record=[Math.round(now-phoneStart),d.uptime,d.seq,d.mode,...fields.map(k=>Number.isFinite(d[k])?d[k].toFixed(2):''),...(d.bno?d.cal:['','','',''])];
 phoneRows.push(record.join(','));lastWrite=now;if(cached)remember();
}
function rowLabel(n){return n+(n===1?' row':' rows')}
function drawCapture(){
 const card=$('destination').value==='sd',s=sd||{},recording=s.state==='recording';
 const online=connected&&performance.now()-seenAt<4500;
 const ready=online&&(s.state==='ready'||recording);
 const canStart=online&&usable(latest);
 const live=card?recording:phoneLive;
 $('destination').disabled=phoneLive||recording||sdBusy;
 $('captureHelp').textContent=card?(!ready?'':paused?'Resume the display to take an SD photo. Recording continues independently.':'SD logging continues if you leave the page. Photos use the latest live frame.'):phoneLive?'Stop to download your CSV. Photos save separately as PNG.':phoneRows.length?'Download before starting a new recording. Photos save separately as PNG.':'Stop to download your CSV. Photos save separately as PNG.';
 $('sdSetup').hidden=!card||s.state!=='off'||!online;
 $('check').disabled=!online||!$('shifted').checked||sdBusy;
 $('record').disabled=sdBusy||(card?!ready||(!recording&&!canStart):!phoneLive&&!canStart);
 $('record').textContent=live?'Stop recording':'Start recording';
 $('record').classList.toggle('stop',live);
 $('capture').classList.toggle('active',live&&(!card||online));
 $('save').disabled=sdBusy||!frame||frame.type==='spot'||!healthy||(card&&(!ready||paused||!online));
 $('export').hidden=phoneRows.length===0||phoneLive||card;
 $('export').textContent='Download CSV';
 $('photoNote').hidden=!card||!s.photo;
 $('photoNote').textContent=s.photo?'Last SD photo · '+s.photo:'';
 const state=$('recordState'),meta=$('recordMeta');
 if(card){
  state.textContent=!online?'SD status unknown':sdBusy?'Working…':s.state==='error'?'SD error':recording?'Recording to SD':s.state==='ready'?'SD card ready':'SD card off';
  let details=s.file?[s.file,rowLabel(s.rows),Math.floor(s.elapsed/1000)+' s'].join(' · '):'';
  if(s.skipped)details+=' · '+s.skipped+' skipped';
  if(!online)meta.textContent='Reconnect to check the card. Recording may still be running.';
  else if(s.state==='off')meta.textContent=s.message==='SD interface off'?'Check the card before recording.':s.message;
  else meta.textContent=[s.message==='Recording to SD'||s.message==='Card ready'?'':s.message,details].filter(Boolean).join(' · ')||'One row per second · Photos save as BMP';
 }else{
  state.textContent=phoneLive?(!online||phonePause?'Waiting for data':'Recording on phone'):'Save to phone';
  meta.textContent=phoneLive?rowLabel(phoneRows.length)+' · '+Math.floor((performance.now()-phoneStart)/1000)+' s · '+(!online?'Connection interrupted. Keep this tab open.':phonePause?'No current readings.':'Keep this tab open and the screen awake.'):
   phoneMessage?phoneMessage+' · '+rowLabel(phoneRows.length):!online?'Waiting for the rover…':!canStart?'Waiting for sensor readings…':'CSV · About one row per second';
  if(!cached&&phoneLive)meta.textContent+=' Recovery unavailable. Download before leaving.';
 }
}
function applySd(s){
 if(!s||!['off','ready','recording','error'].includes(s.state)||!Number.isFinite(s.rows))throw Error('Invalid SD response');
 if(s.state==='off'&&sd&&sd.state!=='off')$('shifted').checked=false;
 if(s.state==='recording'&&!phoneLive)$('destination').value='sd';
 sd=s;
}
async function control(action){
 if(sdBusy||!connected||$('destination').value!=='sd')return;
 if(action==='check'&&!$('shifted').checked)return;
 if(action!=='check'&&(!sd||!['ready','recording'].includes(sd.state)))return;
 revision++;sdBusy=true;drawCapture();$('feedback').textContent='';
 const abort=new AbortController(),timer=setTimeout(()=>abort.abort(),9000);
 try{
  const resp=await fetch('/sd/'+action,{method:'POST',headers:{'X-Rover-Control':'1'},cache:'no-store',signal:abort.signal});
  if(!resp.ok)throw Error('Command failed');
  const result=await resp.json();applySd(result);
  seenAt=performance.now();connected=true;
  if(action==='photo'&&result.message==='Thermal photo saved')$('feedback').textContent='Photo saved to '+result.photo;
 }catch(e){connected=false;$('feedback').textContent='Command not confirmed. Checking the rover…'}
 finally{clearTimeout(timer);revision++;sdBusy=false;lastSensorsPoll=-Infinity;drawCapture()}
}
$('check').onclick=()=>control('check');
$('shifted').onchange=drawCapture;
$('destination').onchange=()=>{$('feedback').textContent='';$('shifted').checked=false;drawCapture()};
$('export').onclick=exportLog;
$('record').onclick=()=>{
 if($('destination').value==='sd'){control(sd.state==='recording'?'stop':'start');return}
 if(phoneLive){
  phoneLive=false;phonePause=false;phoneMessage='Recording stopped';drawCapture();exportLog();return;
 }
 if(!connected||!usable(latest)||performance.now()-seenAt>=4500)return;
 phoneName='Rover-'+timestamp()+'.csv';phoneStart=performance.now();phoneRows=[];phoneLive=true;phonePause=false;
 phoneMessage='';$('feedback').textContent='';addPhoneRow(latest);drawCapture();
};
$('save').onclick=()=>{
 if($('destination').value==='sd'){control('photo');return}
 if(!frame||frame.type==='spot'||!healthy)return;
 const out=document.createElement('canvas');out.width=640;out.height=550;const c=out.getContext('2d');
 c.fillStyle='#0b1018';c.fillRect(0,0,640,550);c.drawImage(canvas,0,0);
 c.fillStyle='#fff';c.font='17px system-ui';
 c.fillText('Low '+$('low').textContent+'     Center '+$('center').textContent+'     High '+$('high').textContent,16,509);
 c.font='13px system-ui';c.fillStyle='#b9c5d6';c.fillText('Rover Project   ·   '+new Date(frame.time).toLocaleString()+'   ·   MLX90640   ·   Frame '+frame.seq,16,533);
 download(out.toDataURL('image/png'),'Rover-thermal-'+timestamp()+'.png');
 $('feedback').textContent='Thermal PNG ready. Check your downloads.';
};
$('shifted').checked=false;$('destination').value='phone';recover();drawCapture();
window.addEventListener('beforeunload',e=>{if(phoneLive&&!cached){e.preventDefault();e.returnValue=''}});
async function pollSensors(){
 const interval=phoneLive?1000:900;
 if(sdBusy||performance.now()-lastSensorsPoll<interval)return;
 lastSensorsPoll=performance.now();const ticket=revision;
 const abort=new AbortController(),timer=setTimeout(()=>abort.abort(),2800);
 try{
  const response=await fetch('/sensors',{cache:'no-store',signal:abort.signal});
  if(!response.ok)throw Error('Unavailable');
  const d=await response.json();
  if(ticket!==revision)return;
  if(!d||!Array.isArray(d.cal)||d.cal.length!==4||!d.cal.every(v=>Number.isInteger(v)&&v>=0&&v<=3)||!Number.isFinite(d.uptime)||!Number.isInteger(d.seq)||!['missing','thermal','spot'].includes(d.mode))throw Error('Invalid measurements');
  applySd(d.sd);seenAt=performance.now();connected=true;latest=d;
  if($('feedback').textContent.startsWith('Command not confirmed'))$('feedback').textContent='';
  if(!paused){sensors=d;renderSensors()}
  addPhoneRow(d);
 }catch(e){if(ticket===revision){connected=false;latest=null;if(!paused)clearSensors()}}
 finally{clearTimeout(timer);drawCapture()}
}

$('units').addEventListener('change',renderSensors);
function setStatus(text,live){$('status').textContent=text;$('status').className='badge'+(live?' live':'')}
function fail(message){healthy=false;frame=null;$('overlay').hidden=false;$('overlay').textContent=message;setStatus('Disconnected',false);for(const id of ['low','high','center'])$(id).textContent='—';$('pause').disabled=true;$('save').disabled=true;$('detail').textContent='Waiting for fresh readings';$('scaleLow').textContent='Low';$('scaleHigh').textContent='High'}
function renderSpot(){
 const d=frame;$('low').textContent=temp(d.low);$('center').textContent=temp(d.object);$('high').textContent=temp(d.high);
 document.querySelector('.sub').textContent='Single-point infrared sensor · MLX90614-compatible';
 const labels=document.querySelectorAll('.card .label');labels[0].textContent='Low · since power-on';labels[1].textContent='Object · aim point';labels[2].textContent='High · since power-on';
 for(const id of ['scale','smooth','mirror'])$(id).disabled=true;
 document.querySelector('.note').textContent='This connected sensor returns one object temperature, not a thermal image. Low and high are the minimum and maximum since power-on. The chart shows recent object readings.';
 if(d.seq!==historySeq){history.push(d.object);if(history.length>120)history.shift();historySeq=d.seq}
 ctx.fillStyle='#0b1018';ctx.fillRect(0,0,640,480);ctx.fillStyle='#edf2f8';ctx.font='24px system-ui';ctx.fillText('Object temperature over time',28,44);ctx.font='16px system-ui';ctx.fillStyle='#a4b1c5';ctx.fillText('Single-point readings · no thermal image',28,74);
 const lo=Math.min(...history)-.5,hi=Math.max(...history)+.5;
 ctx.strokeStyle='#29364a';ctx.lineWidth=1;for(let i=0;i<5;i++){const y=115+i*73;ctx.beginPath();ctx.moveTo(80,y);ctx.lineTo(610,y);ctx.stroke();ctx.fillStyle='#a4b1c5';ctx.font='13px system-ui';ctx.fillText(temp(hi-(hi-lo)*i/4),10,y+5)}
 ctx.strokeStyle='#91efcf';ctx.lineWidth=3;ctx.beginPath();history.forEach((v,i)=>{const x=80+i/Math.max(119,history.length-1)*530,y=407-(v-lo)/(hi-lo)*292;if(i)ctx.lineTo(x,y);else ctx.moveTo(x,y)});ctx.stroke();
 ctx.fillStyle='#a4b1c5';ctx.fillText('Up to 120 recent samples',80,448);
 $('scaleLow').textContent='Ambient: '+temp(d.ambient);$('scaleHigh').textContent='1 sample/s';$('scaleMode').textContent='Temperature history';document.querySelector('.gradient').style.background='#91efcf';
 $('overlay').hidden=true;$('pause').disabled=false;drawCapture();$('detail').textContent=(paused?'Paused':'Live object reading')+' · '+new Date(d.time).toLocaleTimeString();
}
function render(){
 if(!frame)return;if(frame.type==='spot'){renderSpot();return;}const p=frame.p;const lo=Math.min(...p),hi=Math.max(...p);
 const middle=(p[367]+p[368]+p[399]+p[400])/4;
 $('low').textContent=temp(lo);$('center').textContent=temp(middle);$('high').textContent=temp(hi);
 if($('scale').value==='lock'&&!locked)locked=[lo,Math.max(hi,lo+1)];
 const bounds=$('scale').value==='lock'?locked:[lo,Math.max(hi,lo+1)],a=bounds[0],b=bounds[1];
 const img=sc.createImageData(32,24),mirror=$('mirror').checked;
 for(let i=0;i<768;i++){
  const t=Math.max(0,Math.min(1,(p[i]-a)/(b-a)))*5,j=Math.min(4,Math.floor(t)),f=t-j;
  const k=(Math.floor(i/32)*32+(mirror?31-i%32:i%32))*4;
  for(let c=0;c<3;c++)img.data[k+c]=Math.round(colors[j][c]*(1-f)+colors[j+1][c]*f);img.data[k+3]=255;
 }
 sc.putImageData(img,0,0);ctx.imageSmoothingEnabled=$('smooth').checked;ctx.imageSmoothingQuality='high';ctx.drawImage(small,0,0,640,480);
 function mark(i,label){const x=((mirror?31-i%32:i%32)+.5)*20,y=(Math.floor(i/32)+.5)*20;ctx.strokeStyle='#fff';ctx.lineWidth=2;ctx.beginPath();ctx.arc(x,y,9,0,Math.PI*2);ctx.stroke();ctx.font='bold 15px system-ui';ctx.lineWidth=3;ctx.strokeStyle='#000';const tx=x>600?x-25:x+12;ctx.strokeText(label,tx,y+5);ctx.fillStyle='#fff';ctx.fillText(label,tx,y+5)}
 mark(p.indexOf(lo),'L');mark(p.indexOf(hi),'H');ctx.strokeStyle='#000';ctx.lineWidth=4;cross();ctx.strokeStyle='#fff';ctx.lineWidth=2;cross();
 $('scaleLow').textContent=temp(a);$('scaleHigh').textContent=temp(b);$('scaleMode').textContent=$('scale').value==='lock'?'Locked range':'Auto range';
 $('overlay').hidden=true;$('pause').disabled=false;drawCapture();
 $('detail').textContent=(paused?'Paused frame':'Frame '+frame.seq)+' · '+hz.toFixed(1)+' updates/s · '+new Date(frame.time).toLocaleTimeString();
}
function cross(){ctx.beginPath();ctx.moveTo(307,240);ctx.lineTo(333,240);ctx.moveTo(320,227);ctx.lineTo(320,253);ctx.stroke()}
for(const id of ['units','smooth','mirror'])$(id).addEventListener('change',render);
$('scale').addEventListener('change',()=>{locked=null;render()});
$('pause').onclick=()=>{paused=!paused;$('pause').textContent=paused?'Resume display':'Pause display';setStatus(paused?'Paused':'Connecting',false);if(paused)render();else{healthy=false;frame=null;$('overlay').hidden=false;$('overlay').textContent='Waiting for fresh readings…';$('save').disabled=true;for(const id of ['low','high','center'])$(id).textContent='—'}drawCapture()};
async function poll(){
 if(!paused&&!sdBusy){const abort=new AbortController(),timer=setTimeout(()=>abort.abort(),3500);try{
  const response=await fetch('/frame',{cache:'no-store',signal:abort.signal});
  if(!response.ok){const error=await response.json();throw Error(error.error||'Camera is unavailable')}
  let d;if((response.headers.get('content-type')||'').includes('application/json')){d=await response.json()}else{const buffer=await response.arrayBuffer();if(buffer.byteLength!==3080)throw Error('Incomplete camera frame');const dv=new DataView(buffer);d={seq:dv.getUint32(0,true),age:dv.getUint32(4,true),p:Array.from({length:768},(_,i)=>dv.getFloat32(8+4*i,true))};}
  if((d.type==='spot'?![d.object,d.ambient,d.low,d.high].every(Number.isFinite):!Array.isArray(d.p)||d.p.length!==768||!d.p.every(Number.isFinite))||!Number.isFinite(d.seq)||!Number.isFinite(d.age))throw Error('Invalid camera frame');
  const now=performance.now();if(d.seq!==lastSeq){hz=lastArrival?1000/(now-lastArrival):0;lastArrival=now;lastChange=now;lastSeq=d.seq}
  if(d.age>6000||now-lastChange>7000)throw Error('Camera feed stopped. Check camera wiring.');
  if(!paused){frame={...d,time:Date.now()-d.age};healthy=true;render();setStatus('Live',true)}
 }catch(e){if(!paused)fail(e.name==='AbortError'?'Connection timed out. Check that you are on ThermalCam-R4.':e.message)}finally{clearTimeout(timer)}}
 await pollSensors();drawCapture();
 setTimeout(poll,125);
}poll();
</script></body></html>)HTML";

