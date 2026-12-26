#include "names.h"
/* func_PAL_L07_003F0090, the PAL copy of func_L00_003D54B0: the same C, with rates per frame scaled by 6/5 (per frame
 * squared by 36/25), tick counts rescaled, and func_002A7820's timers through the 50 Hz scale.
 */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingL07L00EnemyUpdateVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x1FC];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ u8 pad_23C[0x4];
    /* 0x240 */ void *target;
    /* 0x244 */ u8 pad_244[0x14];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x10];
    /* 0x270 */ s16 unk_270;
    /* 0x272 */ u8 pad_272[0x4];
    /* 0x276 */ s16 unk_276;
    /* 0x278 */ u8 pad_278[0xC];
    /* 0x284 */ f32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ u8 pad_28C[0x8];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 pad_29C[0x4];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0x8];
    /* 0x2AC */ void *child;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0x8];
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 sound;
    /* 0x2C4 */ u8 pad_2C4[0xBC];
    /* 0x380 */ f32 unk_380[4];
} FlyingL07L00EnemyUpdateVars;


extern int g_game_l00_mode MACRO_ADDR;
extern SoundVoices g_sound_state;
extern char g_default_vector[] __attribute__((sda));
extern char g_str_flying_enemy_debug[];

extern int robot_init_check_health_pal(char *);
extern void DeleteMoby(void *);
extern int flag_set_second_pending(char *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern float math_fabs(float);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int math_random_int_range(int, int);
extern float vec_distance_xy(void *, void *);
extern void *moby_get_hit(void *, u32, s32);
extern int moby_dispatch_action_by_kind(char *, char *);
extern int PlayMobySound(int, int, char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void robot_spawn_death_debris_pal(void *);
extern void SetDeathBits_pal(char *, int, int);
extern int moby_step_at_own_position_pal(char *);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);
extern float moby_turn_toward_position(char *, char *, char *, float, float, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern void snd_stop_voice(s32);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void STUB_printf(const char *, ...);
extern void euler_rotation_basis(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float fast_vec_dist(void *, void *);
extern float FastDiffRots(float, float);
extern int moby_turn_toward_target_and_step_pal(char *, void *, float);
extern int moby_step_controller_pal(char *, void *, float);
extern void part_spawn_joint_hit_effects_pal(float, char *, void *, int);
extern void gfx_add_draw_callback_third(void (*)(char *), char *);
extern void robot_draw_joint_flash(char *);
extern void robot_update_timers_limbs_pal(char *);
extern void robot_draw_glow_effects(char *);

/* Per-frame update of a flying enemy (PAL: 50 Hz timings). It idles, hovers and chases the player, takes hits, and crashes and explodes when its health runs out. */
void flying_l07_l00_enemy_update_pal(Moby *moby)
{
    float point[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    FlyingL07L00EnemyUpdateVars *vars = moby->pvars;

    if (robot_init_check_health_pal(moby) != 0) {
        DeleteMoby(moby);
        return;
    }

    if (g_game_l00_mode == 2) {
        moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        moby->flags &= ~MOBY_IS_TARGET;
        moby->collision = 0;
        return;
    }

    moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    moby->flags |= MOBY_IS_TARGET;
    moby->collision = moby->pclass->collision;

    switch (moby->behavior) {
    case 0:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (vars->unk_258 == 1 && vars->unk_294 != 0
            && math_fabs(moby->position[2] - vars->unk_238) < 2.0f && g_game_l00_mode != 2) {
            moby_set_state(moby, 0xB, 4);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 3);
            if (vars->unk_288 != -1) {
                moby_set_state(moby, 0xA, 1);
                if (moby->next_seq != 0x1A)
                    anim_start_blended_pal(moby, 0x1A, 0, 3);
            }
        } else if (vars->unk_276 != 0) {
            moby_set_state(moby, 9, 3);
            vars->unk_276 = 0;
            if (vars->unk_270 < 250)
                vars->unk_270 = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        }
        break;
    case 2: {
        char *effect_slot;
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (vars->unk_258 == 1 && vars->unk_294 != 0 && vars->unk_2B0 == 0) {
            moby_set_state(moby, 5, -1);
            if (moby->next_seq != 0x19)
                anim_start_blended_pal(moby, 0x19, 0, 3);
            vars->unk_2B0 = 1;
        } else if (vars->unk_276 != 0 && vars->unk_294 != 0 && vars->unk_2B0 == 0) {
            vars->unk_276 = 0;
            moby_set_state(moby, 5, -1);
            if (moby->next_seq != 0x19)
                anim_start_blended_pal(moby, 0x19, 0, 3);
            vars->unk_2B0 = 1;
        }
        effect_slot = moby_get_hit(vars->child, 0x10000, 0);
        if (effect_slot != 0 && vars->unk_26 <= 0) {
            vars->unk_20 -= *(float *)(effect_slot + 0x2C);
            *(u8 *)(((char *)vars->child) + 0xA8) = 0xFF;
            vars->unk_26 = 0xC;
            if (vars->unk_2B0 == 0) {
                moby_set_state(moby, 5, -1);
                if (moby->next_seq != 0x19)
                    anim_start_blended_pal(moby, 0x19, 0, 3);
                vars->unk_2B0 = 1;
            }
            if (vars->unk_20 <= 0.0f)
                moby_set_state(moby, 0xF, 5);
        }
        qcopy(((char *)vars->child) + 0x10, moby->position);
        break;
    }
    case 3:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if ((vars->unk_258 == 1 || vars->unk_25C == 1) && vars->unk_294 != 0) {
            moby_set_state(moby, 0xB, 4);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 3);
        } else if (vars->unk_270 == 0) {
            moby_set_state(moby, 2, 0);
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 8);
        }
        break;
    case 4:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
        if (vars->unk_258 != 1 && vars->unk_25C != 1) {
            if (moby->state != 5) if (moby->state != 4) {
                moby_set_state(moby, 9, 3);
                if (moby->next_seq != 6)
                    anim_start_blended_pal(moby, 6, 0, 8);
                vars->unk_270 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
            }
        }
        break;
    case 5: {
        int flags = moby_dispatch_action_by_kind(moby, (char *)vars + 0x60);
        int index = vars->sound;
        if (index != -1) {
            VoicePoolRow *slot = VOICE_ROW(index);
            if ((char *)slot->voice.moby == moby && slot->voice.state != VOICE_FREE)
                snd_stop_voice(index);
        }
        vars->sound = -1;
        if ((flags & 1) || vars->unk_20 <= 0.0f) {
            char *child;
            PlayMobySound(0xC, 0, moby);
            child = vars->child;
            if (child != 0 && *(s16 *)(child + 0xAA) == 0xAB7)
                DeleteMoby(child);
            *(VecQuad *)point = 0;
            point[2] = 0.75f;
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            moby->flags &= ~MOBY_IS_TARGET;
            moby->collision = 0;
            matrix_mul_vec3(point, point, moby->rot_rows);
            FastVecAdd(point, point, moby->position);
            SpawnExplosion_pal(point, 0, 5, 5, 5, 0, 0, 0, 0.5f, 20.0f, 1, 0, 0, 0);
            robot_spawn_death_debris_pal(moby);
            SetDeathBits_pal(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if (flags & 2) {
            if (vars->unk_258 == 1 || vars->unk_25C == 1) {
                moby_set_state(moby, 0xC, 4);
                if (moby->next_seq != 0x1C)
                    anim_start_blended_pal(moby, 0x1C, 0, 8);
            } else {
                moby_set_state(moby, 9, 3);
                if (moby->next_seq != 6)
                    anim_start_blended_pal(moby, 6, 0, 8);
                vars->unk_270 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case 1:
        if (vars->unk_2BC == 0)
            moby_step_at_own_position_pal(moby);
        break;
    case 3:
        moby_scale_owner_words_by_angles(moby, (char *)vars + 0x2A4, (char *)vars + 0x2A8, 0.06981318f, 0.062831864f, 0.015707966f);
        break;
    case 5: {
        VoicePoolRow *slot = VOICE_ROW(vars->sound);
        float height;
        float moby_y;
        vars->unk_2A0 += 1;
        if ((char *)slot->voice.moby != moby || slot->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0xD, 4, moby);
        moby_turn_toward_position(moby, vars->target, (char *)vars + 0x28C, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&moby->rot[1], 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        math_spring_float_to_goal(moby->rot, 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        moby_y = moby->position[2];
        if (moby_y - height > 0.05f) {
            moby->position[2] = moby_y - height * 0.00025f;
        } else {
            int index = vars->sound;
            if (index != -1) {
                VoicePoolRow *other = VOICE_ROW(index);
                if ((char *)other->voice.moby == moby && other->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
            moby_set_state(moby, 8, -1);
            if (moby->next_seq != 0xE)
                anim_start_blended_pal(moby, 0xE, 0, 2);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 4, -1);
            if (moby->next_seq != 0x1A)
                anim_start_blended_pal(moby, 0x1A, 0, 0xC);
        }
        break;
    }
    case 4: {
        float height;
        float above;
        vars->unk_2A0 += 1;
        moby_turn_toward_position(moby, vars->target, (char *)vars + 0x28C, 0.001f, 0.01f, 0.1f);
        math_spring_float_to_goal(&moby->rot[1], 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        math_spring_float_to_goal(moby->rot, 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        above = moby->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&moby->position[2], (char *)vars + 0x280, height, 0.020000001f, 0.19600002f, 0.20000002f);
        } else {
            int index;
            char *child;
            STUB_printf(g_str_flying_enemy_debug, vars->unk_2A0);
            index = vars->sound;
            if (index != -1) {
                VoicePoolRow *slot = VOICE_ROW(index);
                if ((char *)slot->voice.moby == moby && slot->voice.state != VOICE_FREE)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
            moby_set_state(moby, 8, -1);
            if (moby->next_seq != 0xE)
                anim_start_blended_pal(moby, 0xE, 0, 2);
            moby->collision = moby->pclass->collision;
            child = vars->child;
            if (*(s16 *)(child + 0xAA) == 0xAB7)
                DeleteMoby(child);
            vars->unk_30 = 0.5f;
            moby->flags |= MOBY_IS_TARGET;
        }
        break;
    }
    case 6:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 7, -1);
            if (moby->next_seq != 0xD)
                anim_start_blended_pal(moby, 0xD, 0, 0xC);
        }
        break;
    case 7: {
        float height;
        float above;
        math_spring_float_to_goal(&moby->rot[1], 0.0f, (char *)vars + 0x290, 0.020000001f, 0.0f, 0.080000006f);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        moby_turn_toward_position(moby, vars->target, (char *)vars + 0x28C, 0.001f, 0.01f, 0.1f);
        height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        above = moby->position[2] - height;
        height -= 3.0f;
        if (above > 0.05f) {
            math_step_value_toward_target(&moby->position[2], (char *)vars + 0x280, height, 0.030000001f, 0.19600002f, 0.3f);
        } else {
            moby_set_state(moby, 8, -1);
            if (moby->next_seq != 0xE)
                anim_start_blended_pal(moby, 0xE, 0, 2);
        }
        break;
    }
    case 8:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, 0xC, 4);
            if (moby->next_seq != 0x1C)
                anim_start_blended_pal(moby, 0x1C, 0, 0xC);
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        }
        break;
    case 10:
        qcopy(point, vars->unk_380);
        point[2] -= 3.0f;
        FastVecSub(delta, point, moby->position);
        moby->rot[2] = fast_arc_tan(delta[0], delta[1]);
        moby->rot[1] = fast_arc_tan(vec_length_xy(delta), delta[2]);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        vec_spring_to_target(moby->position, point, (char *)vars + 0x280, 0.020000001f, 0.0f, 0.40000004f);
        if (fast_vec_dist(moby->position, point) < 0.4f) {
            if (moby->next_seq != 0xD)
                anim_start_blended_pal(moby, 0xD, 0, 8);
            moby_set_state(moby, 7, -1);
        }
        break;
    case 11:
        moby_step_at_own_position_pal(moby);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, 0.0016000001f, 0.040000003f, 0.0016755164f, 0.12566373f);
            moby_set_state(moby, 0xC, -1);
            if (moby->next_seq != 0x1C)
                anim_start_blended_pal(moby, 0x1C, 0, 0xC);
        }
        break;
    case 12:
        moby_set_controller_speed_limits(moby, 0.0016000001f, 0.040000003f, 0.0016755164f, 0.12566373f);
        if (vec_distance_xy(moby->position, ((char *)vars->target) + 0x10) < 2.8f
            && FastDiffRots(moby->rot[2],
                             fast_arc_tan(vars->unk_230 - moby->position[0],
                                           vars->unk_234 - moby->position[1])) < 0.38397247f) {
        } else if (vec_distance_xy(moby->position, ((char *)vars->target) + 0x10) > 2.8f) {
            moby_turn_toward_target_and_step_pal(moby, &vars->unk_230, vars->unk_284);
        } else {
            char *target = vars->target;
            moby_step_controller_pal(moby, moby->position,
                          fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                                        *(float *)(target + 0x14) - moby->position[1]));
        }
        if (moby->seq == 0x1C)
            part_spawn_joint_hit_effects_pal(vars->unk_298, moby, g_default_vector, 4);
        break;
    case 13: {
        char *target;
        if (moby->seq == 0xF)
            gfx_add_draw_callback_third(robot_draw_joint_flash, moby);
        target = vars->target;
        moby_step_controller_pal(moby, moby->position,
                      fast_arc_tan(*(float *)(target + 0x10) - moby->position[0],
                                    *(float *)(target + 0x14) - moby->position[1]));
        break;
    }
    case 14:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, ((char *)vars->target) + 0x10) > 4.0f) {
                moby_set_controller_speed_limits(moby, 0.0064000003f, 0.16000001f, 0.0016755164f, 0.12566373f);
                moby_set_state(moby, 0xC, -1);
                if (moby->next_seq != 0x1C)
                    anim_start_blended_pal(moby, 0x1C, 0, 8);
            } else {
                moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                moby_set_state(moby, 0xC, -1);
                if (moby->next_seq != 7)
                    anim_start_blended_pal(moby, 7, 0, 8);
            }
        }
        break;
    }
    robot_update_timers_limbs_pal(moby);
    gfx_add_draw_callback_third(robot_draw_glow_effects, moby);
}
