/* KEPT: the hero's moby is read as a field of g_hero_state, not as a symbol of its own: that gives retail's order in
   TURRET_STRIKES. */
#include "structs/three_part_turret.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float v[4]; } Vector;

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_0000[0x80];
    /* 0x0080 */ f32 position[4];
    u8 unk_0090[0x2200];
    /* 0x2290 */ Moby *moby;
    u8 unk_2294[0x208];
    /* 0x249C */ Moby *target; /* the moby that hit him (assumed) */
} HeroState;

/* The animations, named after the state that plays them (assumed). */
enum {
    ANIM_WAKE = 1,
    ANIM_IDLE = 4,
    ANIM_REST = 7,
    ANIM_WALK = 8,
    ANIM_RUN = 11,
    ANIM_COME_DOWN = 14,
    ANIM_LAND = 15,
    ANIM_STRIKE = 16,
    ANIM_AFTER_HIT = 17,
    ANIM_DROP = 25,
    ANIM_FALL = 26
};

#define KEEP_BEHAVIOR -1 /* for moby_set_state */

/* For moby_set_controller_speed_limits. */
#define WALK_SPEEDS 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f
#define RUN_SPEEDS 0.0044444446f, 0.13333334f, 0.001163553f, 0.10471977f

extern HeroState g_hero_state;
extern char g_str_turret_ticks_debug[];

extern void STUB_printf(const char *format, ...);
extern void gfx_register_world_draw_callback(void (*draw)(Moby *), Moby *moby);
extern void gfx_register_overlay_draw_callback(void (*draw)(Moby *), Moby *moby);
extern void FastVecSub(void *out, void *a, void *b);
extern float vec_length_xy(void *vector);
extern float fast_vec_dist(void *a, void *b);
extern float vec_distance_xy(void *a, void *b);
extern float mat_fast_helper_a(float x, float y); /* atan2 (assumed) */
extern void euler_rotation_basis(void *out, void *angles);
extern float FastDiffRots(float a, float b);
extern void moby_mark_spawned(void *moby);
extern float moby_get_anim_value(Moby *moby); /* the frame it is at (assumed) */
extern void anim_start_blended(Moby *moby, int seq, int frame, int blend_frames);
extern void moby_set_state(Moby *moby, int state, int behavior);
extern int math_random_int_range(int low, int high);
extern float moby_turn_toward_position(Moby *moby, void *target, void *speed, float acceleration, float damping, float max_speed);
extern float coll_probe_ground_height_below(void *position, int unk_mode, float height);
extern int coll_test_hit_at_bone(Moby *moby, int joint, float radius, float damage, int mode, float unk_z, int unk_a, int unk_b, int unk_c);
extern float math_spring_float_to_goal(s32 value, float goal, s32 speed, float acceleration, float damping, float max_speed);
extern float vec_spring_to_target(s32 position, s32 target, s32 speed, float acceleration, float damping, float max_speed);
extern float math_step_value_toward_target(float *value, void *speed, float goal, float acceleration, float damping, float max_speed);
extern void moby_scale_owner_words_by_angles(Moby *moby, void *tilt_phase, void *turn_phase, float amplitude, float tilt_step, float turn_step);
extern int moby_dispatch_action_by_kind(Moby *moby, void *reaction);
extern s32 flag_set_second_pending(Moby *moby); /* 1 in the first frame of a behavior */
extern int moby_turn_toward_target_and_step(Moby *moby, float *target, float angle);
extern int moby_step_controller(Moby *moby, void *position, float yaw);
extern void moby_set_controller_speed_limits(Moby *moby, float acceleration, float max_speed, float turn_acceleration, float max_turn_speed);
extern void three_part_turret_init_update(Moby *moby);
extern void three_part_turret_update_parts(Moby *moby);
extern void three_part_turret_draw_effects(Moby *moby);
extern void gfx_record_trail_point(Moby *moby);
extern void gfx_draw_trail_ribbon(Moby *moby);

/* Updates the enemy: it hovers or waits until the hero comes near or its group is alerted, comes down, walks to him and
   strikes. The first switch decides when that changes, the second does what the state needs. */
void three_part_turret_update(Moby *moby)
{
    TurretVars *vars = moby->pvars;
    Vector target, delta;
    float ground, frame, goal; /* goal: a height below the ground, so that it does not slow down */
    int result; /* 1: it is dead, 2: the reaction to the hit is over (assumed) */

    three_part_turret_init_update(moby);
    switch (moby->behavior /* 0x95: the behavior */) {
    case TURRET_BEHAVIOR_WAIT:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, WALK_SPEEDS);
        }
        if ((vars->hero_zone == HERO_NEAR) && vars->may_attack) {
            moby_set_state(moby, TURRET_WAKES, TURRET_BEHAVIOR_ATTACK);
            if (moby->next_seq != ANIM_WAKE) {
                anim_start_blended(moby, ANIM_WAKE, 0, 4);
            }
            if (vars->landing_place != -1) {
                moby_set_state(moby, TURRET_FLIES_IN, TURRET_BEHAVIOR_FLY_IN);
                if (moby->next_seq != ANIM_FALL) {
                    anim_start_blended(moby, ANIM_FALL, 0, 4);
                }
            }
        } else if (vars->is_alerted) {
            moby_set_state(moby, TURRET_RESTS, TURRET_BEHAVIOR_REST);
            vars->is_alerted = 0;
            if (vars->timer < 300) {
                vars->timer = math_random_int_range(480, 600);
            }
        }
        break;
    case TURRET_BEHAVIOR_HOVER:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, WALK_SPEEDS);
        }
        if ((vars->hero_zone == HERO_NEAR) && vars->may_attack) {
            moby_set_state(moby, TURRET_DROPS, TURRET_BEHAVIOR_ATTACK);
            if (moby->next_seq != ANIM_DROP) {
                anim_start_blended(moby, ANIM_DROP, 0, 4);
            }
        } else if (vars->is_alerted && vars->may_attack) {
            vars->is_alerted = 0;
            moby_set_state(moby, TURRET_DROPS, TURRET_BEHAVIOR_ATTACK);
            if (moby->next_seq != ANIM_DROP) {
                anim_start_blended(moby, ANIM_DROP, 0, 4);
            }
        }
        break;
    case TURRET_BEHAVIOR_REST:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, WALK_SPEEDS);
        }
        if ((vars->hero_zone == HERO_NEAR) && vars->may_attack) {
            moby_set_state(moby, TURRET_WAKES, TURRET_BEHAVIOR_ATTACK);
            if (moby->next_seq != ANIM_WAKE) {
                anim_start_blended(moby, ANIM_WAKE, 0, 4);
            }
        } else if (vars->timer == 0) {
            moby_set_state(moby, TURRET_IDLES, TURRET_BEHAVIOR_WAIT);
            if (moby->next_seq != ANIM_IDLE) {
                anim_start_blended(moby, ANIM_IDLE, 0, 10);
            }
        }
        break;
    case TURRET_BEHAVIOR_ATTACK:
        if (flag_set_second_pending(moby)) {
            moby_set_controller_speed_limits(moby, RUN_SPEEDS);
        }
        if ((vars->hero_zone != HERO_FAR) && (vars->hero_zone != HERO_NEAR)) {
            if (moby->state != TURRET_DROPS) {
                if (moby->state != TURRET_FALLS) {
                    moby_set_state(moby, TURRET_RESTS, TURRET_BEHAVIOR_REST);
                    if (moby->next_seq != ANIM_REST) {
                        anim_start_blended(moby, ANIM_REST, 0, 10);
                    }
                    vars->timer = math_random_int_range(580, 600);
                }
            }
        }
        break;
    case TURRET_BEHAVIOR_HURT:
        result = moby_dispatch_action_by_kind(moby, &vars->reaction);
        if (result & 1) {
            moby_mark_spawned(vars->rotors[0]);
            moby_mark_spawned(vars->rotors[1]);
            moby_mark_spawned(vars->rotors[2]);
            moby_mark_spawned(moby);
            return;
        }
        if (result & 2) {
            if ((vars->hero_zone == HERO_FAR) || (vars->hero_zone == HERO_NEAR)) {
                moby_set_state(moby, TURRET_WALKS, TURRET_BEHAVIOR_ATTACK);
                if (moby->next_seq != ANIM_RUN) {
                    anim_start_blended(moby, ANIM_RUN, 0, 10);
                }
            } else {
                moby_set_state(moby, TURRET_RESTS, TURRET_BEHAVIOR_REST);
                if (moby->next_seq != ANIM_REST) {
                    anim_start_blended(moby, ANIM_REST, 0, 10);
                }
                vars->timer = math_random_int_range(580, 600);
            }
            if (vars->may_attack != 1) {
                vars->may_attack = 1;
            }
        }
        break;
    }

    switch (moby->state) {
    case TURRET_IDLES:
        break;
    case TURRET_HOVERS:
        moby_scale_owner_words_by_angles(moby, &vars->sway_phase, &vars->sway_turn, 0.06981318f, 0.052359886f, 0.013089972f);
        break;
    case TURRET_DROPS:
        vars->ticks++;
        moby_turn_toward_position(moby, g_hero_state.moby, &vars->yaw_speed, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal((s32)&moby->rot[1], 0.0f, (s32)&vars->tilt_speed, 0.016666668f, 0.0f, 0.06666667f);
        math_spring_float_to_goal((s32)&moby->rot[0], 0.0f, (s32)&vars->tilt_speed, 0.016666668f, 0.0f, 0.06666667f);
        {
            float level = coll_probe_ground_height_below(moby->position, 0, 0.5f);

            /* BUG: it sinks by a part of how high the ground is in the level, not of how high it is above that. */
            if (moby->position[2] - level > 0.05f) {
                moby->position[2] = moby->position[2] - level * 0.00025f;
            } else {
                moby_set_state(moby, TURRET_LANDS, KEEP_BEHAVIOR);
                if (moby->next_seq != ANIM_LAND) {
                    anim_start_blended(moby, ANIM_LAND, 0, 3);
                }
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, TURRET_FALLS, KEEP_BEHAVIOR);
            if (moby->next_seq != ANIM_FALL) {
                anim_start_blended(moby, ANIM_FALL, 0, 15);
            }
        }
        break;
    case TURRET_FALLS:
        vars->ticks++;
        moby_turn_toward_position(moby, g_hero_state.moby, &vars->yaw_speed, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal((s32)&moby->rot[1], 0.0f, (s32)&vars->tilt_speed, 0.016666668f, 0.0f, 0.06666667f);
        math_spring_float_to_goal((s32)&moby->rot[0], 0.0f, (s32)&vars->tilt_speed, 0.016666668f, 0.0f, 0.06666667f);
        ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        goal = ground - 3.0f;
        if (moby->position[2] - ground > 0.05f) {
            math_step_value_toward_target(&moby->position[2], &vars->height_speed, goal, 0.016666668f, 0.16333334f, 0.16666667f);
        } else {
            STUB_printf(g_str_turret_ticks_debug, vars->ticks);
            moby_set_state(moby, TURRET_LANDS, KEEP_BEHAVIOR);
            if (moby->next_seq != ANIM_LAND) {
                anim_start_blended(moby, ANIM_LAND, 0, 3);
            }
        }
        break;
    case TURRET_STATE_6:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, TURRET_COMES_DOWN, KEEP_BEHAVIOR);
            if (moby->next_seq != ANIM_COME_DOWN) {
                anim_start_blended(moby, ANIM_COME_DOWN, 0, 15);
            }
        }
        break;
    case TURRET_COMES_DOWN:
        math_spring_float_to_goal((s32)&moby->rot[1], 0.0f, (s32)&vars->tilt_speed, 0.016666668f, 0.0f, 0.06666667f);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        moby_turn_toward_position(moby, g_hero_state.moby, &vars->yaw_speed, 0.001f, 0.01f, 0.1f);
        ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        goal = ground - 3.0f;
        if (moby->position[2] - ground > 0.05f) {
            math_step_value_toward_target(&moby->position[2], &vars->height_speed, goal, 0.025000002f, 0.16333334f, 0.25f);
        } else {
            moby_set_state(moby, TURRET_LANDS, KEEP_BEHAVIOR);
            if (moby->next_seq != ANIM_LAND) {
                anim_start_blended(moby, ANIM_LAND, 0, 3);
            }
        }
        break;
    case TURRET_LANDS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, TURRET_WALKS, TURRET_BEHAVIOR_ATTACK);
            if (moby->next_seq != ANIM_WALK) {
                anim_start_blended(moby, ANIM_WALK, 0, 15);
            }
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        }
        break;
    case TURRET_FLIES_IN:
        target.q = *(Quadword *)vars->landing;
        target.v[2] -= 3.0f;
        FastVecSub(&delta, &target, moby->position);
        moby->rot[2] = mat_fast_helper_a(delta.v[0], delta.v[1]);
        moby->rot[1] = mat_fast_helper_a(vec_length_xy(&delta), delta.v[2]);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        vec_spring_to_target((s32)moby->position, (s32)&target, (s32)&vars->height_speed, 0.016666668f, 0.0f, 0.33333334f);
        if (fast_vec_dist(moby->position, &target) < 0.4f) {
            if (moby->next_seq != ANIM_COME_DOWN) {
                anim_start_blended(moby, ANIM_COME_DOWN, 0, 10);
            }
            moby_set_state(moby, TURRET_COMES_DOWN, KEEP_BEHAVIOR);
        }
        break;
    case TURRET_WAKES:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, RUN_SPEEDS);
            moby_set_state(moby, TURRET_WALKS, KEEP_BEHAVIOR);
            if (moby->next_seq != ANIM_RUN) {
                anim_start_blended(moby, ANIM_RUN, 0, 15);
            }
        }
        break;
    case TURRET_WALKS:
        if (vec_distance_xy(moby->position, g_hero_state.position) < 2.8f
            && FastDiffRots(moby->rot[2], mat_fast_helper_a(g_hero_state.position[0] - moby->position[0], g_hero_state.position[1] - moby->position[1])) < 0.38397247f /* 22 degrees */) {
            moby_set_state(moby, TURRET_STRIKES, KEEP_BEHAVIOR);
            if (moby->next_seq != ANIM_STRIKE) {
                anim_start_blended(moby, ANIM_STRIKE, 4, 3);
            }
            vars->unk_280 = 0;
        } else if (vec_distance_xy(moby->position, g_hero_state.position) > 2.8f) {
            moby_turn_toward_target_and_step(moby, g_hero_state.position, vars->walk_angle);
        } else {
            moby_step_controller(moby, moby->position, mat_fast_helper_a(g_hero_state.position[0] - moby->position[0], g_hero_state.position[1] - moby->position[1]));
        }
        if (vec_distance_xy(moby->position, g_hero_state.position) > 5.0f && moby->seq == ANIM_WALK) {
            if (moby->next_seq != ANIM_RUN) {
                anim_start_blended(moby, ANIM_RUN, 0, 4);
            }
            moby_set_controller_speed_limits(moby, RUN_SPEEDS);
        }
        break;
    case TURRET_STRIKES:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (g_hero_state.target == moby) {
                moby_set_state(moby, TURRET_AFTER_HIT, KEEP_BEHAVIOR);
                if (moby->next_seq != ANIM_AFTER_HIT) {
                    anim_start_blended(moby, ANIM_AFTER_HIT, 0, 7);
                }
            } else if (vec_distance_xy(moby->position, g_hero_state.position) > 4.0f) {
                moby_set_controller_speed_limits(moby, RUN_SPEEDS);
                moby_set_state(moby, TURRET_WALKS, KEEP_BEHAVIOR);
                if (moby->next_seq != ANIM_RUN) {
                    anim_start_blended(moby, ANIM_RUN, 0, 10);
                }
            } else {
                moby_set_controller_speed_limits(moby, WALK_SPEEDS);
                moby_set_state(moby, TURRET_WALKS, KEEP_BEHAVIOR);
                if (moby->next_seq != ANIM_WALK) {
                    anim_start_blended(moby, ANIM_WALK, 0, 10);
                }
            }
        }
        frame = moby_get_anim_value(moby);
        if (moby->seq == ANIM_STRIKE) {
            if (frame >= 19.0f && frame <= 25.0f) {
                coll_test_hit_at_bone(moby, 0, 0.35f, vars->damage, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(moby, 1, 0.15f, vars->damage, 1, 1.0f, 0, 1, 0);
                coll_test_hit_at_bone(moby, 2, 0.15f, vars->damage, 1, 1.0f, 0, 1, 0);
            }
            if (moby->seq == ANIM_STRIKE && frame >= 17.0f && frame <= 25.0f) {
                gfx_register_world_draw_callback(gfx_draw_trail_ribbon, moby);
                gfx_record_trail_point(moby);
            }
        }
        moby_step_controller(moby, moby->position, mat_fast_helper_a(g_hero_state.position[0] - moby->position[0], g_hero_state.position[1] - moby->position[1]));
        break;
    case TURRET_AFTER_HIT:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, g_hero_state.position) > 4.0f) {
                moby_set_controller_speed_limits(moby, RUN_SPEEDS);
                moby_set_state(moby, TURRET_WALKS, KEEP_BEHAVIOR);
                if (moby->next_seq != ANIM_RUN) {
                    anim_start_blended(moby, ANIM_RUN, 0, 10);
                }
            } else {
                moby_set_controller_speed_limits(moby, WALK_SPEEDS);
                moby_set_state(moby, TURRET_WALKS, KEEP_BEHAVIOR);
                if (moby->next_seq != ANIM_WALK) {
                    anim_start_blended(moby, ANIM_WALK, 0, 10);
                }
            }
        }
        {
            float at = moby_get_anim_value(moby);

            if ((moby->seq == ANIM_AFTER_HIT) && ((at <= 5.0f) || ((at >= 12.0f) && (at <= 15.0f)))) {
                vars->rotors_stand_still = 1;
            } else {
                vars->rotors_stand_still = 0;
            }
        }
        break;
    }
    three_part_turret_update_parts(moby);
    gfx_register_overlay_draw_callback(three_part_turret_draw_effects, moby);
}
