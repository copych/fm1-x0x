/* SPDX-License-Identifier: GPL-3.0-only */
/* Main-loop live generator. Design reference: copych/AcidBox AcidBanger.ino,
 * beat weighting and shared pitch vocabulary; credited there to Vitling/David
 * Whiting, thement@ibawizard.net and Copych, CC BY 4.0:
 * https://github.com/copych/AcidBox/blob/S3-regular/AcidBanger.ino
 * Independent implementation with motif recurrence and A/B space sharing;
 * not a replacement for classic TB-3PO. */
#pragma once
#include "pattern.h"
/* Explicit IDs match the existing generator's stored scale byte. */
enum eAcidPitchSet { ACID_MINOR=0, ACID_PHRYGIAN=1, ACID_HARMONIC_MINOR=2,
    ACID_MINOR_PENTATONIC=3, ACID_DORIAN=4, ACID_MAJOR=5, ACID_PITCH_SETS_COUNT };
static inline uint32_t acidgen_random(uint32_t *state)
{
    uint32_t x=*state?*state:1u;
    x^=x<<13;x^=x>>17;x^=x<<5;*state=x;return x;
}
static inline unsigned acidgen_percent(uint32_t *state)
{ return acidgen_random(state)%100u; }
static inline uint16_t acidgen_score(uint32_t seed, int step, uint32_t salt)
{
    uint32_t r=seed ^ ((uint32_t)(step+1)*0x9e3779b9u) ^ salt;
    acidgen_random(&r);
    return (uint16_t)(acidgen_random(&r)&511u);
}
/* Stable ranking makes each budget a subset of the next. Ties use step order.
 * All loops are bounded by NSTEPS; called only on main-loop staging. */
static inline void acidgen_select(bpart_t *b, const uint16_t *score, int n,
                                 unsigned wanted, uint8_t flag)
{
    int s,j;
    if(!wanted)return;
    for(s=0;s<n;++s)if(score[s]!=UINT16_MAX) {
        unsigned rank=0;
        for(j=0;j<n;++j)if(score[j]<score[s] || (score[j]==score[s] && j<s))++rank;
        if(rank<wanted)b->step[s].flags|=flag;
    }
}
static inline void acidgen_generate(bpart_t *b, int voice, const bpart_t *lead)
{
    static const uint8_t intervals[ACID_PITCH_SETS_COUNT][7]={
        {0,2,3,5,7,8,10},{0,1,3,5,7,8,10},{0,2,3,5,7,8,11},
        {0,3,5,7,10,0,0},{0,2,3,5,7,9,10},{0,2,4,5,7,9,11}
    };
    const tb3po_cfg_t *g=&b->gen;
    unsigned scale=g->scale<ACID_PITCH_SETS_COUNT?g->scale:ACID_MINOR;
    unsigned count=scale==ACID_MINOR_PENTATONIC?5u:7u;
    unsigned density=g->density>100?100:g->density,range=g->oct_range;
    unsigned accent=g->accent>100?100:g->accent,slide=g->slide>100?100:g->slide;
    uint32_t rng=g->seed ^ (voice?0x9e3779b9u:0u);
    uint16_t score[NSTEPS];
    unsigned notes,eligible=0,wanted;
    int n=b->len,s;
    if(n<1)n=1;
    if(n>NSTEPS)n=NSTEPS;
    if(range<1)range=1;
    if(range>3)range=3;
    for(s=0;s<NSTEPS;++s) {b->step[s].note=0;b->step[s].flags=G_REST;}
    /* Build the motif independently of activity and articulation controls. */
    for(s=0;s<n;++s) {
        unsigned draw,degree,oct;
        int note;
        if(s>=8 && acidgen_percent(&rng)<75u)b->step[s].note=b->step[s%8].note;
        else {
            draw=acidgen_random(&rng)%16u;
            /* Repeated root/fifth choices are deliberate pitch weights. */
            degree=draw<8u?0u:draw<12u?(scale==ACID_MINOR_PENTATONIC?3u:4u):acidgen_random(&rng)%count;
            oct=acidgen_percent(&rng)<(voice?40u:75u)?0u:acidgen_random(&rng)%range;
            note=12*((int)g->base_oct+1)+(g->root<12?g->root:9);
            if(s)note+=intervals[scale][degree]+12*(int)oct;
            if(note>127)note=127;
            b->step[s].note=(uint8_t)note;
        }
    }
    /* Density controls note count only, starting at one root note.
     * Beat preference and B's space sharing rank candidates, never delete hits
     * afterwards: the full setting must stay full, including for B. */
    notes=1u+((unsigned)(n-1)*density+50u)/100u;
    for(s=0;s<n;++s) {
        unsigned weight=s%4==0?90u:s%3==0?80u:s%2==0?50u:10u;
        unsigned penalty=lead && lead->len && lead->len<=NSTEPS && (s&3) &&
            bstep_gate(&lead->step[s%lead->len])==G_NOTE ? 512u : 0u;
        score[s]=s?(uint16_t)((100u-weight)*8u+acidgen_score(g->seed,s,0x17b52d3fu)+penalty):0;
    }
    acidgen_select(b,score,n,notes,G_NOTE);
    /* Articulation amounts are percentages of present notes, independent of
     * density. Slides additionally require an active destination note.
     * Independent score streams keep the controls independent of one another. */
    for(s=0;s<n;++s)score[s]=bstep_gate(&b->step[s])==G_NOTE?
        acidgen_score(g->seed,s,0xa1c39e75u):UINT16_MAX;
    acidgen_select(b,score,n,notes*accent/100u,BS_ACCENT);
    for(s=0;s<n;++s) {
        int allowed=bstep_gate(&b->step[s])==G_NOTE && bstep_gate(&b->step[(s+1)%n])==G_NOTE;
        score[s]=allowed?acidgen_score(g->seed,s,0x5d21f873u):UINT16_MAX;
        eligible+=(unsigned)allowed;
    }
    wanted=notes*slide/100u;
    if(wanted>eligible)wanted=eligible;
    acidgen_select(b,score,n,wanted,BS_SLIDE);
}
