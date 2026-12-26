#include "include_asm.h"

#include "common.h"
typedef int TI16 __attribute__((mode(TI)));
extern u8 *g_hero_moby NOT_SDA;
extern s32 g_cam_effect_saved_value_b __attribute__((sda));
extern s32 g_boss_camera_timer;
extern void moby_queue_hit(void *,void *,s32,const TI16 *,const float *,f32);
extern void moby_queue_hit_default_push(void *,void *,s32,const TI16 *,f32);

/* Plays a camera or hero effect on a target, either with extra settings or without. (PAL: 50 Hz timer) */
void cam_play_effect_on_target_pal(u8 *target,s32 flags,s32 duration,TI16 *position,float *settings,s32 save)
{
    TI16 copy=*position;
    if(settings!=0)
        moby_queue_hit(g_hero_moby,target,flags,&copy,settings,(f32)duration);
    else
        moby_queue_hit_default_push(g_hero_moby,target,flags,&copy,(f32)duration);
    if((flags&4)!=0 || save!=0) g_boss_camera_timer=((s32)(g_cam_effect_saved_value_b) * 5 + 2) / 6;
}
