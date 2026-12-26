#include "names.h"
/* func_PAL_L16_00408420, the PAL copy of func_L16_00403900: the same C at 50 Hz, with the random
 * timers and frame counts scaled by 5/6, the blend ticks 10 > 8, and the per-frame rates raised. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakAimingAndDebrisUpdateVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x234];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s16 unk_25C;
    /* 0x25E */ s16 timer;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 pad_268[0xC];
    /* 0x274 */ void *unk_274;
    /* 0x278 */ u8 pad_278[0x10];
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ u8 pad_290[0x4];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 pad_2A0[0x8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 pad_2B0[0x4];
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
} SnivelakAimingAndDebrisUpdateVars;

/* Interfaces as the call sites load them; ignored results stay unqualified.
 * Retail's call to func_PAL_L16_004099C0 loads a1, f12 and f13 although the callee
 * never reads them, so this caller declares the arguments it really passes. */
extern int snivelak_boss_update_pal(void *), flag_set_second_pending(void *);
extern int math_random_int_range(int, int), FastDecTimer(short *);
extern void anim_start_blended_pal(void *, int, int, int), moby_set_state(void *, int, int);
extern void SetDeathBits_pal(void *, int, int), vec_random_direction(void *, float, float);
extern float math_fabs(float), math_random_signed_float_range(float, float), math_random_float_range(float, float);
extern void FastVecAdd(void *, void *, void *), FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern u8 *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, u8, float, float);
extern void moby_fade_out_update_pal(void *), hero_copy_field_to_moby(void *), DeleteMoby(void *);
extern int PlayMobySound(int, int, void *);
extern void *part_create_flash_pal(void *, int, int, int, int, int, int, int, float, int, int);
extern int moby_start_effect_from_entry(int, float), path_check_entry_for_moby_pal(char *, int);
extern int path_follow_points_pal(void *, void *, float, float);
extern float fast_arc_tan(float, float), vec_distance_xy(void *, void *), FastDiffRots(float, float);
extern float math_approach_target_with_direction_mode(float *, float *, float, float, float, float, int);
extern int math_is_value_within_step_pal(void *, float);
extern void *snivelak_spawn_aimed_shot_pal(void *, void *, void *, int, float);
extern int CollLine(void *, void *, int, void *, void *);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern void boss_turret_update_pal(void *);
extern float g_particle_template[4] __attribute__((sda));
extern u8 *g_aim_target_moby NOT_SDA;
/* Partial view shared with the matched sibling death/debris update. */
extern struct {
    u8 pad000[0x160];
    float strength;
    u8 pad164[4];
    int duration, timer;
    u8 pad170[0x10];
    float damping;
    u8 pad184[4];
    int lifetime;
} D_L16_001B99C0;

/* Both destruction exits are written out. Sched2 still sees func_0029F338 in
 * the debris block, and its extra dependence decides that block's order; jump2
 * then merges the exits, so the early-out branches into the debris tail. */
void snivelak_aiming_and_debris_update_pal(Moby *moby)
{
    SnivelakAimingAndDebrisUpdateVars *state = moby->pvars;
    float position[4] __attribute__((aligned(16)));
    float aim[4] __attribute__((aligned(16)));
    u8 *child;
    int i, attack;
    float angle, pitch;
    float *pitch_field_3, *pitch_field_6, *pitch_field_7, *pitch_field_5;
    if (snivelak_boss_update_pal(moby)) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending(moby)) state->timer = ((s32)(math_random_int_range(0, 30)) * 5 + 2) / 6;
        if (state->unk_260 == 1) {
            if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 8);
            moby_set_state(moby, 5, 2);
            if (state->unk_288 || state->unk_2AC) {
                if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
                moby_set_state(moby, 4, 2);
            }
            if (state->unk_294 != -1) {
                moby_set_state(moby, 3, 2);
                if (!state->unk_2A8 || state->unk_2AC)
                    if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
            }
        } else if (state->unk_264 && FastDecTimer((short *)&state->timer)) {
            moby_set_state(moby, 2, 1);
            state->unk_264 = 0;
            if (state->unk_258 < 250)
                state->unk_258 = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (state->unk_260 == 1 || state->unk_2B4 == 1)
            moby_set_state(moby, 5, 2);
        break;
    case 2:
        if (state->unk_260 == 1) break;
        if (state->unk_2B4 != 1 && moby->state != 4 && moby->state != 3) {
            moby_set_state(moby, 1, 0);
            if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
            state->unk_258 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        }
        break;
    case 3:
        if (state->unk_20 <= 0.0f) {
            SetDeathBits_pal(moby, 0, 3);
            for (i = 0; i < 5; i++) {
                vec_random_direction(position, 0.16000001f, 0.24000001f);
                position[2] = math_fabs(position[2]);
                position[2] *= 2.5f;
                FastVecAdd(position, position, g_particle_template);
                child = cam_moby_create_pal(moby, 1, moby->oclass, i,
                    moby->position, moby->rot, position, 255, 30.0f, 15.0f);
                *(void (**)(void *))(child + 0x64) = moby_fade_out_update_pal;
            }
            PlayMobySound(0, 0, moby);
            part_create_flash_pal(moby->position, 0, 15, 10, 10, 10, 15, 1, 2.0f, 1, 1);
            part_create_flash_pal(moby->position, 0, 15, 10, 10, 10, 15, 1, 1.0f, 1, 1);
            g_camera_l16_state.damping = 0.1f;
            g_camera_l16_state.lifetime = 75;
            g_camera_l16_state.strength = 0.2f;
            g_camera_l16_state.duration = 50;
            g_camera_l16_state.timer = 0;
            DeleteMoby(state->unk_274);
            position[0] = math_random_signed_float_range(0.5f, 4.0f) * 0.020000001f;
            position[1] = math_random_signed_float_range(0.0f, 4.0f) * 0.020000001f;
            position[2] = math_random_float_range(7.0f, 9.0f) * 0.020000001f;
            position[2] = math_fabs(position[2]);
            position[2] += position[2];
            FastVecAdd(position, position, g_particle_template);
            child = cam_moby_create_pal(moby, 3, 0xecb, 0, moby->position,
                moby->rot, position, 255, 180.0f, 25.0f);
            hero_copy_field_to_moby(child);
            DeleteMoby(moby);
            return;
        }
        if (!(moby->anim_flags & MOBY_ANIM_ENDED)) break;
        state->unk_2B8 = 0;
        state->unk_25C = 0;
        if (state->unk_260 == 1) {
            if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 8);
            moby_set_state(moby, 5, 2);
            if (state->unk_298 != -1) moby_set_state(moby, 6, -1);
        } else {
            moby_set_state(moby, 2, 1);
            if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
            state->unk_258 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        }
        if (state->unk_2AC) {
            moby_set_state(moby, 4, 2);
            if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
        }
        break;
    }
    attack = moby->state;
    switch (attack) {
    case 1:
    case 2:
        break;
    case 3:
        if (!state->unk_2AC)
            moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]));
        if (path_follow_points_pal(moby, moby->position, 0.0f, 0.0f)) {
            if (state->unk_298 != -1) {
                moby_set_state(moby, 6, -1);
                if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 8);
            } else {
                moby_set_state(moby, 5, -1);
                if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 8);
            }
            if (state->unk_288 || state->unk_2AC) {
                if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
                moby_set_state(moby, 4, 2);
                state->unk_28C = moby->position[2] + 260.0f;
            }
        }
        if (!state->unk_2AC) {
            pitch_field_3 = &moby->rot[1];
            pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
                g_hero.moby->position[2] - moby->position[2]);
            math_approach_target_with_direction_mode(pitch_field_3, (float *)((u8 *)state + 0x270),
                -pitch, 0.005026549f, 0.005026549f, 0.25132746f, 0);
        }
        if (!math_is_value_within_step_pal(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        break;
    case 6:
        moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        if (path_check_entry_for_moby_pal((char *)moby, state->unk_298) &&
            state->unk_29C != -1) moby_set_state(moby, 7, -1);
        pitch_field_6 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitch_field_6, (float *)((u8 *)state + 0x270),
            -pitch, 0.005026549f, 0.005026549f, 0.25132746f, 0);
        if (!math_is_value_within_step_pal(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        if (!CollLine(position, (g_hero.motion.body_center), 0, moby, 0)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        }
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        if (!CollLine(position, (g_hero.motion.body_center), 0, moby, 0)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        }
        break;
    case 7:
        moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        if (path_check_entry_for_moby_pal((char *)moby, state->unk_29C) &&
            state->unk_298 != -1) moby_set_state(moby, 6, -1);
        pitch_field_7 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitch_field_7, (float *)((u8 *)state + 0x270),
            -pitch, 0.005026549f, 0.005026549f, 0.25132746f, 0);
        if (!math_is_value_within_step_pal(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        if (!CollLine(position, (g_hero.motion.body_center), 0, moby, 0)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        }
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        if (!CollLine(position, (g_hero.motion.body_center), 0, moby, 0)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        }
        break;
    case 4:
        math_step_value_toward_target(&moby->position[2], (float *)((u8 *)state + 0x290),
            state->unk_28C, 0.018000001f, 0.004f, 0.080000006f);
        if (!(state->unk_28C - moby->position[2] < 0.3f) ||
            state->unk_2AC) break;
        if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 8);
        moby_set_state(moby, 5, -1);
        if (state->unk_298 != -1) moby_set_state(moby, 6, -1);
        break;
    case 5:
        moby_start_effect_from_entry((int)moby, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]));
        pitch_field_5 = &moby->rot[1];
        pitch = fast_arc_tan(vec_distance_xy(moby->position, g_hero.moby->position),
            g_hero.moby->position[2] - moby->position[2]);
        math_approach_target_with_direction_mode(pitch_field_5, (float *)((u8 *)state + 0x270),
            -pitch, 0.005026549f, 0.005026549f, 0.25132746f, 0);
        if (!math_is_value_within_step_pal(moby, 1.5f)) break;
        angle = fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
            g_hero.motion.pos[1] - moby->position[1]);
        if (!(FastDiffRots(moby->rot[2], angle) < 1.5707965f)) break;
        moby_transform_joint_to_world((char *)moby, 2, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        if (!CollLine(position, (g_hero.motion.body_center), 0, moby, 0)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        }
        moby_transform_joint_to_world((char *)moby, 3, (char *)position);
        FastVecSub(aim, (g_hero.motion.body_center), position);
        vec_scale_to_length(aim, aim, 1.0000001f);
        if (!CollLine(position, (g_hero.motion.body_center), 0, moby, 0)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        } else if (g_aim_target_moby && (g_aim_target_moby == g_hero.moby ||
                   *(short *)(g_aim_target_moby + 0xaa) != 0xebb)) {
            snivelak_spawn_aimed_shot_pal(moby, aim, position, 0, (float)((u8 *)state)[0x34]);
        }
        break;
    }
    if ((unsigned int)moby->state - 6 < 2) {
        if (moby->seq == 3) {
            if (++state->unk_2B8 > 200) {
                if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 8);
                state->unk_2B8 = 0;
            }
        } else if (!moby->seq && ++state->unk_25C > 50) {
            if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 8);
            state->unk_25C = 0;
        }
    }
    boss_turret_update_pal(moby);
}
