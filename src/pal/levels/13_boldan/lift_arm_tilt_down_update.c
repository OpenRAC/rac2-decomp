#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LiftArmTiltDownUpdateVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} LiftArmTiltDownUpdateVars;

extern f32 func_2F9748(f32, f32);
extern s32 func_32A4D0(u8 *, s32);
extern void func_31A718(u8 *);
extern void func_3248E0(u8 *, s32, s32);
extern s32 func_2AF870(u8 *);
extern f32 g_hero_l13_height_limit __attribute__((sda));
extern u32 g_object_table_base[] __attribute__((sda));
extern u8 g_str_rising_platform_sound[];
extern u8 g_moby_group_flags[];
extern s32 g_current_map_index __attribute__((sda));
extern u8 *g_moby_slot_table __attribute__((sda));
extern u8 *D_L13_001B291C_2;
extern int g_current_map_index __attribute__((sda));
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_vec_dist(void *, void *);
extern f32 math_approach_target_with_direction_mode(void *, void *, f32, f32, f32, f32, s32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern SoundVoices g_sound_state;
extern u8 g_str_linked_door_msg_a[];
extern u8 g_str_linked_door_msg_b[];
extern u16 *g_door_list_table[];
extern s32 g_level_l13_progress_stage __attribute__((sda));
extern s32 IsPointInCuboid(u8 *, s32);
extern s32 flag_set_first_pending(u8 *);
extern s32 snd_start_in_slot(s32, s32, u8 *);
extern s32 fast_dec_word_timer(u8 *);
extern s32 IsPointInCuboid(u8 *, s32);
extern u8 g_game_flag_table[];
extern s32 func_2AF870(u8 *);
extern u8 g_str_rising_platform_sound[];

/* Lift arm that tilts down: turns toward -45 degrees when the hero is near, or -90 when the hero stands on it, then pushes itself away and back. */
void lift_arm_tilt_down_update_pal(Moby *moby) {
    LiftArmTiltDownUpdateVars *vars = moby->pvars;
    f32 vec[4];

    if (*(s32 *)vars != 0) {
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
        math_approach_target_with_direction_mode(&moby->rot[2], (u8 *)vars + 4, -0.78539824f, 0.0025132746f, 0.0025132746f, 0.04188791f, 0);
    }
    if (moby->state == 2) {
        math_approach_target_with_direction_mode(&moby->rot[2], (u8 *)vars + 4, -1.5707965f, 0.0025132746f, 0.0025132746f, 0.04188791f, 0);
    }
    if (moby->state == 4) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(vec, moby->rot_rows[1], -0.20000002f);
        FastVecAdd(moby->position, moby->position, vec);
        if (moby->state_time >= 11) {
            moby->state_time = 0;
            moby->state = 5;
        }
    }
    if (moby->state == 5) {
        u32 count = moby->state_time + 1;

        moby->state_time = count;
        if ((u16)count >= 31) {
            moby->state_time = 0;
            moby->state = 6;
        }
    }
    if (moby->state == 6) {
        moby->state_time = moby->state_time + 1;
        vec_scale_to_length(vec, moby->rot_rows[1], 0.20000002f);
        FastVecAdd(moby->position, moby->position, vec);
        if (moby->state_time >= 11) {
            moby->state = 0;
        }
    }
}



