#include "common.h"
#include "structs/cuboid.h"
#include "pal_units.h"
#include "pvars/lift_arm.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern s32 func_2AF870(u8 *);
extern u8 g_str_rising_platform_sound[];
extern s32 g_current_map_index __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern f32 math_approach_target_with_direction_mode(void *, void *, f32, f32, f32, f32, s32);
extern s32 func_2AF870(u8 *);
extern u8 g_str_rising_platform_sound[];

/* Lift arm that tilts down: turns toward -45 degrees when the hero is near, or -90 when the hero stands on it, then pushes itself away and back. */
void lift_arm_tilt_down_update_pal(Moby *moby) {
    LiftArmVars *vars = moby->pvars;
    f32 step[4];

    if (vars->unk_00 != 0) {
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f) {
            if (moby->state == 0) {
                moby->state = 1;
            }
        }
    } else if (vars->unk_08 != 0) {
        if (fast_vec_dist(moby->position, g_hero.motion.pos) < 8.0f) {
            if (moby->state == 0) {
                if (g_hero.magnet_mode == 1) {
                    moby->state = 2;
                }
            }
        }
    } else {
        if (moby->state == 0) {
            moby->collision = 0;
            moby->state = 3;
        }
    }

    if (moby->state == 1) {
        math_approach_target_with_direction_mode(&moby->rot[2], &vars->turn_velocity, -DEG(45), PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG_PER_SEC(6)), 0.04188791f, 0);
    }
    if (moby->state == 2) {
        math_approach_target_with_direction_mode(&moby->rot[2], &vars->turn_velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG_PER_SEC(6)), 0.04188791f, 0);
    }
    if (moby->state == 4) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], -PAL_SPEED(PER_SEC(10)));
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state_time = 0;
            moby->state = 5;
        }
    }
    if (moby->state == 5) {
        u32 ticks = moby->state_time + 1;

        moby->state_time = ticks;
        if ((u16)ticks >= 31) {
            moby->state_time = 0;
            moby->state = 6;
        }
    }
    if (moby->state == 6) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(step, moby->rot_rows[1], PAL_SPEED(PER_SEC(10)));
        FastVecAdd(moby->position, moby->position, step);
        if (moby->state_time >= 11) {
            moby->state = 0;
        }
    }
}
