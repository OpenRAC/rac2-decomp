#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern int FastDecTimer(char *);
typedef struct { u8 pad[0x158]; float value; u8 gap[0x370-0x15c]; VecQuad vector; } AnimBase;
extern AnimBase g_camera_l00_state;
extern void hero_steer_heading(int, float, float, float);
/* Copies the hero turning values from the animation data and slows the turn depending on which way the hero is leaning. */
void hero_update_turn_from_anim(void)
{
    Hero *hero = &g_hero;
    float factor;
    hero->lock_yaw=hero->motion.move_yaw;
    qcopy_nc(hero->lock_dir,hero->motion.move_dir);
    FastDecTimer(&hero->strafe_lean_timer);
    FastDecTimer(&hero->strafe_turn_timer);
    factor=1.0f;
    if(hero->vehicle_mode==HERO_AS_RATCHET) {
        if(hero->strafe_anim_state==0) {
            hero->strafe_turn_timer=5;
            if(hero->strafe_lean_timer!=0) factor=-0.25f;
        } else if(hero->strafe_anim_state==1) {
            hero->strafe_lean_timer=5;
            if(hero->strafe_turn_timer!=0)
                factor=(4.0f-(float)hero->strafe_turn_timer)*0.25f;
        }
    }
    {
        Hero *hero_block = &g_hero;
        AnimBase *anim=&g_camera_l00_state;
        hero_block->motion.move_yaw=anim->value;
        hero_block->ground_speed*=factor;
        qcopy_nc(hero_block->motion.move_dir,&anim->vector);
        hero_block->motion.yaw_rate=hero_block->saved_yaw_rate;
        hero_steer_heading(0,0.037f,0.25f,0.2036217749118805f);
        {
            float saved=hero_block->motion.yaw_rate;
            hero_block->motion.yaw_error=0.0f;
            hero_block->saved_yaw_rate=saved;
        }
        hero_block->motion.yaw_rate=0.0f;
    }
}
