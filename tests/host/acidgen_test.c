/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "seq/tb3po.h"
#include "seq/acidgen.h"
static unsigned events(const bpart_t *b,unsigned flag)
{
    unsigned n=0;
    for(unsigned s=0;s<b->len;++s)n+=(b->step[s].flags&flag)!=0;
    return n;
}
static uint64_t notes(const bpart_t *b)
{
    uint64_t mask=0;
    for(unsigned s=0;s<b->len;++s)if(bstep_gate(&b->step[s])==G_NOTE)mask|=UINT64_C(1)<<s;
    return mask;
}
int main(void)
{
    static const unsigned masks[6]={0x5adu,0x5abu,0x9adu,0x4a9u,0x6adu,0xab5u};
    unsigned seed,scale,beat=0,weak=0,both=0;
    for(scale=0;scale<TB3PO_NSCALES;++scale)for(seed=1;seed<=256;++seed) {
        bpart_t a={0},again,b;
        int s;
        a.len=16;a.transpose=24;tb3po_defaults(&a.gen,seed);
        a.gen.scale=(uint8_t)scale;
        again=a;acidgen_generate(&a,0,0);acidgen_generate(&again,0,0);
        assert(!memcmp(&a,&again,sizeof a));
        for(s=0;s<16;++s) {
            int gate=bstep_gate(&a.step[s]);
            assert(a.step[s].note<=127);
            if(gate!=G_REST) {
                unsigned degree=(a.step[s].note+12u-a.gen.root)%12u;
                assert(masks[scale]&(1u<<degree));
                if(!(s&3))++beat;
                if(s==1 || s==5 || s==7)++weak;
                if((a.step[s].flags&(BS_ACCENT|BS_SLIDE))==(BS_ACCENT|BS_SLIDE))++both;
            }
            if(a.step[s].flags&BS_SLIDE)assert(bstep_gate(&a.step[(s+1)&15])!=G_REST);
        }
        b=again;b.gen.seed^=0x13579bdu;acidgen_generate(&b,1,&a);
        assert(b.gen.scale==a.gen.scale && b.gen.root==a.gen.root);
        a.gen.density=0;acidgen_generate(&a,0,0);
        assert(notes(&a)==1 && bstep_gate(&a.step[0])==G_NOTE);
        assert(!events(&a,BS_ACCENT) && !events(&a,BS_SLIDE));
    }
    assert(beat*3u>weak*4u && both>0);
    for(unsigned len=1;len<=NSTEPS;++len) {
        bpart_t a={0};a.len=(uint8_t)len;tb3po_defaults(&a.gen,len);
        acidgen_generate(&a,0,0);
        for(unsigned s=len;s<NSTEPS;++s)assert(bstep_gate(&a.step[s])==G_REST);
    }
    /* Note density: minimum is one note, maximum is full for A/B,
     * including B against a completely occupied lead. Parameters change only
     * their own event kind, not the motif or rhythm. */
    for(unsigned voice=0;voice<NBASS;++voice)for(seed=1;seed<=16;++seed) {
        bpart_t config={0},lead={0},previous={0};
        config.len=lead.len=16;tb3po_defaults(&config.gen,seed);
        for(unsigned s=0;s<16;++s)lead.step[s].flags=G_NOTE;
        for(unsigned density=0;density<=100;++density) {
            bpart_t full,zero;
            config.gen.density=(uint8_t)density;
            config.gen.accent=config.gen.slide=100;
            full=config;acidgen_generate(&full,(int)voice,voice?&lead:0);
            config.gen.accent=config.gen.slide=0;
            zero=config;acidgen_generate(&zero,(int)voice,voice?&lead:0);
            assert(notes(&zero)==notes(&full));
            assert((notes(&previous)&notes(&full))==notes(&previous));
            assert(!events(&zero,BS_ACCENT) && !events(&zero,BS_SLIDE));
            for(unsigned s=0;s<16;++s)assert(zero.step[s].note==full.step[s].note);
            if(!density)assert(notes(&full)==1 && events(&full,BS_ACCENT)==1);
            if(density==100) {
                assert(notes(&full)==UINT64_C(0xffff));
                assert(events(&full,BS_ACCENT)==16 && events(&full,BS_SLIDE)==16);
            }
            {
                unsigned last_accent=0,last_slide=0,active=0,eligible=0;
                for(unsigned s=0;s<16;++s) {
                    active+=bstep_gate(&full.step[s])==G_NOTE;
                    eligible+=bstep_gate(&full.step[s])==G_NOTE && bstep_gate(&full.step[(s+1)&15])==G_NOTE;
                }
                for(unsigned amount=0;amount<=100;amount+=25) {
                    bpart_t a=config,sl=config;
                    a.gen.accent=(uint8_t)amount;sl.gen.slide=(uint8_t)amount;
                    acidgen_generate(&a,(int)voice,voice?&lead:0);
                    acidgen_generate(&sl,(int)voice,voice?&lead:0);
                    assert(notes(&a)==notes(&full) && notes(&sl)==notes(&full));
                    unsigned wanted_slide=active*amount/100u;
                    if(wanted_slide>eligible)wanted_slide=eligible;
                    assert(events(&a,BS_ACCENT)==active*amount/100u);
                    assert(events(&sl,BS_SLIDE)==wanted_slide);
                    assert(events(&a,BS_ACCENT)>=last_accent && events(&sl,BS_SLIDE)>=last_slide);
                    assert(!events(&a,BS_SLIDE) && !events(&sl,BS_ACCENT));
                    for(unsigned s=0;s<16;++s) {
                        assert(a.step[s].note==full.step[s].note && sl.step[s].note==full.step[s].note);
                        if(sl.step[s].flags&BS_SLIDE)assert(bstep_gate(&sl.step[(s+1)&15])==G_NOTE);
                    }
                    last_accent=events(&a,BS_ACCENT);last_slide=events(&sl,BS_SLIDE);
                }
                assert(last_accent==events(&full,BS_ACCENT) && last_slide==events(&full,BS_SLIDE));
            }
            previous=full;
        }
    }
    for(unsigned len=1;len<=NSTEPS;++len) {
        bpart_t a={0};a.len=(uint8_t)len;tb3po_defaults(&a.gen,len);
        a.gen.density=0;a.gen.accent=a.gen.slide=100;acidgen_generate(&a,0,0);
        assert(notes(&a)==1 && events(&a,BS_ACCENT)==1);
        assert(events(&a,BS_SLIDE)==(len==1?1u:0u));
        a.gen.density=100;acidgen_generate(&a,0,0);
        assert(events(&a,BS_ACCENT)==len && events(&a,BS_SLIDE)==len);
    }
    puts("acidgen: deterministic/legal motif, note density, one-note minimum, full maximum, independent articulation, A/B and lengths OK");
    return 0;
}
