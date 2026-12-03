# Performance workflow review — 2026-12-03

**Superseded in part by the user's follow-up:** part selection must immediately
open native SOUND, including from MIX/FX/PHRASE/GENERATE. Keeping the current
activity was rejected. Live14 implements that revised rule, idempotent repeated
selection, non-audible ARP entry, global mute/solo and held-FX key precedence,
held gesture continuity, and SELECT/tempo consistency. The recovery chord
proposal below remains unimplemented; REC retains its documented priority.
The body below preserves the original review and its rejected tradeoff for context.

Design proposal, not implemented behavior. No firmware, emulator, build or tests
changed by this review. Basis: dirty source on 54137ff, especially
`firmware/src/app/performer_ui.h` and `ui.c`; local artifact manifest identifies
Live13, fingerprint 9d5a23f90d537d4fdaf7d6f9c03788f70e9d22c7bb38803777f7067a000613f0.
The newer density source is not in that artifact. This is source inspection and
desk rehearsal; no browser interaction or physical ergonomics trial was run.

## The main finding

The interface combines navigation, target selection and musical commands in
ways the player cannot predict from the panel. Improving individual screens
cannot resolve those conflicts. Establish stable rules before adding mappings.

| Source behavior | Consequence during performance |
| --- | --- |
| Black 1–4 focus parts, but mute them in MIX | The same selection gesture can silence the music |
| `live_select` generally forces SOUND and releases gestures | Choosing the target also discards the task and interrupts held FX/rolls |
| Already focused black key invokes EDIT, with exceptions | A repeated selection can change knob meanings or leave another view |
| ARP first opens Director, then requests/cancels coordination | Reopening a screen can unexpectedly request different musical material |
| AUTO/DIRECTOR/MIX consume white keys before the held-FX shortcut | The advertised temporary FX layer does not work everywhere |
| `live_knob` calls `live_fx_release` | Turning filter while holding another effect cancels that effect; rolls happen to survive |
| SELECT means tempo in some views and group selection in others | A habitual turn can change timing instead of navigating |
| REC chooses cancel, clear solo or undo according to hidden state | The player cannot reliably request one recovery operation |
| Director knobs use last kit, coordination from a 303 uses kit 0 | Visible drum controls and coordinated drums can refer to different kits |

These are interaction problems, not evidence that the generator or DSP is wrong.

## Physical inventory and evidence limits

The emulator panel and input API expose K1–K4 in a horizontal row above the
upper-right button block; MASTER, SELECT, PRESETS and ALGORITHM to the left;
OCT−/OCT+ below those; a 240×240 screen; sixteen white and eleven black keys.
Button rows are FX / SEL / ENV / LFO / EDIT / GLO and
HOME / SAVE / ARP / SEQ / PLAY / REC. Input reads key/button bitmasks, including
simultaneous states, and relative encoder deltas. Navigation button taps generally
dispatch on release; PLAY acts on press. The emulator identifies its non-master
rotaries as endless controls. Do not invent encoder push actions.

Physical reach, reliable rollover for every proposed chord, actual key lighting
and exact display dimensions in millimetres are not established by this review.
Panel coordinates are emulator evidence, not a physical measurement. Rotary
feel, simultaneous gestures and stage readability need a real FM-1 trial.

## Recommended interaction model

**Choose a target. Choose an activity. Turn the four controls.** Keep those
choices independent. Mutes and ownership are separate states, not side effects
of selecting a part or looking at a screen.

| Control family | Proposed stable responsibility |
| --- | --- |
| Black 1–4 | Focus 909, 808, A, B; preserve the current activity |
| SEL + black 1–4 | Add/remove linked targets; preserve the activity |
| EDIT | Enter SOUND; repeated EDIT cycles its native/extra group |
| LFO | Enter MIX; repeated LFO cycles Level/Pan/Reverb/Delay, with the current group named |
| FX | Enter FX; repeated FX cycles its existing groups, with the current group named |
| ENV | Enter AUTO setup; entry alone never starts a ramp |
| ARP | Enter DIRECTOR; repeated entry has no audible or generation action |
| Black 5/6 | Retain direct PHRASE/GENERATE entry for a 303; show unavailable feedback for drum focus |
| HOME | Return directly to SOUND from performance or classic editing |
| SELECT | Select the current activity's group where groups exist; inert where none exist |
| HOME + SELECT | Tempo everywhere in performance |
| PRESETS | Select drum voice when relevant; other current uses need a separate decision |
| ALGORITHM | Same focus change as black 1–4, preserving activity |

Changing drum focus on PHRASE/GENERATE should keep the activity and show a clear
unavailable state rather than silently redirect to SOUND. MIX always shows all
four track controls; focusing a kit changes the named kit used for white-key
voice operations, not the four track assignments. Focus changes to A/B retain
the last kit, displayed whenever a kit-specific action remains available.

This revises the earlier preference for repeated part selection to act as EDIT:
part keys become idempotent, and EDIT becomes the sole sound-bank switch. The
tradeoff is explicit: from MIX, selecting A and shaping cutoff takes black 3,
then EDIT. In SOUND, selecting B and turning cutoff still takes black 4 and K1.
One extra deliberate view press prevents unexpected mutes and disappearing views.

Focus changes alone do not link parts. A normal selection collapses the linked
set; SEL+selection changes membership. Show focus separately from the linked
mask. FX stays master-targeted; selection must not imply per-part FX routing.

### Four controls per activity

Retain existing parameter banks initially; do not make a larger parameter system
while fixing navigation. SOUND/native is Cutoff/Resonance/Env/Decay for a 303 and
Tune/Character/Decay/Drive for a named drum voice. EXTRA preserves existing drive,
waveform, transpose or voice mix controls. MIX has one four-track bank at a time.
FX keeps its existing tuning banks. AUTO remains Destination/Depth/Bars/Shape;
DIRECTOR remains Weird/Full/Segment bars/Queued section. PHRASE/GENERATE retain
their existing source assignments. Unsupported parameters are explicit.

This fixes consistency but does not yet solve the cost of cycling FX's five
groups. Direct group access deserves a later comparison against panel space and
key reach; do not consume every unused key to make the first patch look complete.

### White keys and modifiers

Unmodified white keys keep a local, visible role: drum voice selection in SOUND,
voice mutes in MIX, held gestures in FX, automation commands in AUTO, section
requests in DIRECTOR. Existing 303 sound macros remain a separately labelled
local role, not musical note entry. Do not start a redesign by changing their sound.

Proposed key-down precedence: HOME/REC mute-solo modifiers, then held FX override,
then the activity's local white-key action. Mark a modifier as used so its release
does not also navigate or undo. HOME+black always mutes a track; REC+black always
solos it. HOME/REC+white acts on a named drum kit voice when a kit target is
available; it must never fall through into a section request or ramp start.

The held-FX shortcut should override AUTO/MIX/DIRECTOR consistently. It occupies
a hand, so dedicated FX remains the preferred sustained gesture workspace.
Multiple simultaneous modifiers must not combine actions: apply the documented
priority and display the chosen role. Two-modifier reach is not a primary workflow.

### Held gestures and recovery

Capture gesture identity and kit at key-down. Key-up releases that captured action,
even if focus, bank or view changed. A key held while entering a new view does
not become a new action without a fresh press. Navigation and unrelated knob
turns do not cancel the gesture. STOP releases gestures. Onset remains at the
next sixteenth; releasing before onset cancels it. Release uses the effect's
existing safe return envelope; exact envelope timing must be checked before code
changes, not replaced by a blanket quantized-release rule.

One normal momentary FX and one roll remain the supported combination; no promise
of arbitrary stacked effects. Roll + DJ filter is explicitly supported. For a
held filter preset plus filter knob, the knob takes over that parameter and key
release ends the gesture with the existing smooth return. Unrelated knob movement
does not act as an implicit release.

Recovery must become explicit. Candidate mapping for review: REC alone = musical
undo; REC+OCT+ = redo; HOME+REC = clear solo only; ARP+REC = cancel pending Director
requests only. HOME+SEL remains restore mix. This is a proposal, not a claim that
the current undo implementation covers all sound/mix edits. Handler dispatch,
release suppression and the recovery shortcut used from classic mode must be
reviewed together before implementing these chords.

## Director and player ownership

Opening DIRECTOR must not regenerate. Keep coordination as its explicitly labelled
white-key command for now, targeting the displayed kit consistently. Opening AUTO
must not start or stop automation. This makes the current embryo understandable
without implying the planned autonomous Director already exists.

Future ownership contract: turning a parameter takes over only that parameter,
starting from its audible automated value. Other lanes continue. The UI shows
manual ownership; handback must be explicit and blend to the Director's current
trajectory. No handback control is assigned in this first increment: it needs
the continuous Director model and a real four-control preview. Manual mute/solo
overrides remain protected. Section phase, late ramp entry and extend/shrink
semantics from the project brief still apply.

## Desk rehearsals: current versus proposed

| Musical task | Current source | Proposed rules |
| --- | --- | --- |
| Change active drum kit while mixing | Black key mutes; PRESETS toggles kit | Black kit key focuses the named kit; remains MIX |
| Shape A, then B | Focus and repeated-selection behavior can toggle banks | In SOUND/native, black 3/K1 then black 4/K1; same bank |
| Open Director twice to inspect state | Second ARP requests/cancels coordination | Both entries only show Director |
| Hold roll, move DJ filter | Works with a latched FX view; changing view/focus cancels roll | Latched FX: hold roll with one hand, move K1 with the other; key-up releases original kit roll |
| Hold beat repeat and adjust a send/FX value | Knob movement releases regular FX | Held repeat continues; parameter turns remain independent |
| Reach a temporary roll from AUTO | AUTO consumes the white key first | Held FX override takes precedence; releasing FX causes no extra navigation |
| Undo while a transition is pending or solo is active | REC cancels/clears instead of undoing | Distinct undo, cancel and clear-solo actions; candidate chords above need reach review |
| Leave a legacy screen during playback | HOME returns LIVE, potentially requiring another press for SOUND | HOME goes directly to SOUND |

These are reasoned traces, not measured usability improvements. Test key release
after navigation, held-key remapping, modifier order, linked selection, stopped
transport and a replaced queued section when implementation is authorized.

## First implementation increment to review

1. Make focus/view independent; remove MIX's unmodified black-key mute exception.
2. Make repeated part selection and ARP entry non-audible and predictable.
3. Normalize key precedence and capture held-gesture identity through release.
4. Stop unrelated knob turns from cancelling effects; preserve roll + filter.
5. Normalize SELECT/tempo and one-press HOME return. Name the active kit/voice/group.

Keep DSP, drum generation, scene storage, parameter banks and autonomous Director
expansion out of this increment. Resolve recovery chords before implementation,
then update the exact key map alongside dispatch code. A 240×240 native preview
and panel rehearsal should follow this behavioral choice, with minimum 20 px
labels, 24 px headings and 36 px prominent values. No new screen mockup is included
here because the first decision concerns interaction rules, not graphic layout.
