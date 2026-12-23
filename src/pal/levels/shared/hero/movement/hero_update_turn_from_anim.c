#include "include_asm.h"


#include "common.h"
extern u8 g_hero_state_byte_view[];
extern int FastDecTimer(char *);
typedef int AnimQuad __attribute__((mode(TI)));
typedef struct { u8 pad[0x158]; float value; u8 gap[0x370-0x15c]; AnimQuad vector; } AnimBase;
extern AnimBase g_scalar_transition_state;
extern void hero_steer_heading(int, float, float, float);

/* Copies the hero turning values from the animation data and slows the turn depending on which way the hero is leaning. */
void hero_update_turn_from_anim_pal(void)
{
    u8 *p=g_hero_state_byte_view;
    float f;
    *(float *)(p+0x1458)=*(float *)(p+0x1a0);
    qcopy_nc(p+0x1440,p+0x190);
    FastDecTimer(p+0x146c);
    FastDecTimer(p+0x146e);
    f=1.0f;
    if(p[0x22b4]==0) {
        if(p[0x1457]==0) {
            *(short *)(p+0x146e)=5;
            if(*(short *)(p+0x146c)!=0) f=-0.25f;
        } else if(p[0x1457]==1) {
            *(short *)(p+0x146c)=5;
            if(*(short *)(p+0x146e)!=0)
                f=(4.0f-(float)*(short *)(p+0x146e))*0.25f;
        }
    }
    {
        u8 *q=g_hero_state_byte_view;
        AnimBase *anim=&g_scalar_transition_state;
        *(float *)(q+0x1a0)=anim->value;
        *(float *)(q+0x1b4)*=f;
        qcopy_nc(q+0x190,&anim->vector);
        *(float *)(q+0x1a4)=*(float *)(q+0x145c);
        hero_steer_heading(0,0.053280003f,0.36f,0.24434614f);
        {
            float saved=*(float *)(q+0x1a4);
            *(float *)(q+0x1a8)=0.0f;
            *(float *)(q+0x145c)=saved;
        }
        *(float *)(q+0x1a4)=0.0f;
    }
}


