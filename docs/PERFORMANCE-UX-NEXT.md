# Live7 / Live8 UX refinements — build only

Source changes on top of released live6 (5031e10), prepared for 1.2.1-live7.
Build results are recorded below. Tests were explicitly excluded by the user.
Published firmware and the public browser emulator remain live6. This local
live7 build contains the earlier behavior and has not been tested. Live8 adds
the display follow-ups below and direct SEQ=LIKE / GLO=RETURN controls, retaining
SEL+SEQ/GLO for classic editing/settings and the earlier capture combinations.
Live8 is built without tests by explicit user request; results follow below.

## Performance is home

- HOME returns from a classic editor/settings screen directly to LIVE, closing
  its overlay without accepting a pending confirmation.
- HOME in LIVE selects its native instrument controls and stays in performance.
  Linked selection, manual mix and musical material are retained.
- Plain SEQ/GLO taps in LIVE stay there and show the deliberate entry gesture.
- Hold SEL and tap SEQ for the classic step editor.
- Hold SEL and tap GLO for settings.
- Hold SEL and tap HOME for classic patterns. In classic views, SEL + HOME
  opens patterns, or switches patterns to song. Plain HOME returns to LIVE.
- HOME + EDIT remains an alternative return gesture. HOME + musical-key mutes,
  HOME + SEL mix restoration, and HOME + SEQ tap tempo are retained.
- Existing active diagnostic-test ownership of HOME/PLAY remains unchanged:
  those buttons first stop the diagnostic test rather than abandoning its state.

## Screen clarity

The performance surface still has exactly four displayed parameter controls,
mapped in reading order to K1–K4. Additional key-operated mute indicators are
allowed, but they must not imply additional knob controls.

The drum sound heading now includes the kit and selected instrument, using
the existing engine voice name (for example, 909 BD). It follows white-key and
PRESETS selection and remains visible on the extra sound controls.

## Mixer cycles and sliders

First LFO tap selects Mixer Level. Repeated LFO taps cycle Level -> Pan ->
Reverb -> Delay -> Level. In Mixer, SELECT cycles the same views in either
direction. HOME + SELECT changes tempo without leaving Mixer. Elsewhere in
LIVE, SELECT keeps its tempo function.

Each view shows exactly four vertical sliders left-to-right, corresponding to
K1=909, K2=808, K3=303 A, K4=303 B. Only the controlled quantity changes between
views; there is no hidden SEL-held pan/send layer. Pan is bipolar with a visible
center mark. Values retain the existing stored 0–127 units; pan displays its
offset from center (-64..63). Each slider can show M when its part is muted.
Musical-key part/instrument mutes and PRESETS mixer-kit selection are retained.

## Beat indication

The BPM number's background pulses for approximately 90 ms on each musical
beat. The first beat of the bar uses the stronger highlight. Text switches to
dark-on-bright during a pulse, retaining contrast. The pulse is triggered by
the existing musical step/bar position, not a free-running BPM timer; without
new beats it expires rather than continuing to flash. Stopped playback leaves
the area unhighlighted. This uses the same supported 909 bar reference as
performance automation and section timing.

## Continuous automation depth

Depth is now 0–127. The modulation radius is
`round(depth * target_max / 127)` in the target's native stored range (0..max).
Compute the requested movement around the captured center, then clip each value
at the target limits. Do not reduce the radius or recenter to make it fit.

For a 0–127 control at 5, depth 10 requests -5..15 and produces 0..15.
At 122, depth 10 produces 112..127. Depth 0 holds the captured center;
depth 127 can reach either limit. A 0–63 target scales depth 64 to a radius of 32.
Growing/falling saws use the corresponding upper/lower half of the same range.

K2 changes continuous depth, including during playback. Updating an active
gesture retains its captured center and musical phase. The existing shallow,
medium and deep key shortcuts now choose normalized depths 16, 32 and 48.
White key 11 starts/retriggers using the currently configured shape, depth and
length, allowing any custom depth to be used; white key 10 stops automation.
The other existing stop keys (12–16) retain their behavior.

## Momentary FX timing

Chopper now repeats one complete gate cycle per sixteenth note while held:
half the cycle open, half closed (16 chops per 4/4 bar). At 120 BPM this is a
125 ms cycle: 62.5 ms open, 62.5 ms closed. It starts open on keypress; tempo
changes update the rate while retaining its phase. Release still returns to the
live signal through the existing wet fade. Gate gain is smoothed rather than
low-pass filtering the audio stream itself.

Tape stop now slows linearly from normal speed to zero in 400 ms (17640 frames
at 44.1 kHz), rather than exponentially falling away near the beginning.
Amplitude is retained through most of the slowdown, then fades during the final
80 ms. The moving read head uses linear interpolation. Once stopped, output
stays silent while held; release returns to live audio. The existing capture
ring and its write guard are retained; no additional audio buffer is allocated.

## Scoped review and pending verification

Main: navigation, instrument labels, mixer cycling/sliders, beat highlight and
continuous-depth UI. Audio FX: sample-rate sixteenth gate, 400 ms tape-speed
envelope, bounded two-point tape interpolation and existing wet release. Audio:
the existing
control-queue consumer decodes the wider depth and updates eight fixed lanes.
The native radius is precomputed on start/depth commands, not per sample or tick.
The modulation tick retains its previous wave calculation and output clamps.
Baseline hardware: FM-1 / X0X 1.2.1, existing SDK/toolchain and execution model.
No synthesis, storage schema, loader, clock or driver changes. The internal
queue payload changes; the SDK ABI and persistent formats do not.

| Category | Status / evidence |
| --- | --- |
| Target / build / ABI | PASS for compilation/package scope: live7 built with the matched toolchain/SDK and retained manifest, size, register and loader checks. Tests are intentionally excluded. |
| Audio hot path / numerics | PASS for source bounds/structure: normalized radius precomputed on commands, fixed eight-slot scans, existing tick clamps, bounded stereo gate/envelope/interpolation. Chopper reciprocal is once per block, not per sample. No allocation/I/O/logging/waits/double/math-library additions. Wave*radius fits int32. Generated code/cycle cost remains UNVERIFIED. |
| Execution ownership / synchronization | PASS for source scope: UI remains on main; complete start/depth updates use the existing SPSC queue. Renderer owns lane writes; depth-only updates retain base/phase. |
| Memory / storage / I/O | UNVERIFIED for target totals/stack. Source budget: bounded 28-byte title buffer on UI stack, one extra radius byte per lane (8 pool bytes), one mixer-selection byte, bounded beat-display state, and 12 bytes of audio FX counter/phase/gain fields. No extra canvas/audio buffers, persistent state or storage operations. |
| Dependencies / licenses | PASS: no new dependencies/assets; existing engine voice names/fonts/notices reused. |
| Compatibility / package / recovery | Persistent formats unchanged; new package and device/recovery behavior UNVERIFIED. No package replaced or device flashed. |
| Host / browser validation | UNVERIFIED: intentionally not run. Navigation regressions and classic fixture gestures must be updated/checked before the next release. |
| Hardware real-time validation | UNVERIFIED: check physical chord consumption, cancellation, FX/note release and return to LIVE on the FM-1. |

Before building, verify standalone SEQ/GLO/HOME stay in performance; deliberate
entry chords consume SEL; HOME returns from editor, settings and confirmations;
mute/mix/tap-tempo combinations still work; selected drum labels change with keys
and PRESETS. Re-run relevant native/browser scenarios after approval.

Also exercise depths 0/10/64/127, low/high centers, target max 63/127, rejection
of -1/128, live depth edits without center/phase drift, custom-depth start with
white key 11, and LED bounds with depths 0/127. None of these checks has been run.
Verify LFO/SELECT cycle wrapping and per-track knob mapping for every mixer
quantity; centered pan, mute markers, HOME+SELECT tempo, and stopping/external
clock loss during a BPM pulse. Visually inspect the four columns at 240x240.
For FX, measure 16 gate cycles/bar at several tempos, including held tempo
changes; check full-band audio during open gates and release at every phase.
Verify tape speed reaches zero at 400 ms, stays silent while held, remains
audible during the early slowdown, and safely wraps the capture read head.
Run browser waveform/duration assertions and listen after build approval.

## Live7 build results — no tests run

Firmware source checkpoint: `c757989` (documentation-only build records may follow).
Built using `tools/build-fm1-wsl.sh --release 1.2.1-live7` with the existing
matched JieLi toolchain and AC79 SDK. No native, browser, functional, regression,
listening or hardware tests were run for this build, as requested.

- Emulator: 526356-byte WASM, compiled with X0X_VERSION=1.2.1-live7 via
  tools/build-emu-wsl.sh. It was not launched or exercised.
- Target app: 440540 bytes.
- Firmware package: 609682 bytes, identity FM-1_9010201.
- Package: build/x0x-1.2.1-live7.fwsc.
- SHA-256: 751774c28759275f0334de1742b4d8adf7e0caa72ef206487bdc048bb8979fa1.
- Ordinary RAM: 96428 / 98304 bytes (1876 free).
- Pool: 331752 / 344064 bytes (12312 free), retaining the 8192-byte reserve
  and leaving 4120 allocatable bytes above it.
- Build checks: 909 call-free RAM-code instructions, no software-double
  routines, register access confined to HAL, loader/package checks retained.

These are build/link observations, not runtime evidence. Memory totals PASS for
static linker scope; peak stack remains UNVERIFIED. Source-level bounds and
ownership review are recorded above; new DSP instruction cost, behavior, audible
quality, navigation and hardware deadlines remain UNVERIFIED until tests are
separately authorized. Storage formats, dependencies and licenses are unchanged;
actual installation/recovery remains UNVERIFIED. Nothing was flashed.

## Unbuilt follow-up: visible momentary filter position

This source follow-up is not included in the compiled live7 artifacts above.
No rebuild or tests were requested/run for it.

Momentary FX now retains four left-to-right sliders (K1 filter, K2 pump,
K3 delay feedback, K4 reverb level), even while a gesture is held. The filter
is bipolar with a center mark at 64 and a 0–127 position readout. Filter and
pump positions read the engine's actual pots, so temporary LP/HP/pump overrides
are visible rather than displaying the unchanged saved project values.
The header names a held gesture; the footer names the actual filter mode and
whether a gesture is held. Releasing restores the underlying live readout.

Source review: UI readback/drawing and latched-layer priority only; existing
getter functions, fonts and canvas reused. No audio processing, queue protocol,
persistent storage, dependency or loader changes. The loops stay bounded to
four displayed controls. Target build/ABI, exact memory/stack, functional/browser
behavior, package/recovery and hardware timing are UNVERIFIED for this follow-up.

## Unbuilt follow-up: instrument sliders and numeric alignment

Instrument controls now occupy four columns in physical K1–K4 order. Continuous
303 and drum parameters use sliders scaled to their parameter descriptor's
native range; named choices such as waveform retain text. Active automation
values are shown when available. Mixer pan and individual drum pan use horizontal
bipolar sliders with a center mark. Numeric readouts are right-aligned, including
the BPM, bar counter and existing automation/director controls. The selected drum
instrument remains named in the header. Fonts remain 20/24/36 px.

This source-only change is not in the live7 firmware or emulator artifacts.
No build or tests were run, following the user's instruction to ask first.

| Compliance category | Status and evidence |
| --- | --- |
| Target / build / ABI | UNVERIFIED — no rebuild for this follow-up; live7 remains the compiled baseline. |
| Audio hot path / numerics | PASS, source scope — changes are UI drawing only; no renderer or DSP changes. |
| Execution ownership / synchronization | PASS, source scope — existing main-loop parameter getters and automation readback reused; bounded four-control loops. |
| Memory / storage / I/O | UNVERIFIED — fixed local text buffers and existing canvas reused; target size and peak stack require a build/measurement. No storage or peripheral changes. |
| Dependencies / includes / licenses | PASS, source scope — no dependencies, assets or includes added; existing notice retained. |
| Compatibility / package / recovery | PASS for source scope — no persistent format, loader or package contract changed. Actual target package/recovery remains UNVERIFIED. |
| Host functional validation | UNVERIFIED — no tests or browser exercise authorized for this follow-up. |
| Hardware real-time validation | UNVERIFIED — no device validation; inspect display legibility, slider endpoints/center and UI responsiveness during playback after approval. |

## Live8 build results — no tests run

Firmware/emulator source checkpoint: `1fa8670`. This build includes both formerly
unbuilt display follow-ups and the SEQ=LIKE / GLO=RETURN remap. The existing
ENV+OCT+ and LFO+OCT- gestures still work. SEL+SEQ/GLO retain classic access.
The LIKE helper reuses the existing main-loop capture mask, selected-part mask
and bounded four-part pattern snapshot; RETURN uses the existing perform queue.
No new audio/DSP logic, persistent fields, dependencies or buffer allocations.

Commands: `tools/build-fm1-wsl.sh --release 1.2.1-live8`, followed by
`X0X_VERSION=1.2.1-live8 tools/build-emu-wsl.sh`, using the existing matched
JieLi toolchain/AC79 SDK and Emscripten 3.1.69.

- Target application: 441720 bytes.
- Ordinary RAM: 96428 / 98304 bytes (1876 free).
- Pool: 331752 / 344064 bytes (12312 free, 8192-byte reserve retained).
- Firmware: `build/x0x-1.2.1-live8.fwsc`, 609682 bytes, FM-1_9010201.
- SHA-256: `00a080d01d89e30df8dd80921b689522505b91815e531c2ead0fd4fc1631834f`.
- Matching emulator: 531667-byte WASM. Optional page voice absent; existing
  screen-reader support remains available.
- Build integrity checks: 909 call-free RAM-text instructions, no software-double
  routines, HAL-only register access; retained SDK/loader/package checks passed.

Compliance supersedes the unbuilt statuses above: target/build/ABI PASS for
compilation/link/package scope only; audio hot path/numerics and execution
ownership PASS for the unchanged DSP and bounded UI/capture source scope;
memory PASS for static linker budgets, peak stack UNVERIFIED; dependencies and
licenses PASS (none added); compatibility PASS for unchanged formats/contracts,
physical installation/recovery UNVERIFIED. Host functional/browser/listening
validation and hardware real-time validation remain UNVERIFIED. No tests were
run, no emulator runtime behavior was exercised, and no hardware was flashed.
After test approval, validate four-column controls, numeric alignment, pan
center/endpoints, held filter readback, direct LIKE/RETURN and retained modifier
gestures, plus the earlier live7 navigation/automation/FX scenarios above.

## Unbuilt follow-up: consistent Auto / Director columns and cleaner pan

Baseline: live8 source `1fa8670`, build record `3655aa0`. Changes are confined to
main-loop LIVE drawing in `live_surface.h`, with this documentation update.
Auto now follows physical left-to-right K1 destination, K2 depth, K3 bars,
K4 shape. Depth uses the same vertical fader as instrument/mixer controls;
shape adds a bounded 24-point contour above its name. Director also uses four
columns: K1 Weird, K2 Full, K3 Bars, K4 Next. Its two continuous controls have
vertical sliders, and section choices use short names that fit at 20 px.
The current/pending section context elsewhere retains full names.
Pan uses a thin rail, a separate center tick and a compact inset handle;
value 64 maps exactly to center, with both extreme handles inside the rail.
20 px minimum fonts and right-aligned numeric readouts are retained.

No build/tests requested or run for this patch; the served emulator remains
live8. No parameter mapping, automation phase, section scheduling or DSP changes.

| Compliance category | Status and evidence |
| --- | --- |
| Target / build / ABI | UNVERIFIED — source-only changes after live8, no compilation. |
| Audio hot path / numerics | PASS for source scope — UI-only integer drawing, no audio-path edits. |
| Execution ownership / synchronization | PASS for source scope — existing main-loop getters/canvas reused, four-control and 24-point bounded loops. |
| Memory / storage / I/O | UNVERIFIED — fixed local buffers and existing canvas; new linker/stack totals unmeasured. No storage/peripheral changes. |
| Dependencies / includes / licenses | PASS — no dependencies/assets/includes added, notice retained. |
| Compatibility / package / recovery | PASS for unchanged persistent and loader contracts; installation/recovery UNVERIFIED. |
| Host functional validation | UNVERIFIED — builds and tests await separate authorization. Check all columns, shape names/contours, pan center/extremes and long section choices. |
| Hardware real-time validation | UNVERIFIED — check legibility and redraw responsiveness during loaded playback on FM-1. |

## Live9 scope and pre-build review

Includes the Auto/Director/pan follow-up plus latched Momentary/Delay/Reverb FX
views. FX taps and SELECT cycle views, HOME+SELECT retains tempo, and white-key
gestures retain their existing master targets. Four knobs reuse existing FX
parameter references: delay time/feedback/tone/return and reverb decay/tone/HPF/
return. Delay division uses the existing named choices. New finite view state
uses `enum eLiveFxView` and a count sentinel, resets at initialization, remains
session-only and is not serialized. Gesture release retains existing behavior.

Source review: changes execute in the UI main loop, retain the existing command
publication and getter mechanisms, add no DSP/math in the render path, no waits,
allocation or I/O in audio. Loops are bounded; drawing clamps descriptor ranges.
Dependencies/includes/licenses and storage/package contracts remain unchanged.
Build/ABI, new linker/stack totals, functional validation and hardware timing
are pending. Tests are explicitly excluded; documentation screenshots will be
captured from WASM without regression assertions or audio qualification.

## Live9 build and publication record

Compiled application source: `2b570c9`. Subsequent capture/documentation changes
do not change the compiled application. Built with the existing matched JieLi
toolchain and AC79 SDK using `tools/build-fm1-wsl.sh --release 1.2.1-live9`;
emulator via `X0X_VERSION=1.2.1-live9 tools/build-emu-wsl.sh` (Emscripten 3.1.69).

- App 442704 bytes; ordinary RAM 96428 / 98304 bytes; pool 331752 / 344064,
  preserving the 8192-byte reserve.
- Firmware `build/x0x-1.2.1-live9.fwsc`, 609682 bytes, FM-1_9010201.
- SHA-256 `8d2763381dc9b0cc7f73df35aac6fc458c2c220d0db5257cd32769655e8f35e7`.
- Matching emulator 534342-byte WASM; optional page voice absent.
- Retained build checks: 909 call-free RAM-text instructions, no soft-double
  routines, HAL-only register access, SDK/loader/package identity/size checks.
- Documentation captures: `node tools/capture_live_screens.mjs`; nine actual
  240×240 WASM framebuffer PNGs. Framebuffer byte order matches the browser.
  Captures are documentation evidence only; no functional/audio assertions run.

| Compliance category | Status and evidence |
| --- | --- |
| Target / build / ABI | PASS for compile/link/package scope — matched toolchain/SDK and retained integrity checks above. |
| Audio hot path / numerics | PASS for source scope — UI-only additions; audio processing unchanged, build rejects soft-double routines. |
| Execution ownership / synchronization | PASS for source scope — bounded main-loop view/drawing logic uses existing getters and parameter publication; no new queue or ownership. |
| Memory / storage / I/O | PASS for static linker budgets above; peak stack UNVERIFIED. Existing canvas/storage/peripheral contracts unchanged. |
| Dependencies / includes / licenses | PASS — no firmware dependencies or assets introduced, existing notices retained; capture utility uses Node built-ins. |
| Compatibility / package / recovery | PASS for unchanged persistent formats and retained package checks; physical installation/recovery UNVERIFIED. |
| Host functional validation | UNVERIFIED — no test suites or audio/listening tests run; nine documentation screenshots captured and visually reviewed for publication. |
| Hardware real-time validation | UNVERIFIED — no hardware flashed or measured; loaded playback, timing/stack/soak and recovery remain pending. |

After approval, exercise FX view cycling in both directions, time division
bounds, each return control, held gestures/release across views, manual sound
and mute preservation, plus the earlier Auto/Director/navigation/FX scenarios.

## Unbuilt follow-up: compressor, combined 303 DRIVE and repeated selection

Baseline: published live9, application `2b570c9`, source/docs `81506e1`.
FM-1/AC79, existing JieLi/SDK and 44.1 kHz audio execution model retained.
Changed functions are main-loop UI mapping, drawing and gesture handlers in
`ui.c`, `live_surface.h`, `performer_ui.h`. Audio render/DSP unchanged; previous
live9 image/RAM/pool numbers above are baseline only, not new measurements.

- FX/SELECT cycles Momentary, Delay, Reverb, Compressor, Comp Detail.
  Compressor K1–K4: amount macro, attack, release, dry/wet mix.
  Comp Detail K1–K4: threshold, ratio, makeup, kick pump. The amount macro
  intentionally updates threshold/ratio/makeup through the existing setter;
  subsequent individual edits remain possible. Existing saved parameters reused.
- LIVE 303 extra controls: Accent, Wave, combined Drive, Slide. No separate
  type chooser on LIVE. Combined position 0 bypasses; 1–63 uses SOFT amounts
  `1 + floor((position-1)*126/62)`; 64–127 uses RAT, rank `position-63`.
  RAT ranks 1–5 map 1:1; ranks 6–64 map `6+floor((rank-6)*121/58)`.
  Examples: position 1→SOFT1, 63→SOFT127, 64→RAT1, 68→RAT5,
  69→RAT6, 127→RAT127. Only RAT has the soft toe, per user correction.
  Existing DSP type/amount fields remain stored separately; loading old settings
  does not rewrite them. The combined display uses the nearest representable
  position. Turning Drive writes both existing parameters; linked 303s receive
  relative changes independently. No added encoder acceleration skips the toe.
  Switching at 63/64 intentionally changes SOFT127 to RAT1; audible behavior
  and the existing two-command publication at that boundary require validation.
- Unmodified repeated selection of the focused black key calls the same EDIT
  helper: enter native sound from another mode, then toggle native/extra.
  Selecting another part still enters its native controls; SEL linking, HOME
  mutes, REC solos and Mixer black-key mutes retain priority.

| Compliance category | Status and evidence |
| --- | --- |
| Target / build / ABI | UNVERIFIED — no build authorized for this follow-up. |
| Audio hot path / numerics | PASS for source scope — integer mapping outside audio, existing DSP setters/processing reused, no renderer edits. |
| Execution ownership / synchronization | PASS for existing structural ownership — main-loop handlers use existing pref setters/command queue and bounded part loops; paired parameter audible behavior UNVERIFIED. |
| Memory / storage / I/O | UNVERIFIED for new target image/stack; no dynamic allocation, new audio buffers, storage fields or I/O added. |
| Dependencies / includes / licenses | PASS — no new dependencies/includes/assets, existing notices retained. |
| Compatibility / package / recovery | PASS for unchanged storage/package contracts; native legacy pots retained. Device installation/recovery UNVERIFIED. |
| Host functional validation | UNVERIFIED — no tests run. After approval, sweep all 128 Drive positions/inverse readback, boundaries and linked settings, compressor macro/detail/save restoration, repeated-key modes and modifier priorities. |
| Hardware real-time validation | UNVERIFIED — no hardware flashed/measured; listen for boundary clicks and verify encoder response, worst load and headroom after authorization. |

Not rebuilt, captured, published or tested. Public/local served artifacts remain
live9; this section describes source changes for a future build.

### 303 extra K4: transpose instead of slide

The freed fourth control is now TRANS, −24..+24 semitones, beside Accent,
Wave and combined Drive. It reuses the existing per-303 current-pattern
`R_BTRANS` field (stored 0..48, center 24). Notes are not rewritten. Display
uses a centered bipolar vertical slider and signed right-aligned values;
linked selection adjusts each selected 303 relative to its existing transpose.
The existing sequencer applies transpose at note events and clamps the result
to MIDI 0..127, including outgoing sequencer MIDI. It does not instantly retune
an already held note, and does not transpose incoming MIDI performance notes.
Pattern save/load and musical capture retain their existing transpose behavior.

Source-only mapping/drawing change in `ui.c` and `live_surface.h`; main-loop
getter/setter path and existing shared pattern ownership retained. No sequencer,
DSP, queue, format, allocation, dependencies, includes or license changes.
Compliance: audio-path/numerics, existing ownership, dependencies/licenses and
unchanged format/package contracts PASS for inspected source scope. Build/ABI,
new linker/stack totals, host behavior, physical recovery and hardware real-time
validation remain UNVERIFIED. No builds/tests/captures/publication run.
After approval, check −24/0/+24, signed display/center, independent and linked
303 edits, pattern switching/save/load/LIKE/RETURN, and note-range clipping.

## Live10 build record — no tests run

Application source checkpoint: `43e24e2`. Includes compressor tuning, combined
303 Drive with RAT-only toe, repeated focused black-key EDIT toggling and
current-pattern ±24-semitone transpose. Later README/build-record updates do not
change the compiled application. Built for FM-1 using the existing matched
JieLi toolchain and AC79 SDK:
`tools/build-fm1-wsl.sh --release 1.2.1-live10`, then
`X0X_VERSION=1.2.1-live10 tools/build-emu-wsl.sh` (Emscripten 3.1.69).

- Application: 443704 bytes.
- Ordinary RAM: 96428 / 98304 (1876 free).
- Pool: 331752 / 344064 (12312 free), retaining 8192-byte reserve.
- Package: `build/x0x-1.2.1-live10.fwsc`, 609682 bytes, FM-1_9010201.
- SHA-256: `d57c4c7680a27c5c3b7ea6d566c4ae1bd6571f5c933c14481eca2339896b77aa`.
- Matching emulator: 537468-byte WASM; optional page voice absent.
- Retained build checks: 909 call-free RAM-text instructions, no soft-double
  routines, HAL-only register access, SDK/loader/package integrity checks.

Compliance: target/build/ABI PASS for compile/link/package scope; audio hot
path/numerics and execution ownership PASS for reviewed UI-only changes using
existing setters/pattern fields, with paired Drive-command audible behavior
UNVERIFIED. Memory PASS for static linker budgets, stack UNVERIFIED.
Dependencies/includes/licenses PASS (unchanged). Compatibility PASS for unchanged
storage/loader contracts, physical installation/recovery UNVERIFIED. Host
functional and hardware real-time validation UNVERIFIED: no tests, listening,
browser runtime exercise or fresh screen captures run for this build. No device
flashed. The concrete pending checks are listed in the follow-up sections above.

Local install/emulator pages are prepared for live10. Source and build record
are committed locally; no GitHub push or public Pages deployment requested.

## Live11 implementation and validation scope

Baseline: live10 application `43e24e2`, source/build record `6122972`. Board and
bootloader/package identity unchanged: FM-1 / AC79, FM-1_9010201, existing matched
JieLi/AC79 SDK. 44.1 kHz stereo, engine chunks ≤256 frames within the existing
512-frame I2S half (~11.61 ms). Hardware timing remains unmeasured.

Changes: new `live_drums.h` and `live_quantized_fx.h`, engine/render scheduling,
main-loop performer controls/drawing, and a shared implementation wrapper in
`master.c` retaining the previous stereo path as well as an unfiltered variant.
Drum-bus filter reuses the existing master's prepared cutoff/resonance
coefficients, with four independent state pairs for drum L/R and their reverb/
delay sends. It runs after the 808 worker has retired and before mixing 303s.
No audio buffers added. Mode weights crossfade over 96 samples; cutoff glide,
SVF arithmetic and denormal flushing follow existing master filtering. Bypass
is exact after the weights return to zero. Master compression/limiting stay
global; existing send-effect tails bypass the drum filter.

UI sends complete commands on the existing SPSC queue (named subcommands 253
momentary, 254 roll, 255 reset), with bounded audio-owned state and no new shared
staging. Momentary starts wait for the 909's next step callback before drum hits;
release cancels a pending start or restores an active override. The chopper's
open edge resets at each 16th; its gain is open at the attack and closes during
the tail. Master processing and audio gestures now run per sequencer subchunk,
so a front cannot retroactively affect earlier audio in the same render block.
Saved pot snapshots restore only the regular held gesture; rolls are separate.

Rolls: white 10/11/12 in every FX view, 1/8, 1/16, 1/32, current snare of the
last focused kit. A deliberate roll auditions a muted pattern voice without
changing its state; whole-kit mute wins. It replaces sequenced snare triggers
while active, preserves pattern data, and leaves the final snare tail on release.
Midpoint hits split the existing subchunk loop and follow half the actual
upcoming interval, including swing. Rolls require internal clock; transport stop,
unsupported clock/length, mode change or key release cancels them. Effects and
rolls are discarded on project reset. All audio loops have fixed small bounds;
no allocation, I/O, logging, locks, waits, new math-library calls or doubles.
Coefficient divide/branch costs and peak stack still need target measurement.

New WASM tests cover all 128 combined Drive positions and inverse readback,
transpose bounds, repeated selection, compressor controls, all nine quantized
effect onsets, early cancellation, chopper attack/tail phase, roll rates and
simultaneous LP/knob/release/stop, finite/bounded audio, isolated 303 bit-identity
under drum filtering, and audible change on isolated drums. Browser-only
readback/counters are behind X0X_WEB and absent from target code/state.
Legacy scenario fixtures now explicitly use SEL+HOME to reach classic views;
their pattern/storage/audio assertions remain. The probability-reset fixture
needs one such gesture because it closes settings and enters patterns together.
Effect fixtures allow the new next-16th onset rather than assuming immediate FX.

The first run identified those stale navigation/timing fixtures and a test-export
linkage error (fixed through read-only engine getters). Initial isolated-drum
fixture had no generated groove; it now generates one and asserts an audible
reference before routing comparisons. Three external DSP comparisons could not
run without ../schwung-9W9, ../schwung-8W8, ../schwung-303. The runner now supports
explicit X0X_SKIP_EXTERNAL_REFS=1 for that scoped run; default requirements stay
unchanged. TB3PO reference is also absent; sequencer tests run with that optional
comparison omitted. Retired breakbeat scenarios remain explicitly skipped.

Pre-build source gate: audio hot path/numerics and ownership PASS for inspected
bounded structure, dependencies/includes/licenses PASS (no new firmware deps,
notices retained), compatibility PASS for unchanged persistent/loader contracts.
Target/build/ABI, updated memory/stack, complete host validation and hardware
real-time/recovery remain UNVERIFIED until the following results are recorded.

Restore ordering correction: `app_restored()` now queues gesture reset before
applying the loaded sound, in addition to its UI initialization reset. Otherwise
an active old filter snapshot could restore over newly loaded pots. A WASM-only
test callback simulates storage completion at a stopped boundary before another
render has retired the old gesture; it invokes the actual restore function.
The regression saves filter 64, moves to 54, activates temporary LP, restores,
and asserts both the project mirror and actual engine return to 64 with no
active/pending effect or roll. It passes. This test hook is absent on FM-1.

## Live11 final build and validation results

Final application source: `6e841fd` (main feature commit `a5b14ac`). Later changes
are this build record only. Firmware built with the existing matched JieLi
toolchain / AC79 SDK via `tools/build-fm1-wsl.sh --release 1.2.1-live11`.
The final scoped regression command rebuilt host and matching WASM with
`X0X_SKIP_EXTERNAL_REFS=1 X0X_VERSION=1.2.1-live11 tools/test-fm1-wsl.sh`.
Exit status 0: all available tests passed, including all 46 supported application
scenarios and all four emulator suites. The initial unrestricted run explicitly
failed the three unavailable reference comparisons; those were not passed.

- App: 446148 bytes.
- Ordinary RAM: 96512 / 98304 (1792 free), +84 bytes from live10.
- Pool: 331752 / 344064 (12312 free), 8192-byte reserve retained.
- Package: `build/x0x-1.2.1-live11.fwsc`, 609682 bytes, FM-1_9010201.
- SHA-256: `568972d708a42d8979b779a2b353a287a1492890f98efc2740eb28b6c98fb9ad`.
- Final emulator: 542524-byte WASM; Emscripten 3.1.69.
- Retained build checks: 909 call-free RAM-text instructions, no soft-double
  routines, HAL-only register access and SDK/loader/package integrity checks.
- Generated-code review: new unfiltered master entry calls the existing shared
  stereo implementation; drum SVF/roll control are inlined into existing render
  and event paths. Division and FPU instruction costs are not target-measured.
- Final WASM/host match: 168021 samples, peak 0.261, maximum difference 3.05e-5
  (16-bit WAV rounding), framebuffer and lights present.
- Captured repeats: 1/8 10584, 1/16 5292, 1/32 2646 frames; maximum cycle error
  1.19e-7, peaks 0.156 / 0.124 / 0.094. Tape reaches silence, chopper gates audio.
- New live suite passed all cases described above, plus 808 target selection,
  whole-kit mute/unmute, early roll cancellation and the restore-order case.
- Native master/stereo/reverb, drum/hash, sequencer, generation/motif/director,
  motion, MIDI, storage/backup, installer/OTA/update-loader checks passed.
- Explicit skips: 3 absent external DSP references, 8 retired breakbeat scenarios,
  optional TB3PO external comparison. Optional browser page voice remains absent.
- Browser smoke: fresh isolated origin `127.0.0.1:8002` booted, generated/played,
  entered FX, accepted roll/filter keyboard input, cycled to Compressor with the
  correct four controls, and stopped. This is basic UI/AudioWorklet evidence;
  precise timing/concurrency assertions come from the WASM suites. Original
  emulator origin's saved project was not edited/reset. No listening verdict.
- Thirteen actual WASM framebuffer captures generated with
  `node tools/capture_live_screens.mjs`; new extra/compressor/roll views visually
  reviewed. They are documentation, not hardware screen/legibility measurements.

| Compliance category | Final status and evidence |
| --- | --- |
| Target / build / ABI | PASS for compile/link/package scope — matched compiler/SDK, retained build checks and identity above. |
| Audio hot path / numerics | PASS for inspected bounded source and generated-helper checks; single-precision existing SVF/filter coefficients, no new allocation/I/O/log/wait/math-library dependencies. Device instruction cost/headroom UNVERIFIED. |
| Execution ownership / synchronization | PASS for inspected queue/audio/worker structure and tested concurrency/release/restore scenarios. Existing bounded drop-on-full queue policy retained; stop/reset discard gestures. Extreme queue-pressure behavior remains UNVERIFIED. |
| Memory / storage / I/O | PASS for static linker and buffer-bound scope, no new audio buffers/storage fields; peak stack and flash/I/O contention on device UNVERIFIED. |
| Dependencies / includes / licenses | PASS — no new firmware dependencies; existing notices retained, screenshot utility uses Node built-ins. |
| Compatibility / package / recovery | PASS for unchanged persistent contracts, host restore and loader/package checks. Physical install/rollback/recovery UNVERIFIED. |
| Host functional validation | PASS for scoped suite above, with explicit unavailable/retired skips. Browser smoke is separate limited evidence. |
| Hardware real-time validation | UNVERIFIED — no hardware flashed, timed or soaked; no physical audio/USB output or listening qualification. |

Before hardware qualification, measure worst render/service cadence versus the
11.61 ms half-buffer deadline with both kits, two driven 303s, high resonance,
roll/filter plus repeat/FX tails, tempo extremes, busy UI/MIDI/USB; measure peak
stack, queue pressure, underruns and clipping, listen for mode/release clicks,
and verify stop/clock loss, save/restore and recovery on the actual FM-1.

## Unbuilt follow-up: revert separate drum-filter routing

User requested reverting the drum/mix split after live11. Baseline source
`7820ddc`; compiled application `6e841fd`. Source now restores the existing
stereo master filter on the complete mix, after shared delay/reverb returns.
The filter therefore affects drums, 303s and effect tails together. Removed the
four-channel drum-filter state/loop and the unfiltered master wrapper; master.c
and master.h match their pre-live11 implementation. Original drum/303/send
mixing order is retained. No extra mix buffers are introduced.

Per-event subchunk processing remains so momentary fronts stay beat-aligned.
Snare roll scheduling, independent roll/filter operation, chopper attack/tail
alignment and restore-order protection are retained. LIVE identifies FX as
GLOBAL; README/performer/emulator help reflect master filtering. Existing screen
captures still depict the published live11 build until refreshed after approval.
The WASM routing regression now requires an audible filter change for isolated
303s as well as isolated drums; it has been updated but not run.

Changed paths: engine render call, snare helper's removed filter/reset state,
master DSP wrapper/header, LIVE heading, routing assertions and documentation.
Audio execution remains in the same render owner after worker retirement;
filtering reuses the original master loop and prepared coefficients.

Compliance: audio hot-path/numerics, ownership, dependencies/includes/licenses
and unchanged storage/package contracts PASS for inspected source scope, with
master DSP source restored exactly to the prior implementation. Target/build/ABI,
new linker/stack totals, host functional validation, physical installation/recovery
and hardware real-time validation remain UNVERIFIED for this revert. No build,
tests, captures, flash or publication run. After approval, run master/stereo,
native scenarios and all four WASM suites, checking full-mix routing, synced FX,
roll combinations, stop/release and restoration. Served/public artifacts remain
live11 with the previous drum-only routing until a new build is requested.

## Live12 build and publication record — no tests run

Application source: `e423bb7`. User requested build and GitHub publication,
explicitly excluding tests. Built for FM-1 with the same matched JieLi toolchain
and AC79 SDK using `tools/build-fm1-wsl.sh --release 1.2.1-live12`; emulator via
`X0X_VERSION=1.2.1-live12 tools/build-emu-wsl.sh` (Emscripten 3.1.69).
This build supersedes the unbuilt routing-revert status above.

- App 445276 bytes.
- Ordinary RAM 96464 / 98304 (1840 free), 48 bytes below live11.
- Pool 331752 / 344064 (12312 free), 8192-byte reserve retained.
- Package `build/x0x-1.2.1-live12.fwsc`, 609682 bytes, FM-1_9010201.
- SHA-256 `0ae408a824285b57679847e7c280003c377b0fbad715c90cd3a0d770d7a39d36`.
- Matching emulator 541196-byte WASM; optional page voice absent.
- Retained automatic build checks: 909 call-free RAM-text instructions, no
  soft-double routines, HAL-only register access, SDK/loader/package integrity.

| Compliance category | Status and evidence |
| --- | --- |
| Target / build / ABI | PASS for compile/link/package scope, matched SDK/toolchain and retained integrity checks above. |
| Audio hot path / numerics | PASS for inspected source scope — original master filter restored; separate drum filter removed, no new renderer math/allocations/I/O/waits. Hardware cost UNVERIFIED. |
| Execution ownership / synchronization | PASS for inspected scope — existing render owner, worker retirement and queued gestures retained; sample-aligned subchunks retained for effect fronts. |
| Memory / storage / I/O | PASS for static linker/buffer scope above, no new buffers or saved fields; peak stack/device contention UNVERIFIED. |
| Dependencies / includes / licenses | PASS — unchanged dependencies/assets/notices; no new includes. |
| Compatibility / package / recovery | PASS for unchanged persistent/loader contracts and build integrity checks; physical install/recovery UNVERIFIED. |
| Host functional validation | UNVERIFIED for live12 — explicitly no test suites, browser exercise, listening or fresh captures run. Updated full-mix routing assertion remains unexecuted. Earlier live11 results are historical, not validation of this revert. |
| Hardware real-time validation | UNVERIFIED — no device flashed, timed, listened to or soaked. |

README and guide describe full-mix filtering. Existing live11 screen captures
are reused and the README calls out the outdated DRUM DJ label. No screenshots
were regenerated because doing so would execute the emulator. After separate
approval run the master/stereo, native scenario and four WASM suites described
above, then check the changed routing on hardware. Previous published firmware
downloads are retained alongside the live12 installer and matching emulator.

## Phrase offset first step — source prepared 2026-11-27, unbuilt/untested

Baseline: source `54137ff58e4ddc1990ef798ec5ae4b2bd62776c9` (Live12), clean
tracked working tree before changes; no git submodules reported. Target remains
M-VAVE FM-1, unchanged board/loader/SDK/toolchain/build flags from the Live12
record above. No new target or emulator artifact was made.

Scope: fifth black key opens a 303-only PHRASE surface. K1 rotates complete
steps within the active length; clockwise delays them, counterclockwise advances
them. Existing part keys keep this surface when choosing A/B; other surfaces
retain their current mappings. K2–K4, PRESETS and unmodified white keys are inert
here. The fixed beat grid shows the whole phrase, pitch contour, accents, ties,
slides and current sequencer position. Text uses existing 20/24 px fonts.

The shift is stored by permuting the existing steps, not by adding a persistent
offset field. This retains project byte layout and makes current LIKE/RETURN,
musical undo/redo and SAVE paths carry the placed phrase. Hidden steps beyond
length are untouched. Generator config, transpose, sound, mix, drum patterns and
manual mutes are unchanged by rotation. New phrase generation intentionally
replaces the phrase; DEVELOP edits the already placed steps. No AcidBox code or
sample assets imported yet, and no autonomous Director behavior added.

Execution: `live_knob -> engine_phrase_rotate -> engine_perform_request` runs
in main; the bounded three-reversal permutation works on existing staging only,
with constant scratch space. Selected phrases require forward/sixteenth playback,
length 1–64 and automatic mutation off. Existing busy rejection and source hash
validation prevent collision with captures, Director publication or stale pattern
selection. Busy/unsupported requests are reported rather than queued silently.
`engine_render -> motif_service -> perform_publish` still validates and copies
the completed musical snapshot at a block boundary, before sequencer rendering.
No immediate note-on is added, transport/playhead stays in place, existing note
release/tie handling remains responsible for subsequent events. Device cadence
remains 44.1 kHz stereo, render calls capped at 256 frames; the existing 512-frame
I2S half-buffer deadline is about 11.61 ms. Physical continuity/timing unmeasured.

Prepared checks (NOT RUN): motif host cases cover all lengths 1–64 and shifts
−64..+64, inverse rotation, complete note/flags permutation, hidden-step/config
preservation, malformed lengths and LIKE recall. Real-WASM performer cases cover
direct entry, K1 direction/wrap, inactive K2–K4, independent B, undo/redo,
LIKE/RETURN, selection retention, HOME exit and finite playback. A web-only
readback exports packed note/flags for those checks; it adds nothing to hardware.
After authorization build firmware and emulator, run motif and emulator performer
regressions plus retained build/package checks, then inspect the actual display.
Hardware follow-up: rotate while playing slide/tie-heavy phrases, test external
MIDI note-off, linked A/B, save/reload, rapid turns/busy handling and peak load.

| Compliance category | Status and evidence |
| --- | --- |
| Target / build / ABI | UNVERIFIED — no compilation requested/performed; target, build flags and loader contract unchanged in source. |
| Audio hot path / numerics | PASS for inspected structural scope — rotation and drawing are main-loop work; existing bounded publish/copy path reused; no new sample-loop math, allocation, I/O or waits. Target instructions/cost UNVERIFIED. |
| Execution ownership / synchronization | PASS for inspected scope — existing exclusive staging/mailbox, pattern/source-hash validation and render-owned publication retained; explicit busy rejection. Audible continuity UNVERIFIED. |
| Memory / storage / I/O | PASS for inspected fixed-size/layout scope — no new hardware state buffers or stored fields; only constant scratch for main-loop permutation. New linker/peak stack totals and save round-trip UNVERIFIED. |
| Dependencies / includes / licenses | PASS — no new dependencies/includes/assets, existing GPL notices retained. |
| Compatibility / package / recovery | PASS for source layout scope — pattern/project serialization, package and loader code unchanged; target install/recovery and persisted round-trip UNVERIFIED. |
| Host functional validation | UNVERIFIED — regression cases added but not executed, per standing user preference to ask before building/testing. Source diff reviewed only. |
| Hardware real-time validation | UNVERIFIED — no device flashed, timed or listened to. |

## Delay grid — source prepared 2026-11-28, no build/tests

On top of the unbuilt phrase-offset work, TIME now enumerates exactly 1/32,
1/16, 1/4, 3/8, 1/2, 5/8, 6/8, 7/8, 1/1. Quarter-note beat multipliers are
0.125, 0.25, 1, 1.5, 2, 2.5, 3, 3.5, 4. Named enum/sentinel bounds the tables,
descriptor and DSP lookup. Default is 1/4, the nearest new option to the old
3/16 default. Legacy saved values and nonempty delay-time motion values migrate
to nearest musical lengths under sound revision 7, after the stream loads.
MOT_NONE remains untouched; old matching lengths retain their durations.
The object layout/package/loader are unchanged; downgrading to pre-revision-7
firmware does not reverse the new selection IDs. Retain an old project backup
if returning to an earlier build.

Changed: fxbus.h/c division enum/names/beat lookup/default/bounds; x0x.h and
project.c sound revision/migration; drum909 host comparison iteration bound;
performer guide. Baseline remains Live12 plus prepared offset changes. DSP
execution model is unchanged: existing queued parameter/BPM control path calls
fx_retime; process_st uses the prepared time. Migration runs only during project
load, not in audio. No new audio buffers, rendering loops or allocations.
The existing delay-capacity fallback still halves requests until they fit the
unchanged 55432-sample buffer; a long selected division may therefore sound at
half/quarter its nominal duration. This patch changes choices, not delay capacity.

Compliance: target/build/ABI UNVERIFIED (no build); hot-path/numerics PASS for
source scope (float constants, bounded table, original retiming/fallback);
ownership/synchronization PASS for source scope (existing queued application);
memory/storage/I/O PASS for inspected fixed-size/layout scope, new totals and
round-trip UNVERIFIED; dependencies/includes/licenses PASS (no additions);
compatibility/package/recovery UNVERIFIED for revision-7 migration/physical
rollback, package/loader source unchanged; host functional validation UNVERIFIED;
hardware real-time validation UNVERIFIED. No tests, build, emulator execution,
captures, flash, commit or publication performed for this change. After approval,
check all nine displayed choices/timing/bounds, old/current project reload and
motion-lane conversion with MOT_NONE, tempo folding and stereo delay rendering.
External 9W9 comparisons need musical-time alignment because their division
indices/default grid differ intentionally from this new selection grid.

## Roadmap step 1 — generation source pass, awaiting build/audition

User approved following the five-step roadmap in order, retaining the standing
no-build/no-tests instruction. Baseline remains source `54137ff` plus unbuilt
phrase-offset and delay-grid work. FM-1 board, loader, SDK/toolchain and build
flags remain those recorded for Live12. No new artifacts or qualification.

Added `seq/acidgen.h`, used only for LIVE `PERFORM_NEW` in main-loop staging.
It takes AcidBox as a design reference for beat-dependent occupancy and weighted
pitch choice, adding an eight-step recurring motif, independently selectable
accent/slide flags, and a B response that leaves space around A. It retains the
existing six scale vocabularies rather than copying AcidBox's exact note pools.
This is an independent adaptation, not a bit-identical AcidBox generator. The
reference URL/author/license attribution is recorded in the header. Classic
TB-3PO generation/mutation remains unchanged; DEVELOP changes the already placed
phrase. Dense drums add seed-selected electro pickups, final-beat fill candidates
and call/response percussion. Fullness through 75, hat choking, nested density,
kit role mapping and weirdness/count independence retain their source rules.

B-only discovery snapshots unselected A as a read dependency, with automatic
mutation off and publication checking its pattern ID/hash. A is never included
in B-only writes/undo. Existing staging buffers and mailbox publication are reused;
no synthesis, send routing or sample changes. Automatic evolving fills/ramps and
the section definitions remain roadmap steps 2/3.

Shared performance root uses the removed brightness byte at settings offset 17,
with a compile-time layout guard and sound revision 8. Encoding is OFF=0 and
C..B=1..12; newly initialized projects use A. Older/invalid settings migrate to
OFF; ancient short settings missing the revision byte are explicitly revision 0.
The sequencer reads one byte at note events and adds root minus phrase generator
root to the existing note/transpose calculation, clipping MIDI 0..127. Both audio
and MIDI use that same result and existing note-off ownership. A root change does
not rewrite steps, reset transport or force a held/tied note retrigger. Incoming
live MIDI pitches remain unchanged. LIKE/RETURN/undo carry phrases and anchors;
shared root stays outside musical snapshots and is saved with settings.

The sixth black key opens a four-control GENERATE surface: ROOT, DENS, ACCENT,
SLIDE. Only ROOT alters current playback; the other knobs configure the next
explicit OCT+ discovery. A/B selection retains GENERATE. White keys and PRESETS
are inert here; sound macros and synth edits cannot happen accidentally. Existing
classic ROOT redirects to the shared root when enabled, preserving the phrase's
stored pitch anchor. The fifth black key remains the prepared offset view.

Execution: generator/drum family selection, staging and screen drawing are main
loop work. Publish remains `engine_render -> motif_service -> perform_publish`
at block entry. `seq_advance -> fire_bass` adds only bounded integer root arithmetic
at note events, not per sample. Shared root follows the existing sequencer model
(main writes a volatile byte like other control fields; audio reads it). No new
tasks, IRQs, blocking, allocation, file I/O, double or library math in audio.
44.1 kHz stereo and the existing 256-frame render cap / 512-frame I2S half-buffer
deadline (~11.61 ms) are unchanged; additional event cost is unmeasured.

Prepared, NOT RUN: acidgen host cases for determinism, scale membership, strong
beats, combined accent/slide, density-zero silence, lengths and hidden cells;
sequencer cases for all shared roots with differently anchored A/B, unchanged
phrase bytes, MIDI agreement and stop; expanded dense drum seed diversity;
WASM cases for direct entry, root without regeneration, LIKE/RETURN under current
root, A/B selection and generator controls leaving synth settings alone. All
earlier offset/delay cases also remain unrun. After approval run those suites,
old/current settings round-trip (including short revision-0 records), event/MIDI
clipping/held-slide stress, and actual browser/HW audition against AcidBox.
Musical appeal cannot be asserted from source review.

| Compliance category | Status and evidence |
| --- | --- |
| Target / build / ABI | UNVERIFIED — no compile/link; same target/toolchain/SDK, settings byte offset guarded. |
| Audio hot path / numerics | PASS for inspected structural scope — bounded integer note-event offset only; generation stays main; no new audio allocation, I/O, waits, double or libm. Target cost/disassembly UNVERIFIED. |
| Execution ownership / synchronization | PASS for inspected scope — existing single-byte sequencer controls and exclusive staged publication, added read-dependency validation. Device visibility/timing UNVERIFIED. |
| Memory / storage / I/O | PASS for inspected bounded/layout scope — former settings byte reused, existing staging reused, bounded static tables; runtime seq/root/dependency byte and new code need linker/stack totals. Migration/round-trip UNVERIFIED. |
| Dependencies / includes / licenses | PASS for inspected scope — one application-local header, design-source attribution, no copied assets, SDK/dependency changes or platform initialization. |
| Compatibility / package / recovery | UNVERIFIED for revision-8 migration/device recovery. Layout/package/loader source unchanged; pre-root projects start OFF. Pre-revision firmware cannot interpret/reverse the new root/delay semantics; use an earlier project backup when downgrading. |
| Host functional validation | UNVERIFIED — regression cases prepared, none executed; source diff inspection only. |
| Hardware real-time validation | UNVERIFIED — no device flashed, listened to, profiled or soaked. |

## Live13 local build and validation — 2026-11-28

User authorized building and testing. This supersedes the unbuilt/untested status
of the offset, delay-grid and generation/root source passes above. No commit,
push, GitHub Pages deployment or hardware flash performed. Source remains a dirty
checkout based on `54137ff58e4ddc1990ef798ec5ae4b2bd62776c9`.

Final source fingerprint (firmware, browser source/assets, generated headers and
build inputs enumerated in `build/live13-source-manifest.json`):
`9d5a23f90d537d4fdaf7d6f9c03788f70e9d22c7bb38803777f7067a000613f0`.

Final artifacts:

- Firmware `build/x0x-1.2.1-live13.fwsc`: 609682 bytes, FM-1_9010201.
- Firmware SHA-256: `a50479a3527b42aead535caf3451bce21acf9a3be2028c55a371a7ce4e8e14b8`.
- Application 449248 bytes; ordinary RAM 96468/98304 (1836 free).
- Pool 331752/344064 (12312 free), existing 8192-byte reserve retained.
- Matching WASM 548635 bytes, Emscripten 3.1.69, X0X_VERSION=1.2.1-live13.
- WASM SHA-256: `e87996f3292dc2828b6dae22a78ee9a9875c1d192de0d8f6938311efd114dbcc`.
- Retained build checks PASS: 909 call-free RAM-text instructions, no software
  double routines, register accesses confined to HAL, loader/package integrity.

Build: installed JieLi/AC79 kit through `tools/build-fm1-wsl.sh --release
1.2.1-live13`. Tests: `X0X_SKIP_EXTERNAL_REFS=1 X0X_VERSION=1.2.1-live13
tools/test-fm1-wsl.sh`. Emscripten needs the installed WSL Node compatibility
wrapper: final standalone emulator build explicitly used `EM_NODE_JS=.../tools/
wsl-bin/node` (an initial direct invocation failed with Node exec-format error).
Firmware was rebuilt after functional fixes. The full runner eventually returned
exit 0; then `build/verify-live13-final.sh` freshly rebuilt the host after the
MIDI fix, passed the sequencer, all 47 supported application scenarios, all five
WASM suites and final package/install checks. A last root-OFF font-only adjustment
was rebuilt into firmware/WASM, rechecked with performer/root-storage suites,
package/install checks, and visually checked in browser. No functional source
changes followed those checks.

Tests found and corrected:

1. MIDI CC scenario still expected the former delay maximum 12; corrected to 8.
2. Delay ignored exactly 20 BPM and fell back to 120; both BPM acceptance and
   retiming now include 20. All nine divisions pass timing/capacity-fold checks at
   20, 60, 125 and 275 BPM, plus descriptor names/default and bounds.
3. Root-shifted MIDI note 0 could miss its note-off because zero was the empty
   sentinel. Runtime tracking now stores note+1, preserving 0 as empty. A failing
   regression now passes for note-zero legato release, upper clipping, all roots,
   differently anchored A/B, unchanged phrases and MIDI/audio pitch agreement.
4. Browser review found ACCENT clipped and legacy ROOT OFF clipped. ACC is now
   the short label; OFF uses the existing 20 px named-value font (notes remain
   36 px). Fresh framebuffer previews are in docs/img/performer/{phrase,generation}.png.

Passing scope includes acid generation legality/determinism/rhythm weighting,
all phrase lengths/rotations and inverse/capture, drum landmarks/dense-family
diversity, shared-root playback and current/legacy/short settings, delay motion
conversion and no second migration, musical undo/redo/LIKE/RETURN, stereo/DSP
golden renders, reverb/master, backup/storage/installer/loader mocks, synchronized
FX/rolls and full-mix filtering. Host/WASM comparison: 168021 samples, peak 0.261,
maximum difference 3.05e-5 (output rounding). Repeat cycle errors were 1.19e-7 at
1/8, 1/16 and 1/32. This does not establish FM-1 CPU headroom or musical appeal.

Explicit omissions: external schwung-9W9/8W8/303 reference repositories unavailable,
excluded using the runner's explicit flag; optional schwung-tb3po comparison also
unavailable. Eight retired breakbeat scenarios skipped. Optional fm1-reader page
voice absent, existing screen-reader text still works. No physical installation,
recovery, audio listening, timing, stack or soak qualification.

Browser smoke used an isolated localhost origin: boot, discovery, phrase view,
K1 rotation, generation view, root adjustment, playback and screen-reader text.
Actual key presses required sufficient hold duration; short clicks occasionally
miss the emulator input scan, so the smoke used held presses. Final local page
was booted without clearing existing saved music; its legacy project correctly
loaded ROOT OFF. Final typography was checked on that state. Local installer and
emulator copies match the final package and WASM. Their build-info explicitly
marks dirty source and its fingerprint. URLs: http://127.0.0.1:8001/install/ and
http://127.0.0.1:8001/emu/. Public GitHub pages remain Live12.

| Compliance category | Final evidence/status |
| --- | --- |
| Target / build / ABI | PASS for build/link/package scope — matched installed kit, flags and integrity checks retained; artifact sizes/hashes above. |
| Audio hot path / numerics | PASS for inspected source/build scope — generation/rotation in main, bounded integer note-event root/valid MIDI tracking, no new audio allocations/I/O/waits/double; build rejects soft-double routines. Hardware cost UNVERIFIED. |
| Execution ownership / synchronization | PASS for source/host scope — exclusive staging, dependency hash checks, audio-owned publish, existing single-byte root controls; host/WASM regressions pass. Device timing/cache visibility UNVERIFIED. |
| Memory / storage / I/O | PASS for static budgets and host scope — linker totals above, unchanged persistent object size, guarded settings-byte reuse, revision 7/8 migration/round-trip tests pass. Peak hardware stack/contention UNVERIFIED. |
| Dependencies / includes / licenses | PASS for inspected scope — local generator header and documented attribution, no SDK/tasks/assets added. |
| Compatibility / package / recovery | PASS for host migration/package/backup/installer/loader simulation scope. Physical install/recovery UNVERIFIED; downgrade needs an earlier project backup. |
| Host functional validation | PASS for the supported scope above, 47 application scenarios and five WASM suites; external comparisons/retired scenarios explicitly excluded, not counted as passes. |
| Hardware real-time validation | UNVERIFIED — no device flashed, listened to or timed. Validate full-ensemble/FX/MIDI load, stack and underruns, root changes through ties, fast controls, save/reload, and installation/recovery on FM-1 before qualification. |

## User audition feedback — 2026-11-29

User reports unintuitive bassline density and confusing navigation/key mappings.
Drum generation is explicitly frozen pending further user audition, despite the
automated structural checks above; those checks did not establish musical appeal.
No drum rollback was requested and no drum code was changed in response.

Read current live_surface/performer_ui/ui routing and acidgen source. DENS only
changes generator configuration; OCT+ is required. Probability is scaled by beat
weight (and normalized against 70), motifs can copy rests, and B spacing can
remove hits after generation. Consequently 100 does not mean full occupancy.
Each discovery uses a fresh seed, preventing a density-only comparison. User was
asked separately about predictable occupancy and immediate same-motif reshaping;
no generator change made before that behavior is resolved.

Expanded PERFORMER.md with the actual Live13 topology, every surface/group's
K1–K4 mapping, black/white key contexts, modifiers, selection retention, classic
entry/return, generator behavior, macro side effects, FX/automation/section keys,
and save/capture distinctions. Documented existing nonuniform routing rather
than implying the proposed flat mapping is implemented. In particular MIX keys
mute instead of select, repeated ARP requests coordination, temporary FX is not
global, and coordination from a bass focus targets 909 even if Weird/Full knobs
still address a previously focused 808.

Documentation-only follow-up: no firmware build, tests, emulator execution,
DSP/generation change, commit, flash or publication. Live13 artifacts retain the
hashes/qualification limits above. A documentation HTML refresh is not a firmware
or emulator build.

## Agreed integrated density — source follow-up 2026-11-29

User clarified: density 0 means one plain note and no other events; density 100
means maximum note/event activity. Accent and Slide each range from zero events
to all events allowed by that density. Changes remain next-generation settings,
not live reshaping. Drum generation is frozen at its existing Live13 state.

Pre-patch baseline is the tested Live13 source fingerprint `9d5a23f90d537d4fdaf7d6f9c03788f70e9d22c7bb38803777f7067a000613f0`,
on dirty base `54137ff`; artifacts/hashes above remain unchanged. Planned scope:
acidgen.h event selection, its host regression source and user documentation only.
Call path remains main `engine_perform_request(PERFORM_NEW) -> acidgen_generate`
on staging; existing render-owned copy/hash publication is unchanged. Audio
stays 44.1 kHz, 256-frame render cap, 512-frame I2S half-buffer (~11.61 ms).
Use bounded ranking with 128 bytes of main-loop scratch, no new pool/audio state,
heap, I/O, blocking, tasks or renderer work. No build/tests authorized this turn.

Implemented the prepared source contract in acidgen.h. It generates a latent
pitch motif independently of density/articulation. A seeded beat-weighted rank
then selects `1 + round((length-1)*density/100)` note positions; step zero is the
plain root anchor. B's lead-avoidance changes rank instead of deleting selected
hits, so density 100 remains full. Accent capacity is floor(active*density/100);
slide capacity is floor(adjacent-active-pairs*density/100). Each respective knob
fills 0..100% of its capacity with an independent stable rank. Thus 0 density
always produces one unaccented/non-sliding event, and all three controls at 100
produce a fully accented/sliding phrase. Invalid parameter bytes are bounded.

This keeps deliberate discovery as the trigger; changing knobs alone does not
alter the playing phrase. It preserves generator metadata/layout, root handling,
rotation, snapshots, seeds and classical TB-3PO paths. New discovery output is
intentionally different; saved notes are not regenerated during project loading.
No drum code or drum tests changed. Drumgen hash remains
`0197f0cb217ad5b45019fdd122c468f64990e9afcae8bfe68c2e7ed4bb35f5e0`.

Updated but NOT RUN acidgen tests for one plain minimum, full A/B maximum against
a fully occupied lead, monotonic fixed-seed occupancy, articulation independence
and zero/max behavior, no slide into rests, deterministic/legal pitches and all
lengths 1..64. No claimed new PASS: all results above refer to Live13. Existing
local firmware/emulator artifacts remain Live13. Source was inspected and
git diff whitespace checked only.

| Compliance category | Status/evidence for density follow-up |
| --- | --- |
| Target / build / ABI | UNVERIFIED — no new compile/link; existing target/SDK/toolchain flags and stored layouts unchanged. |
| Audio hot path / numerics | PASS for source scope — bounded integer ranking only in main-loop generation, no new sample/event-render math, double, allocation, I/O or waits. Target code cost UNVERIFIED. |
| Execution ownership / synchronization | PASS for source scope — same exclusive main staging and audio-owned copy/publication; no live reshaping or new shared state. |
| Memory / storage / I/O | PASS for inspected bounded/layout scope — 128-byte main-loop score scratch, fixed <=64-step loops, no new persistent/pool state; actual linker/stack totals UNVERIFIED. |
| Dependencies / includes / licenses | PASS — existing local header and attribution retained, no dependencies/assets added. |
| Compatibility / package / recovery | PASS for inspected layout scope — existing saved notes, settings, loader/package untouched; new generation intentionally changes output. New artifacts/device recovery UNVERIFIED. |
| Host functional validation | UNVERIFIED — updated regressions not run, per standing ask-before-build/tests instruction. |
| Hardware real-time validation | UNVERIFIED — no build flashed, auditioned, profiled or soaked. |

## Corrected independent generation controls — 2026-11-29

This clarification supersedes the integrated event budgets above. Density now
controls notes only: `1 + round((length-1)*density/100)`. Accent count is
`floor(present_notes*accent/100)`. Slide count is
`min(floor(present_notes*slide/100), adjacent_active_pairs)`. Both use their
existing independent seeded ranks. Thus one note at Density 0 may be accented;
slides still require an active destination, including the loop boundary.
All controls remain next-generation settings. Drum generation is untouched.

Changed acidgen.h, its unrun regression assertions and PERFORMER.md. Existing
main-loop staging, <=64-step bounds, 128-byte scratch, integer math, publication,
storage and dependency paths remain unchanged. This is an arithmetic correction
of the prepared unbuilt source, against the same dirty 54137ff/Live13 baseline.
The eight-category gate above remains applicable: source review PASS for audio
hot-path isolation/numerics, ownership/synchronization, bounded memory/storage,
dependencies/licenses and layout compatibility; target build/ABI and actual
memory/stack totals, host validation, package/device recovery and hardware
real-time validation remain UNVERIFIED. No build or tests run; existing local
firmware/emulator remain Live13. Before packaging: run acidgen and relevant
performer/root regressions, target build/map checks and browser validation;
hardware qualification still needs actual FM-1 timing, audition and soak.

## Live14 play build — selection and gesture continuity, 2026-12-03

User authorized build and commit to audition the revised workflow. No new test
run requested; host, WASM and interactive browser tests intentionally skipped.
Baseline: dirty 54137ff, previously built Live13 source fingerprint
9d5a23f90d537d4fdaf7d6f9c03788f70e9d22c7bb38803777f7067a000613f0.
Delivery includes accumulated Live13 source and the corrected independent
note-density/articulation contract. Prior results do not validate this build.

Part keys and ALGORITHM always enter native SOUND, including repeated selection
and from MIX/PHRASE/GENERATE. EDIT explicitly switches native/extra. Part selection
never mutes. HOME/REC key modifiers precede view commands; drum-voice operations
use the last focused kit. Held FX overrides white keys in every LIVE view but
does not steal visible knobs. SELECT cycles MIX/FX groups; HOME+SELECT changes
tempo everywhere. ARP only opens Director; white key 10 requests coordination,
using the same kit as its Weird/Full controls.

Held regular FX and rolls survive LIVE view/focus/knob changes; original key-up
releases them, as do transport stop and leaving LIVE. Roll kit remains captured
by the existing audio-owned scheduler; main UI retains a byte for correct target
feedback. No DSP, drumgen or audio-routing changes in this follow-up. Drumgen hash
remains 0197f0cb217ad5b45019fdd122c468f64990e9afcae8bfe68c2e7ed4bb35f5e0.
Regression sources updated but not run. No hardware flashed or qualified.

Changed UI functions remain main-only; commands pass through the existing bounded
queue to audio-owned state. No render work, heap, locks, storage I/O or double
math added. Audio cadence stays 44.1 kHz, <=256-frame render chunks, 512-frame I2S
half-buffer (~11.61 ms). Generator remains <=64-step bounded ranking with 128-byte
main scratch. Persistent migrations are the previously documented Live13 root
and delay revisions; this UI follow-up adds no stored fields or format revisions.
Target build results and all eight compliance categories will be appended after
build. Hardware stack/timing/soak and host validation remain UNVERIFIED.
Public Pages stay Live12; locally package Live14 for audition.

Live14 build results (2026-12-03):

- Firmware command: `wsl.exe -d Ubuntu -u root --exec sh /mnt/c/Users/admin/Documents/ChatGPT/FM1-X0X-mod/tools/build-fm1-wsl.sh --release 1.2.1-live14`.
- Emulator: `wsl.exe -d Ubuntu -u root --exec env EM_NODE_JS=/mnt/c/Users/admin/Documents/ChatGPT/FM1-X0X-mod/tools/wsl-bin/node X0X_VERSION=1.2.1-live14 sh /mnt/c/Users/admin/Documents/ChatGPT/FM1-X0X-mod/tools/build-emu-wsl.sh`.
- Existing pi32v2 compiler, AC79 SDK d179b4484759423312073f5fbb232501aa491047,
  existing release flags, SDK/loader contracts retained. Emscripten 3.1.69.
- App 449632 B; ordinary RAM 96468/98304 (1836 free); pool 331752/344064
  (12312 free, reserve 8192 retained). Loader image 7764 B; ota.bin 6526 B.
- `.ram_text` 909 instructions, call-free; no soft-double helpers;
  register-access audit remains HAL-only. All built-in image/size checks passed.
- Package `build/x0x-1.2.1-live14.fwsc`, 609682 B, FM-1_9010201.
  SHA256 `0586299873d4bd023ac8f1847377e2b580dafffdbddbb6c5c4d6529494d3b6c0`.
- WASM 548851 B. SHA256
  `39c7b4b22048b50f977a9836f7c69ef5feffa895aaa8650c0ff72f75c54bbcf6`.
- Optional fm1-reader page voice absent; built-in screen-reader text remains.
  Firmware, host/WASM regression and browser interactive tests were NOT run.
  Only builds, source/diff review and artifact delivery checks were performed.

| Compliance category | Live14 evidence/status |
| --- | --- |
| Target / build / ABI | PASS for build scope — FM-1 target and matching WASM compile/package completed with retained manifest, loader, ABI/size gates; no platform/clock/bootloader changes. |
| Audio hot path / numerics | PASS for inspected/build scope — UI remains main-only, generator bounded outside render; call-free RAM closure and no soft-double gate pass. New hardware timing remains UNVERIFIED. |
| Execution ownership / synchronization | PASS for source scope — existing fixed staging, queue and audio-owned effect/roll target retained; no new renderer sharing or blocking. Queue-pressure behavior not newly tested. |
| Memory / storage / I/O | PASS for static bounds and linker totals above; <=64-step generator scratch 128 B, no new pool allocation or I/O. Hardware peak stack and contention UNVERIFIED. |
| Dependencies / includes / licenses | PASS — no new dependencies/assets in UI correction; independent generator retains source-reference attribution and existing license notices. |
| Compatibility / package / recovery | PASS for inspected layout/package-build scope — root/delay migrations documented above, no additional UI persistence changes; package/loader checks retained. Round trips and device recovery on this build UNVERIFIED. Back up before switching; older firmware does not reverse new root/delay IDs. |
| Host functional validation | UNVERIFIED — no new test run authorized. Updated regression sources are unrun; old Live13 results apply only to that prior source. |
| Hardware real-time validation | UNVERIFIED — no flash, physical control trial, audio audition, MIDI/I/O stress, stack measurement, timing or soak. |

Before hardware qualification, run focused acidgen/performer/root-storage checks,
then FM-1 gesture/release and modifier trials under maximum voice/FX load; measure
render service time, underruns, stack/headroom and extended soak. This artifact
is a local play build, not a hardware-qualified release.
