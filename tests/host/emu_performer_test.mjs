// SPDX-License-Identifier: GPL-3.0-only
// Real browser WASM: physical UI gestures, phase, flexible sections and audio.
import fs from 'node:fs';
import assert from 'node:assert/strict';
const bytes=fs.readFileSync(process.argv[2]||'build/emu/x0x.wasm');
const white=[0,2,4,6,7,9,11,12,14,16,18,19,21,23,25,26];
async function boot(){
  let mem;
  const clock={clock_time_get:(a,b,o)=>{new DataView(mem.buffer).setBigUint64(o,0n,true);return 0;}};
  const {instance}=await WebAssembly.instantiate(bytes,{wasi_snapshot_preview1:clock});
  const e=instance.exports;mem=e.memory;e._initialize();e.web_boot();
  function frames(n,collect=false){const samples=[];for(let d=0;d<n;d+=128){const k=Math.min(128,n-d);e.web_render(k);if(collect)samples.push(...new Float32Array(mem.buffer,e.web_out_l(),k));}return samples;}
  const wait=ms=>frames(Math.round(ms*44.1));
  const tap=b=>{e.web_buttons(1<<b);wait(40);e.web_buttons(0);wait(40);};
  const key=w=>{e.web_keys(1<<white[w]);wait(60);e.web_keys(0);wait(30);};
  const turn=(k,d)=>{e.web_enc(k,d);wait(80);};
  const until=(predicate,max=12000)=>{for(let t=0;t<max&&!predicate();t+=20)wait(20);assert(predicate(),'musical boundary not reached');};
  wait(300);return {e,frames,wait,tap,key,turn,until,mem};
}
{
  const {e,wait,tap,key,turn,until,mem}=await boot();
  tap(13);tap(10);tap(3);assert.equal(e.web_live_mode(),1,'mixer latches after release');
  tap(2);assert.equal(e.web_live_mode(),3,'automation latches');turn(5,2);
  until(()=>e.web_section(2)===3);key(4);
  assert(e.web_auto_value(2,0,0)>48,'four-bar grow joins bar-three phase');
  until(()=>e.web_section(2)===1);assert(e.web_auto_value(2,0,0)<55,'grow resets at square end');
  e.web_keys(1<<5);wait(60);e.web_keys(0);wait(30);turn(3,1);
  assert.equal(e.web_auto_value(2,0,0),-1,'manual knob cancels automation');
  tap(8);assert.equal(e.web_live_mode(),4);key(3);key(8);
  assert.equal(e.web_section(3),5);until(()=>e.web_section(2)===5);
  assert.equal(e.web_section(0),1,'extra fifth bar stays in groove');
  until(()=>e.web_section(0)===3);assert.equal(e.web_section(2),1,'break establishes new origin');
  key(5);key(7);assert.equal(e.web_section(3),3,'shrink current segment');
  until(()=>e.web_section(0)===5);assert.equal(e.web_section(2),1,'drop follows revised boundary');
  assert(new Uint16Array(mem.buffer,e.web_fb(),240*240).some(v=>v),'screen drawn');
  console.log('emu performer: latching, late-join phase/reset, manual takeover, +1/-1 bar and new segment origin PASS');
}
{
  const {e,wait,tap,turn,frames}=await boot();
  const black=k=>{e.web_keys(1<<k);wait(40);e.web_keys(0);wait(40);};
  const phrase=b=>Array.from({length:64},(_,s)=>e.web_phrase_step(b,s));
  tap(13); // generate A, keeping the default 16-step, forward/sixteenth timing
  const before=phrase(0),other=phrase(1),sound=e.web_native_sound(2,0,0);
  black(10);assert.equal(e.web_live_mode(),5,'fifth black key opens phrase view');
  turn(3,1);
  const rotated=phrase(0);
  assert.deepEqual(rotated.slice(0,16),[before[15],...before.slice(0,15)],'right rotates notes and flags together');
  assert.deepEqual(rotated.slice(16),before.slice(16),'hidden steps preserved');
  assert.deepEqual(phrase(1),other,'B unchanged');
  assert.equal(e.web_native_sound(2,0,0),sound,'offset does not turn cutoff');
  turn(4,4);turn(5,4);turn(6,4);
  assert.deepEqual(phrase(0),rotated,'K2-K4 unassigned');
  tap(11);assert.deepEqual(phrase(0),before,'musical undo restores position');
  e.web_buttons(1<<11);wait(30);e.web_buttons((1<<11)|(1<<13));wait(40);e.web_buttons(0);wait(40);
  assert.deepEqual(phrase(0),rotated,'redo restores position');
  tap(9);wait(80); // LIKE the placed riff
  turn(3,-3);tap(5);assert.deepEqual(phrase(0),rotated,'RETURN recalls placed riff');
  turn(3,16);assert.deepEqual(phrase(0),rotated,'one full rotation wraps');
  black(8);assert.equal(e.web_live_mode(),0,'selecting B opens native sound');
  black(5);assert.equal(e.web_live_mode(),0,'selecting A opens native sound');black(10);
  tap(10);turn(3,-1);
  assert(frames(8192,true).every(Number.isFinite),'rotation during playback renders finite audio');
  tap(6);assert.equal(e.web_live_mode(),0,'HOME returns to sound');
  console.log('emu phrase: complete-step rotation, undo/redo, LIKE/RETURN, selection, unused knobs and live playback PASS');
}
{
  const {e,wait,tap,turn}=await boot();
  const black=k=>{e.web_keys(1<<k);wait(40);e.web_keys(0);wait(40);};
  const phrase=b=>Array.from({length:64},(_,s)=>e.web_phrase_step(b,s));
  tap(13);black(8);tap(13); // discover A then B
  const a=phrase(0),b=phrase(1);
  black(13);assert.equal(e.web_live_mode(),6,'sixth black opens generation');
  assert.equal(e.web_performance_root(),10,'new projects start at A');
  turn(3,-9);assert.equal(e.web_performance_root(),1,'shared root becomes C');
  assert.deepEqual(phrase(0),a);assert.deepEqual(phrase(1),b);
  tap(9);wait(80);tap(13);tap(5);
  assert.deepEqual(phrase(1),b,'LIKE/RETURN retains relative phrase');
  assert.equal(e.web_performance_root(),1,'RETURN keeps current performance root');
  black(5);assert.equal(e.web_live_mode(),0,'A/B selection opens native sound');black(13);
  const sound=e.web_native_sound(2,0,0);turn(4,-7);
  assert.deepEqual(phrase(0),a,'density config does not regenerate on turn');
  assert.equal(e.web_native_sound(2,0,0),sound,'generation controls do not edit synthesis');
  console.log('emu generation: shared root, unchanged steps, LIKE/RETURN, direct selection and explicit regeneration PASS');
}
{
  const {e,wait,tap,turn,until}=await boot();
  const select=k=>{e.web_keys(1<<k);wait(40);e.web_keys(0);wait(40);};
  tap(4);assert.equal(e.web_live_extra(),1);
  select(5);assert.equal(e.web_live_extra(),0,'A always exposes native bank');
  select(5);assert.equal(e.web_live_extra(),0,'repeating A does not toggle bank');
  tap(3);select(8);assert.equal(e.web_live_mode(),0,'selection from MIX opens sound');
  select(5);tap(13);tap(10);tap(0);
  const held=1<<white[10];e.web_keys(held);until(()=>e.web_roll(0)===1);
  const kit=e.web_roll(3);
  e.web_keys(held|(1<<5));wait(40);e.web_keys(held);wait(40);
  assert.equal(e.web_live_mode(),0);assert.equal(e.web_live_extra(),0);
  const cutoff=e.web_native_sound(2,0,0);turn(3,3);
  assert.notEqual(e.web_native_sound(2,0,0),cutoff,'K1 controls selected A cutoff');
  assert.equal(e.web_roll(0),1,'roll survives native sound knob');
  e.web_keys(held|(1<<3));wait(40);e.web_keys(held);wait(40);
  assert.equal(e.web_roll(3),kit,'kit selection cannot retarget held roll');
  e.web_keys(0);wait(40);assert.equal(e.web_roll(0),0,'original key-up releases roll');
  tap(0);e.web_keys(1<<white[6]);until(()=>e.web_momentary(0)===6);
  turn(5,2);assert.equal(e.web_momentary(0),6,'unrelated FX knob preserves repeat');
  e.web_keys((1<<white[6])|(1<<8));wait(40);e.web_keys(1<<white[6]);wait(40);
  assert.equal(e.web_live_mode(),0);assert.equal(e.web_momentary(0),6,'repeat survives part selection');
  e.web_keys(0);wait(40);assert.equal(e.web_momentary(0),-1);
  tap(10);
  console.log('emu selection: native bank from MIX, idempotent selection, held roll target and repeat release PASS');
}
for(const w of [4,5,6,7,8]){
  const {e,wait,tap,frames}=await boot();tap(13);tap(10);wait(800);tap(0);
  e.web_keys(1<<white[w]);wait(150); // allow the next quantized sixteenth front
  const n=w>=6?Math.round(44100*30/125/(1<<(w-6))):8192;
  const samples=frames(w>=6?n*3:44100,true);
  assert(samples.every(Number.isFinite),'finite audio');
  const peak=Math.max(...samples.map(Math.abs));assert(peak<2.01,'bounded audio');
  if(w>=6){
    let error=0;for(let i=n+128;i<samples.length-n;i++)error=Math.max(error,Math.abs(samples[i]-samples[i+n]));
    assert(peak>0.001,'repeat contains captured sound');assert(error<0.0001,`repeat periodicity ${error}`);
    console.log(`emu repeat ${w===6?'1/8':w===7?'1/16':'1/32'}: ${n} frames, peak ${peak.toFixed(3)}, cycle error ${error.toExponential(2)} PASS`);
  }else if(w===4){assert(Math.max(...samples.slice(-2048).map(Math.abs))<0.003,'tape slows into silence');console.log('emu tape stop: finite, fades to silence PASS');}
  else {assert(samples.filter(v=>Math.abs(v)<0.00001).length>300,'chopper opens silence');console.log('emu chopper: rhythmic silence PASS');}
  e.web_keys(0);wait(150);assert.equal(e.web_section(0),1);tap(10);
}
