/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define X0X_DRUM_TABLES_DEFINE
#include "dsp/fxbus.h"
static fxbus_t f;
static int16_t buffer[55432];
int main(void)
{
    static const char *const names[]={"1/32","1/16","1/4","3/8","1/2","5/8","6/8","7/8","1/1"};
    static const unsigned num[]={1,1,1,3,1,5,6,7,1},den[]={32,16,4,8,2,8,8,8,1};
    static const float tempos[]={20.0f,60.0f,125.0f,275.0f};
    const x0x_param_t *p=fxbus_param(FX_DL_TIME);
    fxbus_init(&f,buffer,55432);assert(p->max==8 && p->def==DELAY_1_4);
    for(unsigned t=0;t<sizeof tempos/sizeof tempos[0];++t) {
        fxbus_set_bpm(&f,tempos[t]);
        for(int i=0;i<=p->max;++i) {
            float expected=240000.0f*(float)num[i]/(float)den[i]/tempos[t];
            const float maximum=(float)(55432-256)/44100.0f*1000.0f;
            while(expected>maximum)expected*=0.5f;
            assert(!strcmp(p->names[i],names[i]));fxbus_set(&f,FX_DL_TIME,i);
            if(f.dl_time_ms<expected-0.001f || f.dl_time_ms>expected+0.001f) {
                fprintf(stderr,"delay %s at %.0f BPM: got %.3f ms, expected %.3f ms\n",names[i],(double)tempos[t],(double)f.dl_time_ms,(double)expected);return 1;
            }
        }
    }
    fxbus_set(&f,FX_DL_TIME,-1);assert(fxbus_get(&f,FX_DL_TIME)==0);
    fxbus_set(&f,FX_DL_TIME,127);assert(fxbus_get(&f,FX_DL_TIME)==8);
    puts("delay grid: exact labels, whole-note fractions, tempo/capacity folding and bounds OK");return 0;
}
