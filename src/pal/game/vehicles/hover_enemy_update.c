#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HoverEnemy2Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 pad_1C[0x2C];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1F];
    /* 0x68 */ u8 unk_68;
    /* 0x69 */ u8 pad_69[0x1];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x25];
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 pad_91[0x4];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 pad_96[0x6];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x4];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ u8 pad_B8[0x4];
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x4];
    /* 0xC8 */ s32 unk_C8;
    /* 0xCC */ u8 pad_CC[0xC];
    /* 0xD8 */ f32 unk_D8;
    /* 0xDC */ f32 unk_DC;
    /* 0xE0 */ u8 pad_E0[0x1C];
    /* 0xFC */ s32 unk_FC;
    /* 0x100 */ u8 pad_100[0x30];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ u8 pad_144[0x18];
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 pad_164[0x4];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 pad_16C[0xB4];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ u8 pad_234[0x8];
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ u8 unk_250;
    /* 0x251 */ u8 unk_251;
    /* 0x252 */ u8 unk_252;
    /* 0x253 */ u8 pad_253[0x1D];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 pad_274[0x18];
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ f32 unk_290;
    /* 0x294 */ f32 unk_294;
    /* 0x298 */ u8 pad_298[0x24];
    /* 0x2BC */ f32 unk_2BC;
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 pad_2D0[0x8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0xC];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 pad_2EC[0x4];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ u8 pad_310[0x30];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ u8 pad_350[0x20];
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ u8 pad_374[0x8];
    /* 0x37C */ s32 unk_37C;
} HoverEnemy2Vars;

extern int g_spark_slot_pool MACRO_ADDR;
extern int FloatToInt(float), math_random_int_range(int, int);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_set_state(void *, int, int), anim_start_blended_pal(void *, int, int, int);
extern float g_coll_ground_height;
extern SoundVoices g_sound_state;
extern char g_default_effect_vector[16] MACRO_ADDR;
extern u8 *g_moby_pool_start MACRO_ADDR;

extern char g_str_hover_enemy_debug[];
extern void STUB_printf(const char *, ...);
extern void gfx_register_overlay_draw_callback(void (*)(char *), char *);
extern int fast_dec_word_timer(void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void DeleteMoby(void *);
extern float moby_get_anim_value(void *);
extern void SetDeathBits_pal(void *, int, int);
extern int math_random_int_below(int);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern int IsPointInCuboid(void *, int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern int math_is_value_within_step_pal(void *, float);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, int, float, float, float);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void hover_enemy_update_body_group_pal(char *);
extern void hover_enemy_draw_effects(char *);
extern void hover_enemy_tick_timers(char *);
extern int group_claim_lead_token(char *);
extern int group_pass_lead_token(char *);
extern int group_is_moby_member(unsigned char *);
extern int moby_is_target_outside_turn_limit(char *, float);
extern void moby_turn_toward_target(char *);
extern void *part_spawn_spinning_effect_moby_pal(char *, void *, void *, int, int, float);
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern char *g_path_table[];
extern int flag_set_second_pending(char *);
extern int moby_dispatch_action_by_kind_pal(char *, char *);

/* func_PAL_003198A4, the PAL copy of func_00318340: the same C, with the 50 Hz values and scales. */
void hover_enemy_update_pal(Moby *obj)
{
    f32 muzzle_pos[4] __attribute__((aligned(16)));
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 aim_dir[4] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    HoverEnemyVars *pv = obj->pvars;
    char *tgt13, *tgt10, *tgt16;
    f32 *pos;
    s32 *path;
    int id;
    int mode0, mode2, flags, state_now;
    float h13, h12, floor12, y12, diff12, h5, diff5, dist10, dot, dist11, dist16, sx, sy, sz;

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return;
    switch (obj->behavior) {
    case HOVER_ENEMY_IS_CALM:
        if (pv->waits_for_wake != 0 && flag_is_third_pending_set(obj) == 0)
            break;
        if (flag_set_second_pending(obj) != 0)
            moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        mode0 = pv->aim.found;
        if (mode0 == 1 && pv->is_alert != 0) {
            if (fast_dec_word_timer((u8 *)pv + 0x2D0) != 0) {
                moby_set_state(obj, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
                if (obj->next_seq != mode0)
                    anim_start_blended_pal(obj, 1, 0, 3);
            }
        } else if (pv->sees_target != 0) {
            moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            pv->sees_target = 0;
            if (pv->walk_timer < 250)
                pv->walk_timer = ((s32)(math_random_int_range(0x1E0, 0x258)) * 5 + 2) / 6;
        }
        break;
    case HOVER_ENEMY_IS_ALERT:
        if (flag_set_second_pending(obj) != 0) {
            moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
            obj->anim_speed = 1.0f;
        }
        mode2 = pv->aim.found;
        if (mode2 == 1 && pv->is_alert != 0) {
            moby_set_state(obj, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
            if (obj->next_seq != mode2)
                anim_start_blended_pal(obj, 1, 0, 3);
        } else if (pv->walk_timer == 0) {
            moby_set_state(obj, HOVER_ENEMY_STANDS, HOVER_ENEMY_IS_CALM);
            if (obj->next_seq != 2)
                anim_start_blended_pal(obj, 2, 0, 8);
        }
        break;
    case HOVER_ENEMY_WAITS_HIGH:
        if (flag_set_second_pending(obj) != 0)
            moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        if (pv->aim.found == 1 && pv->is_alert != 0) {
            if (fast_dec_word_timer(&pv->alert_delay) == 0)
                break;
        } else {
            if (pv->sees_target == 0 || pv->is_alert == 0)
                break;
            pv->sees_target = 0;
        }
        moby_set_state(obj, HOVER_ENEMY_DROPS, HOVER_ENEMY_FIGHTS);
        if (obj->next_seq != 0x19)
            anim_start_blended_pal(obj, 0x19, 0, 3);
        break;
    case HOVER_ENEMY_FIGHTS:
        if (flag_set_second_pending(obj) != 0) {
            moby_set_controller_speed_limits(obj, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            obj->anim_speed = 1.0f;
        }
        if (pv->aim.found != 1 && obj->state != HOVER_ENEMY_DROPS && obj->state != HOVER_ENEMY_COMES_DOWN && obj->state != HOVER_ENEMY_FLIES_IN) {
            moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            if (obj->next_seq != 6)
                anim_start_blended_pal(obj, 6, 0, 8);
            pv->walk_timer = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            if (pv->keeps_aiming != 0) {
                moby_set_state(obj, HOVER_ENEMY_AIMS, HOVER_ENEMY_WAITS_HIGH);
                if (obj->next_seq != 0xB)
                    anim_start_blended_pal(obj, 0xB, 0, 0x11);
            }
        }
        break;
    case HOVER_ENEMY_IS_HIT:
        if (flag_set_first_pending(obj) != 0)
            pv->info.hit_timer = 0x32;
        flags = moby_dispatch_action_by_kind_pal(obj, &pv->reaction);
        if ((flags & 1) || pv->info.health <= 0.0f) {
            part_spawn_explosion_with_sparks_pal(obj, obj->position, -1, 1.0f, 13.0f);
            SetDeathBits_pal(obj, 0, 3);
            DeleteMoby(obj);
            return;
        }
        if (flags & 2) {
            if (pv->aim.found == 1) {
                moby_set_state(obj, HOVER_ENEMY_TURNS, HOVER_ENEMY_FIGHTS);
                if (obj->next_seq != 7)
                    anim_start_blended_pal(obj, 7, 0, 5);
            } else {
                moby_set_state(obj, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
                if (obj->next_seq != 6)
                    anim_start_blended_pal(obj, 6, 0, 8);
                pv->walk_timer = ((s32)(math_random_int_range(0x244, 0x258)) * 5 + 2) / 6;
            }
            if (pv->is_alert != 1)
                pv->is_alert = 1;
        }
        break;
    }

    switch (obj->state) {
    case HOVER_ENEMY_STANDS:
        break;
    case HOVER_ENEMY_TURNS:
        if (moby_is_target_outside_turn_limit(obj, 10.0f) != 0) {
            moby_turn_toward_target(obj);
        } else {
            moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
            if (obj->next_seq != 0x1E)
                anim_start_blended_pal(obj, 0x1E, 0, 5);
        }
        break;
    case HOVER_ENEMY_AIMS:
        moby_scale_owner_words_by_angles(0.06981318f, 0.062831864f, obj, &pv->aim_pitch, 0.015707966f, &pv->aim_yaw);
        break;
    case HOVER_ENEMY_DROPS:
        tgt13 = pv->aim.moby;
        pv->air_frames += 1;
        if (tgt13 != 0) {
            moby_turn_toward_position(obj, tgt13, &pv->turn_velocity, 0.001f, 0.01f, 0.1f);
            math_spring_float_to_goal(&obj->rot[1], 0.0f, &pv->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            math_spring_float_to_goal(obj->rot, 0.0f, &pv->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            h13 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
            if (obj->position[2] - h13 > 0.05f) {
                obj->position[2] -= h13 * 0.00025f;
            } else {
                moby_set_state(obj, HOVER_ENEMY_LANDS, -1);
                if (obj->next_seq != 0xE)
                    anim_start_blended_pal(obj, 0xE, 0, 2);
            }
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(obj, HOVER_ENEMY_COMES_DOWN, -1);
                if (obj->next_seq != 0x1A)
                    anim_start_blended_pal(obj, 0x1A, 0, 0xC);
            }
        }
        break;
    case HOVER_ENEMY_COMES_DOWN:
        pv->air_frames += 1;
        moby_turn_toward_target(obj);
        h12 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        y12 = obj->position[2];
        floor12 = pv->fight_height;
        diff12 = y12 - h12;
        h12 -= 3.0f;
        if (floor12 != -1.0f && y12 <= floor12) {
            if (group_is_moby_member(obj) == 0) {
                moby_set_state(obj, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
                if (obj->next_seq != 0x1D)
                    anim_start_blended_pal(obj, 0x1D, 0, 2);
            } else {
                pv->volleys = 0;
                group_claim_lead_token(obj);
                moby_set_state(obj, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
            }
        } else if (diff12 > 0.05f) {
            math_step_value_toward_target(&obj->position[2], &pv->height_velocity, h12, 0.020000001f, 0.19600002f, 0.20000002f);
        } else {
            STUB_printf(g_str_hover_enemy_debug, pv->air_frames);
            moby_set_state(obj, HOVER_ENEMY_LANDS, -1);
            if (obj->next_seq != 0xE)
                anim_start_blended_pal(obj, 0xE, 0, 2);
        }
        break;
    case HOVER_ENEMY_MOVES_UP_OR_DOWN:
        if (flag_set_first_pending(obj) != 0) {
            *(VecQuad *)pv->hover_place = *(VecQuad *)obj->position;
            if (pv->takes_turns != 0)
                pv->hover_place[2] = pv->fight_height + math_random_float_range(4.0f, 7.0f);
            else
                pv->hover_place[2] = pv->fight_height + math_random_float_range(-3.0f, 3.0f);
        }
        if (fast_vec_dist(obj->position, pv->hover_place) < 0.05f) {
            pv->volleys = 0;
            moby_set_state(obj, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
        }
        pv->air_frames += 1;
        moby_turn_toward_target(obj);
        math_step_value_toward_target(&obj->position[2], &pv->height_velocity, pv->hover_place[2], 0.0050000004f, 0.0050000004f, 0.20000002f);
        break;
    case HOVER_ENEMY_STARTS_FALL:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, HOVER_ENEMY_FALLS, -1);
            if (obj->next_seq != 0xD)
                anim_start_blended_pal(obj, 0xD, 0, 0xC);
        }
        break;
    case HOVER_ENEMY_FALLS:
        if (pv->aim.moby != 0) {
            math_spring_float_to_goal(&obj->rot[1], 0.0f, &pv->tilt_velocity, 0.020000001f, 0.0f, 0.080000006f);
            euler_rotation_basis(obj->rot_rows, obj->rot);
            moby_turn_toward_position(obj, pv->aim.moby, &pv->turn_velocity, 0.001f, 0.01f, 0.1f);
            h5 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
            diff5 = obj->position[2] - h5;
            h5 -= 3.0f;
            if (diff5 > 0.05f) {
                math_step_value_toward_target(&obj->position[2], &pv->height_velocity, h5, 0.030000001f, 0.19600002f, 0.3f);
            } else {
                moby_set_state(obj, HOVER_ENEMY_LANDS, -1);
                if (obj->next_seq != 0xE)
                    anim_start_blended_pal(obj, 0xE, 0, 2);
            }
        }
        break;
    case HOVER_ENEMY_LANDS:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(obj, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
            if (obj->next_seq != 0x1E)
                anim_start_blended_pal(obj, 0x1E, 0, 5);
            obj->position[2] = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        }
        break;
    case HOVER_ENEMY_NOTICES:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(obj, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
            moby_set_state(obj, HOVER_ENEMY_TURNS, -1);
            if (obj->next_seq != 7)
                anim_start_blended_pal(obj, 7, 0, 5);
        }
        break;
    case HOVER_ENEMY_SHOOTS:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            if (moby_is_target_outside_turn_limit(obj, 10.0f) != 0) {
                moby_set_state(obj, HOVER_ENEMY_TURNS, -1);
                if (obj->next_seq != 7)
                    anim_start_blended_pal(obj, 7, 0, 5);
            } else if (g_hero.damage_source_moby == (u8 *)obj || math_random_int_below(6) == 1) {
                moby_set_state(obj, HOVER_ENEMY_CLAWS, -1);
                if (obj->next_seq != 0x10)
                    anim_start_blended_pal(obj, 0x10, 0, 6);
            }
        }
        dist10 = moby_get_anim_value(obj);
        if (math_is_value_within_step_pal(obj, 17.0f) != 0) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            tgt10 = pv->aim.moby;
            if (tgt10 == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                pos = target_pos;
            } else {
                if (tgt10 == 0)
                    break;
                qcopy(target_pos, tgt10 + 0x10);
                pos = target_pos;
                target_pos[2] += *(f32 *)(tgt10 + 0xC) * 0.0009765625f;
            }
            if (moby_is_target_outside_turn_limit(obj, 10.0f) != 0) {
                FastVecSub(to_target, pos, muzzle_pos);
                qcopy(aim_dir, g_default_effect_vector);
                aim_dir[0] = 1.0f;
                matrix_mul_vec3(aim_dir, aim_dir, obj->rot_rows);
                FastVecCross(axis, aim_dir, to_target);
                dot = FastVecDot(aim_dir, to_target);
                if (dot > 0.0f)
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, -0.17453294f);
                else
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, 0.17453294f);
            } else {
                FastVecSub(aim_dir, pos, muzzle_pos);
            }
            vec_scale_to_length(aim_dir, aim_dir, 0.40000004f);
            part_spawn_spinning_effect_moby_pal(obj, aim_dir, muzzle_pos, 0, 0, pv->info.damage);
        } else if (dist10 < 17.0f && obj->next_seq == 0x1E) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
        }
        break;
    case HOVER_ENEMY_CLAWS:
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(obj->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(obj, 0.0048f, 0.120000005f, 0.0016755164f, 0.12566373f);
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
                if (obj->next_seq != 0x1E)
                    anim_start_blended_pal(obj, 0x1E, 0, 5);
            } else {
                moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, -1);
                if (obj->next_seq != 0x1E)
                    anim_start_blended_pal(obj, 0x1E, 0, 5);
            }
        }
        dist11 = moby_get_anim_value(obj);
        if (obj->seq == 0x10 && (dist11 <= 5.0f || (dist11 >= 12.0f && dist11 <= 15.0f)))
            pv->claw_hits = 1;
        else
            pv->claw_hits = 0;
        break;
    case HOVER_ENEMY_FLIES_IN:
        if (flag_set_first_pending(obj) != 0) {
            pv->path_position = 0.0f;
            pv->path_velocity = 0.0f;
        }
        if (pv->launched == 0) {
            if (IsPointInCuboid(&g_hero.motion, pv->start_area) != 0)
                pv->launched = 1;
        } else {
            path = (s32 *)g_path_table[pv->launch_path];
            math_step_value_toward_target(&pv->path_position, &pv->path_velocity, (f32)(*path - 1), 0.020000001f, 0.002f, 0.40000004f);
            path_sample_position(path, 0, obj->position, obj->rot, 0, pv->path_position);
            euler_rotation_basis(obj->rot_rows, obj->rot);
            if ((f32)(*path - 1) <= pv->path_position)
                moby_set_state(obj, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
        }
        break;
    case HOVER_ENEMY_SHOOTS_IN_AIR:
        if ((obj->anim_flags & MOBY_ANIM_ENDED) && group_is_moby_member(obj) != 0) {
            pv->volleys += 1;
            if (pv->takes_turns != 0) {
                if (pv->volleys >= 3 && group_pass_lead_token(obj) != 0) {
                    moby_set_state(obj, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                    if (obj->next_seq != 0x1A)
                        anim_start_blended_pal(obj, 0x1A, 0, 0xC);
                }
            } else {
                moby_set_state(obj, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                if (obj->next_seq != 0x1A)
                    anim_start_blended_pal(obj, 0x1A, 0, 0xC);
            }
        }
        dist16 = moby_get_anim_value(obj);
        if (math_is_value_within_step_pal(obj, 16.0f) != 0) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            tgt16 = pv->aim.moby;
            if (tgt16 == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                pos = target_pos;
            } else {
                if (tgt16 == 0)
                    break;
                qcopy(target_pos, tgt16 + 0x10);
                pos = target_pos;
                target_pos[2] += *(f32 *)(tgt16 + 0xC) * 0.0009765625f;
            }
            FastVecSub(aim_dir, pos, muzzle_pos);
            vec_scale_to_length(aim_dir, aim_dir, 0.40000004f);
            PlayMobySound(0xB, 0, obj);
            part_spawn_spinning_effect_moby_pal(obj, aim_dir, muzzle_pos, 0, 0, pv->info.damage);
        } else if (dist16 < 17.0f && obj->next_seq == 0x1E) {
            moby_transform_joint_to_world(obj, 4, muzzle_pos);
            sx = math_random_float_range(1.0f, 1.5f) * 210000.0f;
            sy = math_random_float_range(0.2f, 0.4f) * 210000.0f;
            sz = math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(muzzle_pos, g_default_effect_vector, 3, 0x808080, 9, 0x4F, 0, 0, sx, sy, sz);
        }
        break;
    }

    state_now = obj->state;
    if (state_now == 12 || state_now == 13 || state_now == 14 || state_now == 16) {
        VoicePoolRow *recA;
        recA = VOICE_ROW(pv->hover_sound);
        if ((char *)recA->voice.moby != obj || recA->voice.state == VOICE_FREE)
            pv->hover_sound = PlayMobySound(10, 4, obj);
    } else {
        VoicePoolRow *recB;
        id = pv->hover_sound;
        if (id != -1) {
            recB = VOICE_ROW(id);
            if ((char *)recB->voice.moby == obj && recB->voice.state != VOICE_FREE)
                snd_stop_voice(id);
        }
        pv->hover_sound = -1;
    }
    hover_enemy_update_body_group_pal(obj);
    hover_enemy_tick_timers(obj);
    gfx_register_overlay_draw_callback(hover_enemy_draw_effects, obj);
}

/* func_00318340 is in 00318340.c. */
/* func_00319780 is in 00319780-g8.c. */

/* Sets up the hovering enemy the first time it runs: speeds, sizes, start position and first animation (PAL: 50 Hz timings). */
void hover_enemy_init_pal(Moby *self)
{
    HoverEnemy2Vars *data = self->pvars;
    data->unk_68 = FloatToInt(15.0f);
    data->unk_6A = FloatToInt(12.0f);
    self->scale *= 1.1f;
    self->flags |= MOBY_OWN_MATRIX | MOBY_MIRRORED;
    data->unk_18 = &data->unk_130;
    data->unk_48=3;
    data->unk_90=17;
    data->unk_C8=4;
    data->unk_FC=data->unk_270;
    data->unk_95=13;
    data->unk_DC=0.30000001192092896f;
    data->unk_D8=0.05000000074505806f;
    data->unk_A0=0.080000006f;
    data->unk_A4=0.006f;
    data->unk_A8=0.012f;
    data->unk_B0=0.5f;
    data->unk_B4=0.5f;
    data->unk_BC=0.4000000059604645f;
    data->unk_9C=0.120000005f;
    if ((float)data->unk_2E8>0.0f) data->unk_C0=(float)data->unk_2E8;
    data->unk_15C=0.0f;
    data->unk_140=12.56637191772461f;
    data->unk_130=0.800000011920929f;
    data->unk_134=0.5f;
    data->unk_138=0.4f;
    data->unk_13C=0.4000000059604645f;
    data->unk_160=0.523598849773407f;
    data->unk_168|=5;
    moby_set_controller_speed_limits(self,0.0048f,0.120000005f,0.0016755164f,0.12566373f);
    qcopy(data->unk_220,self->position);
    data->unk_230=1.0f;
    data->unk_23C=3.0f;
    data->unk_240=10.0f;
    data->unk_2D8=math_random_int_range(100,583);
    data->unk_294*=0.01745329424738884f;
    data->unk_250=176;
    data->unk_251=128;
    data->unk_252=64;
    data->unk_2C4=1;
    data->unk_2BC=0.0f;
    data->unk_2C0=0;
    qcopy(data->unk_340,self->position);
    data->unk_290=0.0f;
    data->unk_2C8=0;
    data->unk_2CC=0;
    data->unk_37C=0;
    moby_transform_joint_to_world(self,0,data->unk_2F0);
    qcopy(data->unk_300,data->unk_2F0);
    data->unk_2F0[2]+=20.0f;
    if (CollLine(data->unk_300,data->unk_2F0,0,self,0))
        data->unk_2F0[2]=g_coll_ground_height;
    data->unk_168|=4;
    self->flags|=MOBY_OWN_MATRIX;
    data->unk_140=12.56637191772461f;
    data->unk_168|=1;
    if (data->unk_28C==0) {
        if (data->unk_370!=-1) {
            moby_set_state(self,HOVER_ENEMY_FLIES_IN,HOVER_ENEMY_FIGHTS);
            if (self->next_seq!=7) anim_start_blended_pal(self,7,0,0);
        } else {
            moby_set_state(self,1,HOVER_ENEMY_IS_CALM);
            if (self->next_seq!=0) anim_start_blended_pal(self,0,0,0);
        }
    } else {
        moby_set_state(self,HOVER_ENEMY_AIMS,HOVER_ENEMY_WAITS_HIGH);
        if (self->next_seq!=11) anim_start_blended_pal(self,11,0,0);
    }
}

