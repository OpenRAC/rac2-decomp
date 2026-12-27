#include "common.h"
#include "pal_units.h"
#include "game/hero.h"
#include "game/math.h"
#include "structs/camera.h"

#include "structs/hero.h"
#include "structs/vector.h"
extern CameraSystem g_camera_l00;

/* Copies the hero turning values from the animation data and slows the turn depending on which way the hero is leaning. */
void hero_update_turn_from_anim_pal(void)
{
    float factor;
    g_hero.lock_yaw=g_hero.motion.move_yaw;
    qcopy_nc(g_hero.lock_dir,g_hero.motion.move_dir);
    FastDecTimer(&g_hero.strafe_lean_timer);
    FastDecTimer(&g_hero.strafe_turn_timer);
    factor=1.0f;
    if(g_hero.vehicle_mode==HERO_AS_RATCHET) {
        if(g_hero.strafe_anim_state==0) {
            g_hero.strafe_turn_timer=5;
            if(g_hero.strafe_lean_timer!=0) factor=-0.25f;
        } else if(g_hero.strafe_anim_state==1) {
            g_hero.strafe_lean_timer=5;
            if(g_hero.strafe_turn_timer!=0)
                factor=(4.0f-(float)g_hero.strafe_turn_timer)*0.25f;
        }
    }
    g_hero.motion.move_yaw=g_camera_l00.rot[2];
    g_hero.ground_speed*=factor;
    qcopy_nc(g_hero.motion.move_dir,g_camera_l00.matrix[0]);
    g_hero.motion.yaw_rate=g_hero.saved_yaw_rate;
    hero_steer_heading(0,PAL_ACCEL(0.037f),PAL_ACCEL(0.25f),PAL_SPEED(DEG_PER_SEC(700)));
    {
        float saved=g_hero.motion.yaw_rate;
        g_hero.motion.yaw_error=0.0f;
        g_hero.saved_yaw_rate=saved;
    }
    g_hero.motion.yaw_rate=0.0f;
}
