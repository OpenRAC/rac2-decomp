#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/animation.h"
#include "pvars/trooper.h"

/* The two rate pairs the state table selects and the four scales the emitter applies. */
extern f32 g_guard_anim_rate_a __attribute__((sda));
extern f32 g_guard_anim_rate_b __attribute__((sda));
extern f32 g_guard_switch_rate_a __attribute__((sda));
extern f32 g_guard_switch_rate_b __attribute__((sda));
extern f32 g_guard_anim_rate_c __attribute__((sda));
extern f32 g_guard_anim_rate_d __attribute__((sda));

/* Fires the object's emitter for the new state, doubles the object's rate, arms the two
   animation tables the state selects and hands the state to both owners. */
void guard_switch_animation(Moby *moby, s32 anim_id, s32 anim_flags, s32 blend_frames) {
    TrooperVars *vars = moby->pvars;
    f32 rate0, rate1, rate2, rate3;
    Moby *owner;

    if (anim_id == 12) {
        rate0 = g_guard_anim_rate_a;
        rate1 = g_guard_anim_rate_b;
        rate2 = g_guard_anim_rate_c;
        rate3 = g_guard_anim_rate_d;
        moby_set_controller_speed_limits(moby, rate0 * PER_SEC_SQ(1), rate1 * PER_SEC(1),
            rate2 * DEG_PER_SEC_SQ(1),
            rate3 * DEG_PER_SEC(1));
        vars->move.turn_braking = vars->move.turn_braking * 2.0f;
    } else {
        rate0 = g_guard_switch_rate_a;
        rate1 = g_guard_switch_rate_b;
        rate2 = g_guard_anim_rate_c;
        rate3 = g_guard_anim_rate_d;
        moby_set_controller_speed_limits(moby, rate0 * PER_SEC_SQ(1), rate1 * PER_SEC(1),
            rate2 * DEG_PER_SEC_SQ(1),
            rate3 * DEG_PER_SEC(1));
        vars->move.turn_braking = vars->move.turn_braking * 2.0f;
    }
    if ((u32)(anim_id - 13) < 3) {
        vars->reaction.speed = 0;
        vars->reaction.rise_speed = 0;
        vars->reaction.gravity = 0;
        vars->reaction.fall_gravity = 0;
        vars->reaction.drag = 0;
        vars->reaction.small_anim = 0xF;
        vars->reaction.big_anim = 0xF;
        vars->reaction.small_top_time = 7;
        vars->reaction.small_land_time = 0x13;
        vars->reaction.big_top_time = 7;
        vars->reaction.big_land_time = 0x13;
        vars->reaction.death_anim = 0xF;
        vars->reaction.death_top_time = 7;
        vars->reaction.death_land_time = 0x13;
        vars->reaction.no_motion = 1;
    } else if (anim_id == 0x10) {
        vars->reaction.gravity = PER_SEC_SQ(15);
        vars->reaction.big_anim = 0x11;
        vars->reaction.no_motion = 0;
        vars->reaction.speed = PER_SEC(22);
        vars->reaction.rise_speed = PER_SEC(7);
        vars->reaction.fall_gravity = PER_SEC_SQ(30);
        vars->reaction.drag = PER_SEC_SQ(15);
        vars->reaction.small_anim = 0x12;
        vars->reaction.death_anim = 0x14;
        vars->reaction.small_top_time = 5;
        vars->reaction.small_land_time = 9;
        vars->reaction.big_top_time = 4;
        vars->reaction.big_land_time = 7;
        vars->reaction.death_top_time = 0xA;
        vars->reaction.death_land_time = 0x11;
    }
    if (moby->next_seq != anim_id)
        anim_start_blended(moby, anim_id, anim_flags, blend_frames);
    owner = vars->torso;
    if (owner != 0 && owner->next_seq != anim_id)
        anim_start_blended(owner, anim_id, anim_flags, blend_frames);
}
