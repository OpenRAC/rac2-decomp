#include "include_asm.h"


#include "common.h"
#include "structs/hero.h"
extern int FastDecTimer(char *);
typedef int AnimQuad __attribute__((mode(TI)));
typedef struct { u8 pad[0x158]; float value; u8 gap[0x370-0x15c]; AnimQuad vector; } AnimBase;
extern AnimBase g_camera_l00_state;
extern void hero_steer_heading(int, float, float, float);

/* Copies the hero turning values from the animation data and slows the turn depending on which way the hero is leaning. */
void hero_update_turn_from_anim_pal(void)
{
    Hero *p = &g_hero;
    float f;
    p->lock_yaw=p->motion.move_yaw;
    qcopy_nc(p->items[6].lock_dir,p->motion.move_dir);
    FastDecTimer((char *)(u8 *)p +0x146c);
    FastDecTimer((char *)(u8 *)p +0x146e);
    f=1.0f;
    if(p->vehicle_mode==HERO_AS_RATCHET) {
        if(p->strafe_anim_state==0) {
            *(short *)((char *)(u8 *)p + 0x146E)=5;
            if(*(short *)((char *)(u8 *)p + 0x146C)!=0) f=-0.25f;
        } else if(p->strafe_anim_state==1) {
            *(short *)((char *)(u8 *)p + 0x146C)=5;
            if(*(short *)((char *)(u8 *)p + 0x146E)!=0)
                f=(4.0f-(float)*(short *)((char *)(u8 *)p + 0x146E))*0.25f;
        }
    }
    {
        Hero *q = &g_hero;
        AnimBase *anim=&g_camera_l00_state;
        q->motion.move_yaw=anim->value;
        q->ground_speed*=f;
        qcopy_nc(q->motion.move_dir,&anim->vector);
        q->motion.yaw_rate=*(float *)((char *)(u8 *)q + 0x145C);
        hero_steer_heading(0,0.053280003f,0.36f,0.24434614f);
        {
            float saved=q->motion.yaw_rate;
            q->motion.yaw_error=0.0f;
            *(float *)((char *)(u8 *)q + 0x145C)=saved;
        }
        q->motion.yaw_rate=0.0f;
    }
}


