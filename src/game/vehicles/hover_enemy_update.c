#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/hover_enemy.h"
#include "structs/hero.h"

extern int g_spark_slot_pool MACRO_ADDR;
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern void vec_clear_128(void *), gravity_get_dir_at_object(void *, void *, int);
extern char *moby_get_private_value_0(void *);
extern void FastVecAdd(void *, void *, void *);
extern int FloatToInt(float), math_random_int_range(int, int);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern void moby_set_state(void *, int, int), anim_start_blended(void *, int, int, int);
extern float g_coll_ground_height;

typedef int Quadword __attribute__((mode(TI)));
extern u8 g_sound_state[];

extern char g_default_effect_vector[16] MACRO_ADDR;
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
extern void SetDeathBits(void *, int, int);
extern int math_random_int_below(int);
extern float moby_turn_toward_position(void *, void *, void *, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float math_spring_float_to_goal(void *, float, void *, float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void part_spawn_explosion_with_sparks(void *, void *, int, float, float);
extern int IsPointInCuboid(void *, int);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern int math_is_value_within_step(void *, float);
extern int flag_set_first_pending(void *);
extern int flag_is_third_pending_set(void *);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, int, float, float, float);
extern void path_sample_position(void *, int, void *, void *, int, float);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void hover_enemy_update_body_group(char *);
extern void hover_enemy_draw_effects(char *);
extern void hover_enemy_tick_timers(char *);
extern int group_claim_lead_token(char *);
extern int group_pass_lead_token(char *);
extern int group_is_moby_member(unsigned char *);
extern int moby_is_target_outside_turn_limit(char *, float);
extern void moby_turn_toward_target(char *);
extern void *part_spawn_spinning_effect_moby(char *, void *, void *, int, int, float);
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);

/* One of the twelve 0xA0-byte records at *D_001B2758 that func_0031DEE8 steps for their
   owner: the boot counterpart of the level records func_L00_003BBB68 updates. */

/* The 0xE0-byte class records; D_00139568 maps a class number to its record. */
typedef struct {
    char pad_00[0x74];
    float f74;
    char pad_78[0xE0 - 0x78];
} Class;

extern unsigned char g_item_slot_to_record[];
extern Class g_weapon_table[];
extern float FastAddRotations(float angle, float step);
extern float FastCos(float angle);
extern float FastSin(float angle);
extern float IntToFloat(int ticks);
extern int fast_dec_word_timer(void *timer);
extern void lerp_vector(void *out, void *from, void *to, float t);
extern void make_hit_descriptor(void *packet, char *owner, int flags, void *direction, float amount);
extern void QueueMobyImpact(char *target, void *packet);
extern void part_spawn_hit_sparks(void *pos, int count, int mode);
extern int StartAttachedEffect(char *target, int kind, int value);

extern char F669d6320_D_001BAFC0[];

extern void F669d6320_FUN_00282F20(void *out, void *in, float scale);

extern void F669d6320_FUN_00282CC0(void *out, void *in1, void *in2);

extern int F669d6320_FUN_002761F8(void *a, void *b, int mode, void *self, int flag);

extern void F669d6320_FUN_00282D30(void *out, void *in, float scale);

extern void F2c74c194_FUN_00282D30(char *dst, char *src, float scale);

extern void F5a19df7a_FUN_002FC560(unsigned int a, unsigned long b);

extern void F5a19df7a_FUN_0031E2A0(char *p);

extern void F5a19df7a_FUN_0031E560(char *p);

extern s32 F5a19df7a_FUN_002A7820(int a, int b);

extern float F5a19df7a_FUN_002A7940(void);

extern void F5a19df7a_FUN_0031EB00(char *a, int b, float e, char *c, float f, int d, int g);

extern void Fc936841d_FUN_00282CF0(char *local, char *first, char *second);

extern void Fc936841d_FUN_00282CC0(char *target, char *first, char *local);

#ifndef RAC2_T_VEC16_FC936841D
#define RAC2_T_VEC16_FC936841D
#endif

/* The four 16-byte blocks the record carries and scales. */
#ifndef RAC2_T_BLOCK_0031A340
#define RAC2_T_BLOCK_0031A340
#endif

/* The 240-byte record func_0031A340 builds: a scaled matrix, a colour, the
   looked-up handle, the fixed fields and the two computed vectors. */
#ifndef RAC2_T_LOC_0031A340
#define RAC2_T_LOC_0031A340
#endif

/* The state block whose +0x140 holds the position the record is built around. */
#ifndef RAC2_T_STATE_001B5200
#define RAC2_T_STATE_001B5200
typedef struct {
    char pad_000[0x140];
    float pos[3];
} State;
#endif

extern State g_active_camera;

extern void mat_build_rotation_from_angles(void *, float *);

extern int flyer_init_check_death(char *);
extern int flag_set_second_pending(char *);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void snd_stop_voice(int);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, void *);
extern int PlayMobySound(int, int, void *);
extern void SetDeathBits(void *, int, int);
extern void DeleteMoby(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float vec_distance_xy(void *, void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern void func_002A677C(void *);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern void flyer_tick_timers(char *);
extern unsigned char g_sound_state[];
extern char *g_path_table[];
/* Keeps state 6's transition from cross-jumping into state 10's identical call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeMode3173Six(void *, int, int) __asm__("func_002A7750");


extern void flyer_alert_group(void *);



extern void gfx_update_color_fade(char *, char *);
extern int FastDecTimer(void *);
extern void math_update_wrapped_angle_offset(char *, float, float, char *, float, char *);
extern void moby_scale_owner_words_by_angles(float, float, char *, char *, float, char *);

/* A moby's per-frame update: pvars at moby+0x68, a switch on moby+0x95, a switch on the state at
   moby+0x20, then the sound-slot keep-alive on pvars+0x2C4. The template vector is MACRO_ADDR: retail
   schedules its address as one `la`, not a split %hi/%lo pair. func_L00_003BD7E0 is the level twin. */
/* Updates one flying enemy each frame: picks its next action, moves it, aims and fires at the hero, and keeps its sound playing. */
void hover_enemy_update(Moby *moby)
{
    f32 muzzle_pos[4] __attribute__((aligned(16)));
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 aim_dir[4] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    HoverEnemyVars *pvars = moby->pvars;
    char *dive_target, *shot_target, *volley_target;
    f32 *aim_point;
    s32 *path;
    int sound_id;
    int alert_when_waiting, alert_when_moving, hit_flags, final_state;
    float dive_ground_height, descend_height, min_height, height, height_above_ground, swoop_height, swoop_clearance, shot_anim_frame, dot, swipe_anim_frame, volley_anim_frame, sx, sy, sz;

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return;
    switch (moby->behavior) {
    case HOVER_ENEMY_IS_CALM:
        if (pvars->waits_for_wake != 0 && flag_is_third_pending_set(moby) == 0)
            break;
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
        alert_when_waiting = pvars->aim.found;
        if (alert_when_waiting == 1 && pvars->is_alert != 0) {
            if (fast_dec_word_timer((u8 *)pvars + 0x2D0) != 0) {
                moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != alert_when_waiting)
                    anim_start_blended(moby, 1, 0, 4);
            }
        } else if (pvars->sees_target != 0) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            pvars->sees_target = 0;
            if (pvars->walk_timer < 300)
                pvars->walk_timer = math_random_int_range(0x1E0, 0x258);
        }
        break;
    case HOVER_ENEMY_IS_ALERT:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
            moby->anim_speed = 1.0f;
        }
        alert_when_moving = pvars->aim.found;
        if (alert_when_moving == 1 && pvars->is_alert != 0) {
            moby_set_state(moby, HOVER_ENEMY_NOTICES, HOVER_ENEMY_FIGHTS);
            if (moby->next_seq != alert_when_moving)
                anim_start_blended(moby, 1, 0, 4);
        } else if (pvars->walk_timer == 0) {
            moby_set_state(moby, HOVER_ENEMY_STANDS, HOVER_ENEMY_IS_CALM);
            if (moby->next_seq != 2)
                anim_start_blended(moby, 2, 0, 10);
        }
        break;
    case HOVER_ENEMY_WAITS_HIGH:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
        if (pvars->aim.found == 1 && pvars->is_alert != 0) {
            if (fast_dec_word_timer(&pvars->alert_delay) == 0)
                break;
        } else {
            if (pvars->sees_target == 0 || pvars->is_alert == 0)
                break;
            pvars->sees_target = 0;
        }
        moby_set_state(moby, HOVER_ENEMY_DROPS, HOVER_ENEMY_FIGHTS);
        if (moby->next_seq != 0x19)
            anim_start_blended(moby, 0x19, 0, 4);
        break;
    case HOVER_ENEMY_FIGHTS:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            moby->anim_speed = 1.0f;
        }
        if (pvars->aim.found != 1 && moby->state != HOVER_ENEMY_DROPS && moby->state != HOVER_ENEMY_COMES_DOWN && moby->state != HOVER_ENEMY_FLIES_IN) {
            moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
            if (moby->next_seq != 6)
                anim_start_blended(moby, 6, 0, 10);
            pvars->walk_timer = math_random_int_range(0x244, 0x258);
            if (pvars->keeps_aiming != 0) {
                moby_set_state(moby, HOVER_ENEMY_AIMS, HOVER_ENEMY_WAITS_HIGH);
                if (moby->next_seq != 0xB)
                    anim_start_blended(moby, 0xB, 0, 0x14);
            }
        }
        break;
    case HOVER_ENEMY_IS_HIT:
        if (flag_set_first_pending(moby) != 0)
            pvars->info.hit_timer = 0x3C;
        hit_flags = moby_dispatch_action_by_kind(moby, &pvars->reaction);
        if ((hit_flags & 1) || pvars->info.health <= 0.0f) {
            part_spawn_explosion_with_sparks(moby, moby->position, -1, 1.0f, 13.0f);
            SetDeathBits(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if (hit_flags & 2) {
            if (pvars->aim.found == 1) {
                moby_set_state(moby, HOVER_ENEMY_TURNS, HOVER_ENEMY_FIGHTS);
                if (moby->next_seq != 7)
                    anim_start_blended(moby, 7, 0, 6);
            } else {
                moby_set_state(moby, HOVER_ENEMY_SEARCHES, HOVER_ENEMY_IS_ALERT);
                if (moby->next_seq != 6)
                    anim_start_blended(moby, 6, 0, 10);
                pvars->walk_timer = math_random_int_range(0x244, 0x258);
            }
            if (pvars->is_alert != 1)
                pvars->is_alert = 1;
        }
        break;
    }

    switch (moby->state) {
    case HOVER_ENEMY_STANDS:
        break;
    case HOVER_ENEMY_TURNS:
        if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
            moby_turn_toward_target(moby);
        } else {
            moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
            if (moby->next_seq != 0x1E)
                anim_start_blended(moby, 0x1E, 0, 6);
        }
        break;
    case HOVER_ENEMY_AIMS:
        moby_scale_owner_words_by_angles(0.06981318f, 0.052359886f, moby, &pvars->aim_pitch, 0.013089972f, &pvars->aim_yaw);
        break;
    case HOVER_ENEMY_DROPS:
        dive_target = pvars->aim.moby;
        pvars->air_frames += 1;
        if (dive_target != 0) {
            moby_turn_toward_position(moby, dive_target, &pvars->turn_velocity, 0.001f, 0.01f, 0.1f);
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &pvars->tilt_velocity, 0.016666668f, 0.0f, 0.06666667f);
            math_spring_float_to_goal(moby->rot, 0.0f, &pvars->tilt_velocity, 0.016666668f, 0.0f, 0.06666667f);
            dive_ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            if (moby->position[2] - dive_ground_height > 0.05f) {
                moby->position[2] -= dive_ground_height * 0.00025f;
            } else {
                moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
                if (moby->next_seq != 0xE)
                    anim_start_blended(moby, 0xE, 0, 3);
            }
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                moby_set_state(moby, HOVER_ENEMY_COMES_DOWN, -1);
                if (moby->next_seq != 0x1A)
                    anim_start_blended(moby, 0x1A, 0, 0xF);
            }
        }
        break;
    case HOVER_ENEMY_COMES_DOWN:
        pvars->air_frames += 1;
        moby_turn_toward_target(moby);
        descend_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        height = moby->position[2];
        min_height = pvars->fight_height;
        height_above_ground = height - descend_height;
        descend_height -= 3.0f;
        if (min_height != -1.0f && height <= min_height) {
            if (group_is_moby_member(moby) == 0) {
                moby_set_state(moby, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
                if (moby->next_seq != 0x1D)
                    anim_start_blended(moby, 0x1D, 0, 3);
            } else {
                pvars->volleys = 0;
                group_claim_lead_token(moby);
                moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
            }
        } else if (height_above_ground > 0.05f) {
            math_step_value_toward_target(&moby->position[2], &pvars->height_velocity, descend_height, 0.016666668f, 0.16333334f, 0.16666667f);
        } else {
            STUB_printf(g_str_hover_enemy_debug, pvars->air_frames);
            moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
            if (moby->next_seq != 0xE)
                anim_start_blended(moby, 0xE, 0, 3);
        }
        break;
    case HOVER_ENEMY_MOVES_UP_OR_DOWN:
        if (flag_set_first_pending(moby) != 0) {
            *(Quadword *)pvars->hover_place = *(Quadword *)moby->position;
            if (pvars->takes_turns != 0)
                pvars->hover_place[2] = pvars->fight_height + math_random_float_range(4.0f, 7.0f);
            else
                pvars->hover_place[2] = pvars->fight_height + math_random_float_range(-3.0f, 3.0f);
        }
        if (fast_vec_dist(moby->position, pvars->hover_place) < 0.05f) {
            pvars->volleys = 0;
            moby_set_state(moby, HOVER_ENEMY_SHOOTS_IN_AIR, -1);
        }
        pvars->air_frames += 1;
        moby_turn_toward_target(moby);
        math_step_value_toward_target(&moby->position[2], &pvars->height_velocity, pvars->hover_place[2], 0.004166667f, 0.004166667f, 0.16666667f);
        break;
    case HOVER_ENEMY_STARTS_FALL:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, HOVER_ENEMY_FALLS, -1);
            if (moby->next_seq != 0xD)
                anim_start_blended(moby, 0xD, 0, 0xF);
        }
        break;
    case HOVER_ENEMY_FALLS:
        if (pvars->aim.moby != 0) {
            math_spring_float_to_goal(&moby->rot[1], 0.0f, &pvars->tilt_velocity, 0.016666668f, 0.0f, 0.06666667f);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            moby_turn_toward_position(moby, pvars->aim.moby, &pvars->turn_velocity, 0.001f, 0.01f, 0.1f);
            swoop_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            swoop_clearance = moby->position[2] - swoop_height;
            swoop_height -= 3.0f;
            if (swoop_clearance > 0.05f) {
                math_step_value_toward_target(&moby->position[2], &pvars->height_velocity, swoop_height, 0.025000002f, 0.16333334f, 0.25f);
            } else {
                moby_set_state(moby, HOVER_ENEMY_LANDS, -1);
                if (moby->next_seq != 0xE)
                    anim_start_blended(moby, 0xE, 0, 3);
            }
        }
        break;
    case HOVER_ENEMY_LANDS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
            if (moby->next_seq != 0x1E)
                anim_start_blended(moby, 0x1E, 0, 6);
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        }
        break;
    case HOVER_ENEMY_NOTICES:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
            moby_set_state(moby, HOVER_ENEMY_TURNS, -1);
            if (moby->next_seq != 7)
                anim_start_blended(moby, 7, 0, 6);
        }
        break;
    case HOVER_ENEMY_SHOOTS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
                moby_set_state(moby, HOVER_ENEMY_TURNS, -1);
                if (moby->next_seq != 7)
                    anim_start_blended(moby, 7, 0, 6);
            } else if (g_hero.damage_source_moby == (u8 *)moby || math_random_int_below(6) == 1) {
                moby_set_state(moby, HOVER_ENEMY_CLAWS, -1);
                if (moby->next_seq != 0x10)
                    anim_start_blended(moby, 0x10, 0, 7);
            }
        }
        shot_anim_frame = moby_get_anim_value(moby);
        if (math_is_value_within_step(moby, 17.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
            shot_target = pvars->aim.moby;
            if (shot_target == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                aim_point = target_pos;
            } else {
                if (shot_target == 0)
                    break;
                qcopy(target_pos, shot_target + 0x10);
                aim_point = target_pos;
                target_pos[2] += *(f32 *)(shot_target + 0xC) * 0.0009765625f;
            }
            if (moby_is_target_outside_turn_limit(moby, 10.0f) != 0) {
                FastVecSub(to_target, aim_point, muzzle_pos);
                qcopy(aim_dir, g_default_effect_vector);
                aim_dir[0] = 1.0f;
                matrix_mul_vec3(aim_dir, aim_dir, moby->rot_rows);
                FastVecCross(axis, aim_dir, to_target);
                dot = FastVecDot(aim_dir, to_target);
                if (dot > 0.0f)
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, -0.17453294f);
                else
                    math_apply_axis_rotation_to_quat(aim_dir, aim_dir, axis, 0.17453294f);
            } else {
                FastVecSub(aim_dir, aim_point, muzzle_pos);
            }
            vec_scale_to_length(aim_dir, aim_dir, 0.33333334f);
            part_spawn_spinning_effect_moby(moby, aim_dir, muzzle_pos, 0, 0, pvars->info.damage);
        } else if (shot_anim_frame < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
        }
        break;
    case HOVER_ENEMY_CLAWS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 4.0f) {
                moby_set_controller_speed_limits(moby, 0.0033333334f, 0.10000001f, 0.001163553f, 0.10471977f);
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 6);
            } else {
                moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.001163553f, 0.10471977f);
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, -1);
                if (moby->next_seq != 0x1E)
                    anim_start_blended(moby, 0x1E, 0, 6);
            }
        }
        swipe_anim_frame = moby_get_anim_value(moby);
        if (moby->seq == 0x10 && (swipe_anim_frame <= 5.0f || (swipe_anim_frame >= 12.0f && swipe_anim_frame <= 15.0f)))
            pvars->claw_hits = 1;
        else
            pvars->claw_hits = 0;
        break;
    case HOVER_ENEMY_FLIES_IN:
        if (flag_set_first_pending(moby) != 0) {
            pvars->path_position = 0.0f;
            pvars->path_velocity = 0.0f;
        }
        if (pvars->launched == 0) {
            if (IsPointInCuboid(&g_hero.motion, pvars->start_area) != 0)
                pvars->launched = 1;
        } else {
            path = (s32 *)g_path_table[pvars->launch_path];
            math_step_value_toward_target(&pvars->path_position, &pvars->path_velocity, (f32)(*path - 1), 0.013888889f, 0.0013888889f, 0.33333334f);
            path_sample_position(path, 0, moby->position, moby->rot, 0, pvars->path_position);
            euler_rotation_basis(moby->rot_rows, moby->rot);
            if ((f32)(*path - 1) <= pvars->path_position)
                moby_set_state(moby, HOVER_ENEMY_SHOOTS, HOVER_ENEMY_FIGHTS);
        }
        break;
    case HOVER_ENEMY_SHOOTS_IN_AIR:
        if ((moby->anim_flags & MOBY_ANIM_ENDED) && group_is_moby_member(moby) != 0) {
            pvars->volleys += 1;
            if (pvars->takes_turns != 0) {
                if (pvars->volleys >= 3 && group_pass_lead_token(moby) != 0) {
                    moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                    if (moby->next_seq != 0x1A)
                        anim_start_blended(moby, 0x1A, 0, 0xF);
                }
            } else {
                moby_set_state(moby, HOVER_ENEMY_MOVES_UP_OR_DOWN, -1);
                if (moby->next_seq != 0x1A)
                    anim_start_blended(moby, 0x1A, 0, 0xF);
            }
        }
        volley_anim_frame = moby_get_anim_value(moby);
        if (math_is_value_within_step(moby, 16.0f) != 0) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
            volley_target = pvars->aim.moby;
            if (volley_target == (char *)g_hero.moby) {
                qcopy(target_pos, g_hero.motion.near_ground_point);
                aim_point = target_pos;
            } else {
                if (volley_target == 0)
                    break;
                qcopy(target_pos, volley_target + 0x10);
                aim_point = target_pos;
                target_pos[2] += *(f32 *)(volley_target + 0xC) * 0.0009765625f;
            }
            FastVecSub(aim_dir, aim_point, muzzle_pos);
            vec_scale_to_length(aim_dir, aim_dir, 0.33333334f);
            PlayMobySound(0xB, 0, moby);
            part_spawn_spinning_effect_moby(moby, aim_dir, muzzle_pos, 0, 0, pvars->info.damage);
        } else if (volley_anim_frame < 17.0f && moby->next_seq == 0x1E) {
            moby_transform_joint_to_world(moby, 4, muzzle_pos);
            sx = math_random_float_range(1.0f, 1.5f) * 210000.0f;
            sy = math_random_float_range(0.2f, 0.4f) * 210000.0f;
            sz = math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_gravity_fade(muzzle_pos, g_default_effect_vector, 4, 0x808080, 9, 0x4F, 0, 0, sx, sy, sz);
        }
        break;
    }

    final_state = moby->state;
    if (final_state == 12 || final_state == 13 || final_state == 14 || final_state == 16) {
        u8 *sound_record;
        sound_record = pvars->hover_sound * 0x70 + g_sound_state;
        if (*(char **)(sound_record + 0x88) != moby || sound_record[0x74] == 0)
            pvars->hover_sound = PlayMobySound(10, 4, moby);
    } else {
        u8 *old_sound_record;
        sound_id = pvars->hover_sound;
        if (sound_id != -1) {
            old_sound_record = sound_id * 0x70 + g_sound_state;
            if (*(char **)(old_sound_record + 0x88) == moby && old_sound_record[0x74] != 0)
                snd_stop_voice(sound_id);
        }
        pvars->hover_sound = -1;
    }
    hover_enemy_update_body_group(moby);
    hover_enemy_tick_timers(moby);
    gfx_register_overlay_draw_callback(hover_enemy_draw_effects, moby);
}
