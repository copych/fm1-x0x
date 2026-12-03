# Live14 local play build

Live14 includes shared-root generation, phrase offset, the nine-choice delay
grid and the revised LIVE selection workflow. This is a local play build;
GitHub Pages still serves Live12 until a separate publication. Functional tests
have not been run on Live14; earlier Live13 results do not validate this build.

Live14 starts on LIVE: one performance surface with latched sections. Select a
section, release its button, then use the knobs and musical keys. No pagination.
All LIVE display text is at least 20 px: labels/status 20, heading 24, values 36.
The detailed legacy editor keeps its original layout and fonts.

![LIVE sound controls](img/performer/live.png)

## Start playing

1. On 303 A, press OCT+ for a phrase, then PLAY.
2. Tap ARP to select Director. Press white key 10 to coordinate B and the last focused drum kit.
3. First four black keys select 909, 808, 303 A and 303 B. Hold SEL to link parts.
4. Tap EDIT for the selected instrument, LFO for Mixer, FX for momentary effects,
   ENV for Automation, or ARP for Director. These selections latch.

Key numbers below count white or black keys separately, from the left.

## Current navigation and key map

This section describes **the implemented Live14 mapping**. Selecting a part
always opens its native sound controls. The autonomous performing Director
remains future work. Read black and white key numbers separately, starting at the left.

### Screen topology

There are seven LIVE surfaces. HOME goes directly to native SOUND from any
of them, including classic editing or settings.

| Destination | Direct entry | Repeating that entry |
| --- | --- | --- |
| SOUND / EXTRA | EDIT | Toggles SOUND ↔ EXTRA while already on the instrument surface |
| MIX | LFO | Cycles LEVEL → PAN → REVERB → DELAY → LEVEL |
| FX | FX | Cycles MOMENT FX → DELAY → REVERB → COMPRESSOR → COMP DETAIL → MOMENT FX |
| AUTO | ENV | Stays on AUTO; does not start automation |
| DIRECTOR | ARP | Stays on DIRECTOR; no composition command |
| PHRASE | Black 5, with a 303 focused | Stays on PHRASE; does not rotate |
| GENERATE | Black 6, with a 303 focused | Stays on GENERATE; does not generate |

First entry into MIX or FX from another surface opens LEVEL or MOMENT FX,
respectively. SELECT cycles groups on MIX and FX; elsewhere it is idle.
HOME + SELECT changes tempo everywhere in LIVE.

Classic editing is a separate branch: hold SEL and tap SEQ for the step editor,
GLO for settings, or HOME for classic patterns. In classic editing, SEL + HOME
switches patterns/song. Plain HOME comes back to LIVE. HOME + EDIT is another
return-to-LIVE shortcut. SAVE's confirmation/storage screens are separate from
the performance surfaces; HOME returns from them.

### Black keys: focus, linking and mutes

| Black key | Part / direct view |
| --- | --- |
| 1 | 909 |
| 2 | 808 |
| 3 | 303 A |
| 4 | 303 B |
| 5 | PHRASE, only when A/B is focused |
| 6 | GENERATE, only when A/B is focused |
| 7–11 | No unmodified LIVE action |

Black 1–4 always select the part and open native SOUND, including from MIX,
PHRASE and GENERATE. Repeating selection keeps native SOUND: it never toggles
EXTRA or mutes a part. EDIT is the explicit native/extra switch. Held effects
and rolls continue until their initiating key is released. Selecting a kit
updates the target for future drum gestures; an existing roll keeps its kit.

Hold SEL + black 1–4 to add/remove parts from the linked selection. The selection
cannot become empty. Linking opens native SOUND under the same rules as part selection. A plain SEL tap collapses the linked set to the focused part.

| Modifier + black 1–4 | Action on any LIVE surface |
| --- | --- |
| HOME + key | Toggle that track's mute |
| REC + key | Solo that track; repeat the same combination to clear solo |
| SEL + key | Change the linked selection |

Black 5/6 view shortcuts do not activate with HOME, REC or SEL held. Kit focus
also determines which drum kit's snare is used by rolls; it remains the last
selected drum kit when focusing a 303.

### Knobs, in physical K1 → K4 order

| Surface / group | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| 303 SOUND | Cutoff | Resonance | Env mod | Decay |
| 303 EXTRA | Accent level | Waveform | Drive | Transpose ±24 |
| Drum SOUND | Tune | Character | Decay | Drive |
| Drum EXTRA | Instrument level | Pan | Reverb send | Delay send |
| MIX, any group | 909 | 808 | 303 A | 303 B |
| MOMENT FX | Master DJ filter | Pump | Delay feedback | Reverb return |
| DELAY | Division | Feedback | Tone | Return |
| REVERB | Decay | Tone | Low cut | Return |
| COMPRESSOR | Amount | Attack | Release | Dry/wet |
| COMP DETAIL | Threshold | Ratio | Makeup | Pump |
| AUTO | Destination | Depth | Bars | Shape |
| DIRECTOR | Drum Weird | Drum Full | Segment bars | Queued section |
| PHRASE | Rotate by sixteenths | Unassigned | Unassigned | Unassigned |
| GENERATE | Shared root | Density | Accent amount | Slide amount |

MIX's current group chooses what its four instrument knobs adjust: level, pan,
reverb send or delay send. Drum CHARACTER resolves to the voice's available
snappy/attack/tone parameter (or decay if none exists); it is not the same DSP
parameter for every voice. Unsupported controls show `--`.

ROOT is global to both sequenced 303s. GENERATE's other controls affect selected
303 configurations; currently they need OCT+ for a new phrase. AUTO targets the
focused instrument's native control, not the entire linked set. MIX always maps
all four tracks, regardless of selection. FX is global.

### White keys: current meaning depends on the surface

| Surface | White-key action |
| --- | --- |
| 303 SOUND / EXTRA | 1–6 apply Dry, Squelch, Bite, Dub, Thin, Wide sound macros; 7–16 unassigned |
| Drum SOUND / EXTRA | 1–11 select a drum voice; while stopped, selection also auditions it |
| MIX | 1–11 toggle drum-voice mutes in the focused kit |
| Any FX group | Hold 1–12 for the momentary gestures below |
| AUTO | 1–9 start presets; 11 starts the configured automation; 10 and 12–16 stop all preset automation |
| DIRECTOR | 1–7 queue sections; 8/9 shrink/extend by one bar; 10 requests ensemble coordination |
| PHRASE / GENERATE | No unmodified white-key action |

The 303 SOUND macros actually change sound/send settings; they do not play
keyboard notes. LIKE does not capture those sound changes. Manual note playing
is in the classic editor, outside this LIVE mapping.

Drum voice order differs between kits:

| White key | 909 | 808 |
| --- | --- | --- |
| 1 | Kick (BD) | Kick (BD) |
| 2 | Snare (SD) | Snare (SD) |
| 3 | Low tom | Low tom/conga |
| 4 | Mid tom | Mid tom/conga |
| 5 | High tom | High tom/conga |
| 6 | Rimshot | Rimshot/claves |
| 7 | Clap | Clap/maracas |
| 8 | Closed hat | Cowbell |
| 9 | Open hat | Cymbal |
| 10 | Crash | Open hat |
| 11 | Ride | Closed hat |

In drum SOUND/EXTRA, HOME + white 1–11 toggles a voice mute; REC + white solos
that voice (repeat to clear). In MIX, white keys already mute voices. On every LIVE surface, including with
a 303 focused, HOME + white toggles a voice mute and REC + white solos a voice
in the last focused kit. These modifiers take precedence over local actions
and FX; they do not start ramps or queue sections.

### FX, AUTO and DIRECTOR key details

| FX white key, held | Gesture |
| --- | --- |
| 1 / 2 | Low-pass / high-pass |
| 3 / 4 | Pump / drive |
| 5 / 6 | Tape stop / chopper |
| 7 / 8 / 9 | Audio repeat 1/8 / 1/16 / 1/32 |
| 10 / 11 / 12 | Focused kit's snare roll 1/8 / 1/16 / 1/32 |

These keys work on every FX group, not just MOMENT FX. One regular effect and one
roll may coexist. Knob turns, LIVE view changes and part selection preserve held effects/rolls.
Key release or transport stop releases them. Leaving LIVE for classic editing
also releases them. FX requires playback and the normal 909 clock reference;
rolls additionally require internal clock. Holding FX temporarily routes white keys to gestures from any LIVE surface,
including MIX/AUTO/DIRECTOR. The four knobs still follow the visible view.
HOME/REC + white keys take their drum mute/solo meaning
before FX gestures; use unmodified white keys for effects and rolls.

| AUTO white keys | Action |
| --- | --- |
| 1 / 2 / 3 | Modulate at depth 16 / 32 / 48 |
| 4 / 5 / 6 | Repeating grow at depth 16 / 32 / 48 |
| 7 / 8 / 9 | Repeating fall at depth 16 / 32 / 48 |
| 11 | Start current destination/depth/bars/shape |
| 10, 12–16 | Stop all preset automation and restore manual values |

AUTO runs only after a key action. It follows the current section phase; changing
views does not stop it. A manual sound-knob move takes over that parameter.

| DIRECTOR white key | Action |
| --- | --- |
| 1–7 | INTRO, GROOVE, BUILD, BREAK, BRIDGE, DROP, OUTRO |
| 8 / 9 | Shorten / extend current segment by one bar |
| 10 | Coordinate B and the last focused drum kit around A |

Sections are queued for a segment boundary; they do not switch immediately.
Choosing the pending section again cancels it. The currently implemented
Director does not yet run continuous automatic ramps, breaks or evolving rolls.
Coordination and Weird/Full use the same last focused kit. ARP only opens
Director; white key 10 requests coordination.

### Musical actions and remaining controls

| Control | Current LIVE action |
| --- | --- |
| PLAY | Start/stop |
| OCT+ | Discover new material for selected parts |
| OCT− | Develop selected basslines / vary selected drums |
| SEQ | LIKE selected musical phrases/configurations |
| GLO | RETURN selected captures |
| REC tap | Cancel queued coordination; otherwise clear solo; otherwise musical undo |
| REC + OCT+ | Musical redo |
| HOME + PLAY | Musical redo |
| ENV + OCT+ | Alternative LIKE |
| LFO + OCT− | Alternative RETURN |
| HOME + SEL | Restore the mix captured before the first manual mute, or clear mutes if no capture |
| SAVE | Save project; saving during playback waits for stop |
| ALGORITHM dial | Select a part and open native SOUND |
| PRESETS dial | Select drum voice, or 303 waveform; on MIX, switch focused drum kit |
| EDIT + PRESETS | Drum distortion type |
| PRESETS on PHRASE/GENERATE | No action |
| MASTER | Output level |

Musical undo and LIKE do not restore synth sound/mix changes. Captures, undo,
manual mutes and preset automation are session state; SAVE is persistent project
storage. No controls in this document imply that the proposed flat remapping or
automatic takeover/hand-back workflow has already been implemented.

## Instrument

The four 303 knobs control cutoff, resonance, envelope modulation and decay.
Continuous instrument controls use sliders in K1–K4 order; numbers are
right-aligned. Named choices such as waveform remain text.
Tap EDIT again for accent, waveform, combined drive and transpose; again returns to the
native controls. Independent patches and levels remain independent.
A part's black key always opens native controls, including on repeated presses
and from Mixer. Hold HOME with that key to mute the part. Transpose is −24..+24 semitones on the current
303 pattern; linked selection adjusts both, without rewriting notes.

DRIVE 0 is off, 1–63 spans SOFT 1–127, and 64–127 spans RAT 1–127.
Only RAT has a soft toe: positions 64–68 give RAT amounts 1–5; position 69
gives 6, then the range scales up to RAT 127 at position 127.

The first six white keys on a 303 apply small relative sound macros: Dry,
Squelch, Bite, Dub, Thin and Wide. Changes are bounded by each control's range.
They can operate on both selected 303s. Manual note playing remains in SEQ.

On drums, white keys select instruments; knobs control tuning, character,
decay and drive where supported. EDIT selects instrument level/pan/reverb/delay.
EDIT + PRESETS changes drum distortion type. PRESETS normally selects a drum
instrument or the focused 303 waveform.

## Mixer

Tap LFO for Mixer Level. Further LFO taps cycle Level, Pan, Reverb and Delay,
then wrap to Level. SELECT cycles these views in either direction. HOME + SELECT
changes tempo in every LIVE view; SELECT is idle outside Mixer/FX.

Each view contains four sliders, left-to-right: K1=909, K2=808,
K3=303 A, K4=303 B. Pan sliders are horizontal with a center mark; other mixer
sliders are vertical. M indicates a muted part.
HOME + black keys 1–4 toggle parts; white keys 1–11 toggle instruments in the
focused kit. Unmodified black keys open the corresponding native SOUND view. PRESETS switches that kit between 909 and 808.

Hold REC and press a black or white key for solo. Repeat to clear; REC tap while
soloing restores the prior mix. HOME + SEL restores the mix captured before the
first manual mute. Manual mutes have priority over Director decisions.

Per-drum instrument pan/sends are available on its EDIT extra controls; select
that drum with a white key first. Part pan/sends are the Mixer cycles above.

## Phrase offset

Select 303 A or B, then press the **fifth black key** to open PHRASE directly.
Turn **K1** to move the entire bassline against the fixed beat grid: clockwise
moves it later, counterclockwise earlier, one sixteenth per encoder step.
Notes, rests, ties, accents and slides move together and wrap around the active
phrase length. K2–K4 and the white keys do not edit anything in this view.

The display shows pitch height, rests as gaps, bright accents, slide connections,
beat divisions and the running playhead. It shows the whole active phrase without
pages. The step positions themselves are changed; there is no separate offset
value to reset when loading a project.

The first implementation requires forward playback at sixteenth-note rate, with
automatic pattern mutation off. Select A/B (or link them with SEL + part keys),
then press black 5 to enter PHRASE. Part selection always returns to native SOUND.
Only selected 303s rotate.
HOME or EDIT returns to sound. LIKE captures the placed riff; RETURN and musical
undo/redo use the same existing musical-memory system. SAVE keeps the resulting
step positions in the project. Reversing the rotation restores the original order.

Opening this screen does not generate or alter any material. The autonomous
Director redesign remains subsequent work.

![Phrase offset](img/performer/phrase.png)

## Live generation and shared root

On either 303, the **sixth black key** opens GENERATE directly:

| K1 | K2 | K3 | K4 |
| --- | --- | --- | --- |
| Shared ROOT | Density | Accent amount | Slide amount |

ROOT affects both sequenced 303s at their next note events, without regenerating
or rewriting their phrases. Each phrase's generator root anchors its stored
pitches; octave/register and per-pattern transpose remain independent. Existing
held/tied notes finish under the normal gate rules; root changes do not force a
retrigger. Incoming live MIDI notes keep their incoming pitches. New projects
start in A; older projects load with ROOT OFF to preserve their original absolute
pitches until a root is explicitly selected. SAVE retains the shared root.
LIKE/RETURN and musical undo retain phrases while the current root stays in use.

The other three controls configure the next discovery; turning them alone does
not replace the playing phrase. OCT+ explicitly generates new material and OCT−
develops the existing phrase. The live generator uses beat-weighted rhythm,
root/fifth-heavy pitches, short motif recurrence and independent accent/slide
decisions, inspired by AcidBox. B uses A's root/scale vocabulary and leaves space
around A's off-beat attacks. With only B selected, A stays intact; automatic
mutation on that lead must be off. The classic TB-3PO generator remains available
in classic editing. This is an adaptation, not an identical AcidBox port.

### Note density and articulation

Density controls only the number of notes, independently of Accent and Slide:

| Setting | Meaning |
| --- | --- |
| Density 0 | One root note; Accent and Slide retain their independent meanings |
| Increasing Density | More note positions, from one note to the full phrase |
| Density 100 | All active phrase positions available; B's spacing preference cannot remove them |
| Accent 0 / 100 | No accents / every present note accented |
| Slide 0 / 100 | No slides / slide every present note that has an active following note |

Accent and Slide specify percentages of present notes, rounded down to whole
events. Slide count is capped by opportunities with an active following note;
it never creates notes or slides into rests. Accent and Slide can coexist.
Turning either does not change the
generated pitches or note positions. With a fixed seed, increasing Density adds
positions rather than replacing the motif; the explicit OCT+ discovery action
still chooses a new seed, as before.

All three settings apply **only on the next generation**. They do not reshape
the currently playing phrase. No drum generation changes accompany this update.

Dense drum generation now offers seeded electro pickups, ending fills and
call/response percussion. Straight/fullness landmarks through 75 stay unchanged,
including four-on-the-floor with sixteenth hats. These are generated patterns;
automatic changing sections, evolving rolls and continuous Director ramps are
the next stage, not active features of this source pass.

![Generation and shared root](img/performer/generation.png)

## Automation


Tap ENV once. Knobs select target control, depth, cycle length and shape.
All four controls run left to right in K1–K4 order. Depth has a vertical slider;
the shape control shows its contour. Director uses the same four-column layout.
Cycle lengths: 1, 2, 4 or 8 bars. The target is one of the selected instrument's
four native sound controls. Drum parameters without a numeric control are ignored.

| White keys | Presets |
| --- | --- |
| 1–3 | Modulate: shallow / medium / deep |
| 4–6 | Growing saw: shallow / medium / deep |
| 7–9 | Falling saw: shallow / medium / deep |
| 10 / 12–16 | Stop all preset automation and return to manual values |
| 11 | Run the current custom shape/depth/length |

Presets capture the control's current value. K2 selects depth 0–127 and updates
an active gesture without shifting its center or phase. The three key shortcuts
choose 16, 32 and 48. Depth scales proportionally to the target range, then clips
at its limits: center 5, depth 10 on a 0–127 target produces 0–15. Depth 0 holds
the center. White key 11 runs any custom depth.
The modulation triangle moves around the captured value; growing/falling saws
move above/below it and repeat. The manual project setting is retained.

Automation joins the current musical phase: engage a four-bar grow in bar 3,
and it joins midway through that cycle, resetting at the end of bar 4. It does
not begin a new four-bar countdown. A new section establishes a new origin.
Extending a section preserves its current position and postpones the next one.

Up to eight parameter gestures can run at once. Turning an automated sound knob
takes over from its current audible value and cancels that gesture. Stopping
transport returns gestures to manual settings. Preset automation is session-only.
The shared bar reference is the 909's normal 16-step, sixteenth-note pattern;
keep that reference and legacy song/chaining off for this performance workflow.



## Director and section length

Tap ARP for Director. Knobs 1/2 are drum Weird/Full; knob 3 changes the current
segment length; knob 4 queues the next section. Musical keys provide direct access:

| White key | Action |
| --- | --- |
| 1–7 | Queue INTRO, GROOVE, BUILD, BREAK, BRIDGE, DROP, OUTRO |
| 8 / 9 | Shrink / extend the current segment by one bar |
| 10 | Coordinate B and drums around the established A phrase |

Repeated ARP only keeps Director open. White key 10 requests coordination;
REC cancels a pending coordination plan. Choosing an already pending section
cancels that section choice; another choice replaces it.

Segments start at four bars and can be adjusted from the current bar through
32 bars. They keep looping until a section is queued. An extra break bar moves
the drop's downbeat later; shrinking moves it earlier without cutting the
current bar. The new section starts at bar 1 with a fresh automation origin.

Initial arrangement behaviors preserve the actual phrases and sound settings:
INTRO/OUTRO favor A, kick and hats; BREAK removes kicks and A; BRIDGE leaves
space for B; GROOVE permits the ensemble; BUILD raises drum intensity and adds
303 accents in its final bar; DROP accents the first bar's kicks. OUTRO reduces
drum intensity. Explicit performer mutes still win. These are initial section
policies, not a complete autonomous composition system.

The phrase coordinator keeps A and prepares a related B response and groove.
It needs nonempty A, forward 16-step 303s at sixteenth-note rate, automatic
mutation off, a normal 909 clock pattern, and no legacy song/chaining.

![Director](img/performer/director.png)

## Momentary FX

Tap FX for Momentary. Further FX taps cycle Delay, Reverb, Compressor,
Comp Detail and Momentary.
SELECT also cycles these views; HOME + SELECT changes tempo here.
Hold a white key in any FX view; release it to return to the live signal.

| FX view | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| Momentary | DJ filter | Pump | Delay feedback | Reverb return |
| Delay | Time division | Feedback | Tone | Return level |
| Reverb | Decay | Tone | Low cut | Return level |
| Compressor | Amount | Attack | Release | Dry/wet mix |
| Comp Detail | Threshold | Ratio | Makeup | Kick pump |

TIME selects **1/32, 1/16, 1/4,
3/8, 1/2, 5/8, 6/8, 7/8, 1/1**, in that order. Fractions refer to a whole note.
Existing saved divisions are mapped to the nearest new choice when loaded.
The existing memory limit still applies: a requested delay longer than the
buffer is halved repeatedly until it fits, preserving a tempo-related interval.

Compressor Amount is a macro that changes threshold, ratio and makeup together;
use Comp Detail for individual adjustments afterward.

![Delay controls](img/performer/delay.png)

![Reverb controls](img/performer/reverb.png)

| White key | Gesture |
| --- | --- |
| 1 / 2 | Low-pass / high-pass DJ filter |
| 3 / 4 | Kick pump / drive |
| 5 / 6 | Tape stop / chopper |
| 7 / 8 / 9 | Captured audio repeat at 1/8 / 1/16 / 1/32 |
| 10 / 11 / 12 | Snare roll at 1/8 / 1/16 / 1/32 |

Effect presses wait for the next 909 sixteenth-note event. WAIT indicates a
pending effect; releasing before it starts cancels it. Chopper passes attacks
and silences tails, relocking its open edge to each sixteenth. Release remains
immediate with the existing short wet fade, rather than waiting for a grid line.
Keep the normal 909 16-step/sixteenth clock running for these gestures.

The DJ filter affects the full mix: both drum kits, both 303s and the
delay/reverb returns. Compression, pump, drive, tape stop, chopper and repeats
also remain on the full mix.

One regular momentary effect and one snare roll can run together. Hold a roll
key while turning K1 filter, or hold a low/high-pass key as well. Releasing one
does not stop the other. Knob turns and part selection preserve held effects
and rolls. K1 takes over the audible filter position while the roll continues.

Rolls use the last focused 909/808 kit's current snare sound. The heading names
the kit while rolling. They temporarily audition the snare even if its pattern
voice is muted, but a whole-kit mute silences them. Pattern notes and mute states
are not changed. Normal sequenced snare hits are suppressed during the roll to
avoid doubled hits. Release stops retriggering and lets the last snare decay.
Roll fronts follow the grid (eighth rolls start on alternate sixteenths); 1/32
adds a hit midway through each actual step interval, including swing.
Rolls require internal clock; key release, transport stop or leaving LIVE cancels
them. Changing LIVE views does not cancel them or retarget an existing roll.

Repeats capture the real stereo sound after the master processing. Audio capture
holds 16384 frames (about 371 ms at 44.1 kHz); very slow repeat lengths are capped
to this available history. Capture preserves approximately +/-2 signal units;
master output limiting still applies. Entry/release and loop seams are smoothed.
Tape stop slows to zero over 400 ms, with a fade over its final 80 ms. Chopper
repeats a complete open/closed cycle every sixteenth note while held.

To fit the capture ring without consuming the reserve, 32768 samples were
reassigned from delay memory. The delay buffer is now 55432 samples (about
1.26 seconds instead of 2 seconds); longer requested durations are halved
repeatedly until they fit. Shared
delay/reverb and their natural tails remain independent of the
short performance capture. Breakbeat playback remains disabled.

## Musical memory and saving

OCT+ makes new material; OCT- develops 303s or varies drums. SEQ captures LIKE;
GLO restores selected captures (RETURN). ENV + OCT+ and LFO + OCT- remain
alternative LIKE/RETURN gestures. REC tap is one-level musical
undo; REC + OCT+ redo. Undo preserves your later sound/mix changes. New musical
actions replace the previous history entry.

SAVE saves the project. LIKE captures, musical undo, mutes, section position and
preset automation are session-only. Hold SEL and tap SEQ for classic editing,
GLO for settings, or HOME for classic patterns. Plain HOME returns to LIVE;
in LIVE it selects native instrument controls. HOME + EDIT is an alternative
return gesture.

## Validation and limits

See [build and validation notes](PERFORMANCE-UX-NEXT.md) for the exact checks.
Hardware timing, stack use, physical controls and device installation/recovery
remain unverified. A browser emulator does not qualify the hardware build.
