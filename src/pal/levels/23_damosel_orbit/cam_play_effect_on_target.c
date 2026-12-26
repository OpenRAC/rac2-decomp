#include "common.h"
#include "pal_frames.h"
#include "game/moby.h"

#include "structs/hero.h"
#include "structs/vector.h"
extern s32 g_cam_effect_saved_value_b __attribute__((sda));
extern s32 g_boss_camera_timer;

/* Plays a camera or hero effect on a target, either with extra settings or without. (PAL: 50 Hz timer) */
void cam_play_effect_on_target_pal(u8 *target,s32 flags,s32 duration,VecQuad *position,float *settings,s32 save)
{
    VecQuad copy=*position;
    if(settings!=0)
        moby_queue_hit(g_hero.moby,target,flags,&copy,settings,(f32)duration);
    else
        moby_queue_hit_default_push(g_hero.moby,target,flags,&copy,(f32)duration);
    if((flags&4)!=0 || save!=0) g_boss_camera_timer=PAL_FRAMES(g_cam_effect_saved_value_b);
}
