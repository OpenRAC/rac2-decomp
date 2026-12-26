#include "names.h"
/* func_L04_00414698: hover board physics for the rider (Barlow, Joba). A unit of its own for
 * -G8, -g, -frac2-hazard-labels and -frac2-frame-pointer-liveness (config/cflags.txt). The hazard
 * option puts the 00414AD8 bc1f target on the nop at 00414BF8, as retail. Without the liveness
 * option flow keeps $fp live after reload and reorg annuls the slot of the branch at 004147A8
 * (bnel where retail has bne, same slot `addiu $fp,$s7,0x10`; docs/build/compiler-notes.md).
 * D_L04_001B08F0 and D_001A7CC0 are sda ($gp); D_00189FC0 and D_00138320 are NOT_SDA (absolute);
 * D_L04_001B24DC is plain (unsplit -G8 macro load); D_L04_001A8F20 is MACRO_ADDR (unsplit la).
 * Source notes:
 *  - x is one float reused for the sink factor, the saved *(float *)(object + 0xF0) and the case-2 pitch (all retail
 *    $f21); yaw stays a separate block-local.
 *  - object + 0xC0, object + 0x10 and st + 0x2A0 are written as expressions at every use: gcse's PRE
 *    makes retail's reaching-register copies, and a local pseudo would block $s5 for st and object.
 *  - SPAWN's `r` is block-scoped, one pseudo per spawn, so local-alloc takes each (single-death rule)
 *    and the case-2 constants land in retail's $f20-$f24.
 *  - Retail keeps a dead pitch comparison: `if (x > 1.2217306f) height = 0.0f;`. flow1 deletes the
 *    dead store and jump2 the empty branch; the c.lt.s stays.
 *  - The block-scope `extern int D_001A7CC0;` in one arm is a second declaration without the sda
 *    flag, which gives retail's absolute read there.
 */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef union { VecQuad q; float f[4]; int i[4]; } Vec;
extern SoundVoices g_sound_state;
extern u8 g_hover_config[];
extern u8 g_hover_target_buffer[];
extern VecQuad g_hover_debug_quad;
extern int g_pad_pressed_flags NOT_SDA;
extern int g_hoverboard_debug_flag __attribute__((sda));
extern int g_race_bike_mode __attribute__((sda));
extern u8 *g_moby_l04_pool;
extern float g_hover_direction_vec[];
extern char g_effect_default_params[] MACRO_ADDR;
extern float coll_probe_ground_height_below(char *, int, float);
extern int GetCollHitMaterial(void);
extern int snd_is_voice_playing_for_owner(void *, int);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void hoverbike_update_route_steering(u8 *, u8 *);
extern void pad_clamp_stick_to_unit_range(void *, void *, float);
extern float FastAddRotations(float, float);
extern float fast_arc_tan(float, float);
extern float math_fabs(float);
extern float ApproachValue(float *, float, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void add_vectors(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void part_spawn_impact_smoke_and_sparks(Vec *, int, int, float, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern int math_random_int_below(int);
extern int FloatToInt(float);
extern void *part_spawn_sparkle(void *, void *, u32, float);
extern void * part_spawn_ripple(void *, int, int, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);
extern float math_lerp_float(float, float, float);
extern float math_approach_with_velocity(float *, float, float *, float, float, float, int);
extern void vec_build_spherical_offset(float *, float, float, float);
extern void vec_clamp_length(float *, float);
extern void vec_scale_to_length(float *, float *, float);
extern int fast_dec_word_timer(void *);
extern void bike_compute_target_height(u8 *, u8 *, float, float, float, float, float);
extern void part_spawn_spark_and_smoke_burst(Vec *, Vec *, int, u8 *, float);
extern void part_l04_spawn_burst(Vec *, Vec *, int, int);
extern void mat_aim_with_spring(void *, void *, void *, void *, float, float, float);
extern void math_step_angle_offset(void *, void *, float, float);
extern int ResolveVehicleMovementCollisions(u8 *, u8 *, u8 *, u8 *, Vec *, Vec *, u8 *, int *, int, int *,
                             float, float, float, float, float);
extern void anim_start_blended(void *, int, int, int);
extern void racer_release_sound_handles(u8 *, u8 *);
extern int actuator_play_pattern(int);
extern void * SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void level_release_slot_list(void *);
extern float math_random_angle(void);
extern void * debris_spawn(u8 *, int, Vec *, u8 *, int, int, Vec *, char *, char *, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern float vec_length_xy(void *);
extern float fast_subtract_rotations(float, float);
extern float FastDiffRots(float, float);
extern float FastVecLength(void *);
extern void Hero_ProbeGround(VecQuad);
typedef struct { u8 pad000[0x158]; float f158; u8 pad15C[4]; float f160; u8 pad164[4]; int f168; int f16C;
                 u8 pad170[0x10]; float f180; u8 pad184[4]; int f188; } L04_HoverCfg;
typedef struct { u8 pad00[0x40]; float v[4]; } L04_HoverTarget;
#define CFG ((L04_HoverCfg *)D_001B9540)
#define I(o) (*(s32 *)(st + (o)))

#define SPAWN(id, a, b) { float r = func_002A7940(); func_002AF000(dir->f, 0.083333336f, r, func_002A7878(0.78539824f, 1.5707965f)); func_00282CD8(&v80, dir, &v50); func_L04_00407078(object, id, (Vec *)((u8 *)object + 0x10), (u8 *)object + 0xF0, 0, 0, dir, tag, tag, a, b); }

/* Hover board physics for the rider: steering, speed, landing and crash handling. */
void hoverboard_update_rider_physics(Moby *object, u8 *st)
{
    Vec scratch, hit_point, burst_velocity, v50, start_position, v70, v80, v90, spray_pos_a, spray_pos_b, spray_velocity, sparkle_pos_b, sparkle_pos_a, wake_pos;
    int hit_kind, wall_hit, normal_speed_control, debug_flag;
    float ground_height, height_above_ground, turn_limit, speed, speed_ratio, damping_factor, damping, x;

    hit_kind = 0;
    start_position.q = *(VecQuad *)object->position;
    ground_height = coll_probe_ground_height_below(object->position, 0, 0.5f);
    height_above_ground = object->position[2] - ground_height;
    if ((GetCollHitMaterial() != 0 || *(s16 *)(st + 0x274) != 0) && snd_is_voice_playing_for_owner(object, I(0x3BC)) != 0) {
        { int h = I(0x3BC); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x3BC) = -1; }
    }
    if (object->state == 3) hoverbike_update_route_steering(object, st);
    if (object->command == 5) {
        if (object->state != 3) {
            pad_clamp_stick_to_unit_range(&scratch, st + 0x2C0, 0.12f);
            g_hero.motion.move_yaw = FastAddRotations(CFG->f158,
                                       fast_arc_tan(math_fabs(scratch.f[1]), scratch.f[0]));
        } else {
            float t = fast_arc_tan(*(float *)(st + 0x6A0) - object->position[0], *(float *)(st + 0x6A4) - object->position[1]);
            (g_hero.motion.move_yaw) = t;
            if (I(0x750) >= 11) (g_hero.motion.move_yaw) = FastAddRotations(t, (float)I(0x750) * 0.01f);
        }
        normal_speed_control = 1;
        if (st[0x348] != 0 && I(0x4D8) == 0) {
            normal_speed_control = 0;
            ApproachValue((float *)(st + 0x30C), 0.050000004f, 0.0030555557f);
        } else {
            if (GetCollHitMaterial() == 0 && *(s16 *)(st + 0x274) == 0) {
                u8 *s0;
                float yaw, z;
                if (*(float *)(st + 0x30C) > 0.19166668f) {
                    normal_speed_control = 0;
                    ApproachValue((float *)(st + 0x30C), 0.19166668f, 0.0031944446f);
                }
                I(0x278) = 0;
                FastVecScale(&v70, object->rot_rows, 0.95f);
                s0 = object->rot_rows[1];
                FastVecScale(&v80, s0, 0.45f);
                FastVecScale(&v90, s0, -0.45f);
                moby_transform_joint_to_world(object, 0, &spray_pos_a);
                FastVecAdd(&spray_pos_a, &spray_pos_a, &v70);
                FastVecAdd(&spray_pos_a, &spray_pos_a, &v80);
                z = ground_height - 0.25f;
                spray_pos_a.f[2] = ground_height;
                part_spawn_impact_smoke_and_sparks(&spray_pos_a, 1, 0, z, *(float *)(st + 0x30C));
                moby_transform_joint_to_world(object, 1, &spray_pos_b);
                FastVecAdd(&spray_pos_b, &spray_pos_b, &v70);
                FastVecAdd(&spray_pos_b, &spray_pos_b, &v90);
                spray_pos_b.f[2] = ground_height;
                part_spawn_impact_smoke_and_sparks(&spray_pos_b, 1, 0, z, *(float *)(st + 0x30C));
                qcopy(&sparkle_pos_b, &spray_pos_b);
                qcopy(&sparkle_pos_a, &spray_pos_a);
                yaw = object->rot[2];
                spray_velocity.f[0] = FastCos(yaw) * math_random_float_range(0.031666666f, 0.06666667f);
                spray_velocity.f[1] = FastSin(yaw) * math_random_float_range(0.031666666f, 0.06666667f);
                spray_velocity.f[2] = *(float *)(st + 0x30C) * 0.5f;
                if (math_random_int_below(FloatToInt(1.0f / *(float *)(st + 0x30C)) - 1) == 0) {
                    if (*(float *)(st + 0x30C) >= 0.1f) {
                        part_spawn_sparkle(&sparkle_pos_b, &spray_velocity, 0x40, 0.6f);
                        FastVecScale(&v70, object->rot_rows, -0.4f);
                        FastVecAdd(&sparkle_pos_b, &sparkle_pos_b, &v70);
                        part_spawn_sparkle(&sparkle_pos_b, &spray_velocity, 0x40, 0.7f);
                        FastVecAdd(&sparkle_pos_b, &sparkle_pos_b, &v70);
                        part_spawn_sparkle(&sparkle_pos_b, &spray_velocity, 0x40, 0.8f);
                        part_spawn_sparkle(&sparkle_pos_a, &spray_velocity, 0x40, 0.6f);
                        FastVecScale(&v70, object->rot_rows, -0.4f);
                        FastVecAdd(&sparkle_pos_a, &sparkle_pos_a, &v70);
                        part_spawn_sparkle(&sparkle_pos_a, &spray_velocity, 0x40, 0.7f);
                        FastVecAdd(&sparkle_pos_a, &sparkle_pos_a, &v70);
                        part_spawn_sparkle(&sparkle_pos_a, &spray_velocity, 0x40, 0.8f);
                    }
                }
                if (*(float *)(st + 0x30C) <= 0.1f && math_random_int_below(2) == 0) {
                    FastVecScale(&v70, object->rot_rows, 0.5f);
                    FastVecAdd(&wake_pos, object->position, &v70);
                    wake_pos.f[2] = ground_height;
                    part_spawn_ripple(&wake_pos, 0, 0x40645050, 0.8f, 14700.0f);
                }
                if (snd_is_voice_playing_for_owner(object, I(0x3BC)) == 0 && object->state != 3) {
                    I(0x3BC) = PlayMobySound(0x10, 4, object);
                    if (height_above_ground < 0.5f) PlayMobySound(6, 0, object);
                }
            }
        }
        if (GetCollHitMaterial() == 7 && *(s16 *)(st + 0x274) == 0) {
            if (g_race_bike_mode == 0) PlayMobySound(0x11, 0, object);
            if (snd_is_voice_playing_for_owner(object, I(0x748)) == 0) I(0x748) = PlayMobySound(0x12, 4, object);
            if (snd_is_voice_playing_for_owner(object, I(0x74C)) == 0) I(0x74C) = PlayMobySound(0x13, 4, object);
            g_race_bike_mode = 1;
        } else {
            { int h = I(0x748); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x748) = -1; }
            { int h = I(0x74C); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x74C) = -1; }
            g_race_bike_mode = 0;
        }
        if (normal_speed_control) {
            if ((g_pad_pressed_flags & 0x40) || object->state == 3) {
                math_spring_float_to_goal((float *)(st + 0x30C), (float *)(st + 0x288), 0.33333334f,
                              g_race_bike_mode != 0 ? 0.011f : 0.022f, 0.5f,
                              g_race_bike_mode != 0 ? 0.013888889f : 0.027777778f);
            } else {
                ApproachValue((float *)(st + 0x30C), 0.050000004f, 0.0027777778f);
            }
        }
        speed = *(float *)(st + 0x30C) + *(float *)(st + 0x27C);
    } else {
        speed = 0.0f;
    }
    speed_ratio = *(float *)(st + 0x30C) * 3.0f;
    damping = 0.016f;
    if (speed_ratio > 1.0f) speed_ratio = 1.0f;
    turn_limit = math_lerp_float(0.05817765f, I(0x338) != 0 ? 0.01658063f : 0.021816619f, speed_ratio);
    damping_factor = (1.0f - speed_ratio) + 1.0f;
    if (damping_factor > 1.9f) damping_factor = 1.9f;
    if (g_race_bike_mode != 0) {
        damping_factor = 2.75f;
        turn_limit = turn_limit * 1.25f;
    }
    if (I(0x4C4) != 0) {
        damping_factor = 4.0f;
        turn_limit = turn_limit * *(float *)(st + 0x63C);
    }
    damping = damping_factor * damping;
    if (object->command == 5) {
        if (object->state != 3) turn_limit = turn_limit * g_hero.stick_magnitude;
        if (turn_limit < 0.000029088826f) turn_limit = 0.000029088826f;
        math_approach_with_velocity(&object->rot[2], (g_hero.motion.move_yaw), (float *)(st + 0x308), damping, 0.3f, turn_limit, 0);
    }
    if (g_race_bike_mode != 0) {
        if (I(0x64C) != 0 && I(0x71C) != 0) {
            FastVecScale(&scratch, st + 0x2F0, (float)I(0x64C) * 0.025f);
            FastVecSub((st + 0x290), (st + 0x290), &scratch);
            I(0x71C) = 0;
        }
        vec_build_spherical_offset(scratch.f, speed, object->rot[2], 0.0f);
        FastVecScale(&scratch, &scratch, 0.025f);
        FastVecAdd((st + 0x290), (st + 0x290), &scratch);
        vec_clamp_length((float *)(st + 0x290), speed);
    } else {
        vec_build_spherical_offset((float *)(st + 0x290), speed, object->rot[2], 0.0f);
        vec_clamp_length((float *)(st + 0x290), speed);
        qcopy(&scratch, object->rot_rows[1]);
        vec_scale_to_length(scratch.f, scratch.f, *(float *)(st + 0x30C) * (*(float *)(st + 0x308) * -1.75f));
        FastVecAdd((st + 0x290), (st + 0x290), &scratch);
    }
    if (fast_dec_word_timer(st + 0x64C) == 0) {
        extern int g_hoverboard_debug_flag;
        FastVecScale(&scratch, st + 0x2F0, (float)I(0x64C) * 0.025f);
        FastVecAdd((st + 0x290), (st + 0x290), &scratch);
        I(0x71C) = 1;
        debug_flag = g_hoverboard_debug_flag;
    } else {
        debug_flag = g_hoverboard_debug_flag;
    }
    if (debug_flag != 0) qcopy(&g_hover_debug_quad, &scratch);
    bike_compute_target_height(object, st, height_above_ground, 0.2f, 0.23f, 12.0f, 0.1f);
    if (height_above_ground > 0.44f) {
        *(s16 *)(st + 0x274) = 1;
        *(u16 *)(st + 0x276) = *(u16 *)(st + 0x276) + 1;
    } else {
        if (*(s16 *)(st + 0x274) != 0 && *(s16 *)(st + 0x276) >= 13 && *(float *)(st + 0x358) < 0.0f && GetCollHitMaterial() != 0) {
            if (*(s16 *)(st + 0x276) >= 46) {
                FastVecScale(&hit_point, (st + 0x2A0), 0.5f);
                add_vectors(&v70, &hit_point, object->position);
                burst_velocity.q = *(VecQuad *)(st + 0x2A0);
                hit_point.f[2] = object->position[2];
                burst_velocity.f[2] = 0.016666668f;
                FastVecScale(&burst_velocity, &burst_velocity, 0.85f);
                part_spawn_spark_and_smoke_burst(&hit_point, &burst_velocity, 0, object, *(float *)(st + 0x30C));
                part_l04_spawn_burst(&hit_point, &burst_velocity, 8, 1);
                if (object->state != 3) {
                    { int h = I(0x328); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x328) = -1; }
                    I(0x328) = PlayMobySound(4, 4, object);
                    I(0x32C) = 4;
                    I(0x324) = 15;
                }
            }
            if (st[0x349] == 0 && GetCollHitMaterial() != 5) {
                float sink;
                if (*(float *)(st + 0x358) > -0.05f) *(float *)(st + 0x358) = -0.05f;
                sink = *(float *)(st + 0x358);
                x = 1.0f - (sink + 0.35f) * 2.857143f;
                if (x > 1.0f) x = 1.0f;
                if (x < 0.0f) x = 0.0f;
                I(0x34C) = (int)(x * 5.0f) + 15;
                if (x < 0.5f) x = 0.5f;
                st[0x349] = 1;
                *(float *)(st + 0x354) = x * 0.06f;
                *(float *)(st + 0x2A8) = sink * -0.3f;
            }
        }
        *(s16 *)(st + 0x274) = 0;
        *(u16 *)(st + 0x276) = 0;
    }
    x = object->rot[0];
    if (st[0x349] != 0) {
        object->rot[1] = object->rot[1] + *(float *)(st + 0x354);
        fast_dec_word_timer(st + 0x34C);
        if (I(0x34C) == 0) st[0x349] = 0;
    } else if (*(s16 *)(st + 0x274) == 0) {
        vec_scale_to_length((float *)(st + 0x2B0), g_hover_direction_vec, 1.0f);
        mat_aim_with_spring(object->rot_rows, object->rot, st + 0x304, (st + 0x2B0), 0.03f, 0.3f, 0.0f);
    } else {
        vec_build_spherical_offset((float *)(st + 0x2B0), 1.0f, FastAddRotations(object->rot[2], 3.1415927f), 0.99483776f);
        mat_aim_with_spring(object->rot_rows, object->rot, st + 0x304, (st + 0x2B0), 0.03f, 0.3f, 0.0f);
    }
    object->rot[0] = x;
    math_step_angle_offset(object, st, 0.15f, 0.004f);
    *(VecQuad *)(st + 0x2A0) = *(VecQuad *)(st + 0x290);
    *(float *)(st + 0x358) = *(float *)(st + 0x2A8);
    {
    int result = ResolveVehicleMovementCollisions(object, object->position, (st + 0x290), (st + 0x2A0), &hit_point, &v50, (st + 0x2B0), &hit_kind, 1, &wall_hit,
                                   *(float *)(st + 0x30C) + *(float *)(st + 0x27C), *(float *)(st + 0x280), 0.16666667f, *(float *)(st + 0x24), *(float *)(st + 0x20));
    if (result != 0) {
        if (g_race_bike_mode != 0) FastVecScale((st + 0x290), (st + 0x290), 0.85f);
        if (wall_hit != 0)
            I(0x70C) = I(0x70C) + 1;
        else
            I(0x70C) = 0;
        switch (result) {
        case 1:
            if (I(0x1DC) != -1) {
                u8 *target = g_moby_l04_pool + (I(0x1DC) << 8);
                float a = fast_subtract_rotations(object->rot[2], fast_arc_tan(hit_point.f[0] - object->position[0], hit_point.f[1] - object->position[1]));
                int dir;
                if (a > 0.52359885f && a < 2.617994f) {
                    dir = 3;
                } else {
                    dir = 5;
                    if (a < -0.52359885f && a > -2.617994f) dir = 4;
                }
                if (I(0x36C) != 0 && *(s16 *)(st + 0x34A) == dir) {
                    I(0x36C) = 30;
                } else {
                    I(0x36C) = 30;
                    *(s16 *)(st + 0x34A) = dir;
                    anim_start_blended(target, dir, 3, 3);
                }
            }
            switch (hit_kind) {
            case 0:
                if (object->state != 3) {
                    if (I(0x32C) != 4) {
                        { int h = I(0x328); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x328) = -1; }
                        I(0x328) = PlayMobySound(4, 4, object);
                        I(0x32C) = 4;
                        I(0x324) = 15;
                    } else {
                        I(0x324) = 15;
                    }
                }
                break;
            case 1:
                if (object->state != 3) {
                    if (I(0x32C) != 5) {
                        { int h = I(0x328); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x328) = -1; }
                        I(0x328) = PlayMobySound(5, 4, object);
                        I(0x32C) = 5;
                        I(0x324) = 15;
                    } else {
                        I(0x324) = 15;
                    }
                }
                break;
            case 2:
                if (object->state != 3) PlayMobySound(2, 0, object);
                break;
            case 3:
                if (I(0x4D8) == 0) *(float *)(st + 0x30C) = *(float *)(st + 0x30C) * 0.25f;
                break;
            }
            hit_point.f[2] = object->position[2] + 0.05f;
            part_spawn_spark_and_smoke_burst(&hit_point, (Vec *)(st + 0x290), hit_kind, object, *(float *)(st + 0x30C));
            break;
        case 2:
            if (I(0x4D8) == 0) {
                if (object->state != 3) {
                    char *tag;
                    Vec *dir;
                    racer_release_sound_handles(object, st);
                    CFG->f188 = 0x5A;
                    CFG->f168 = 0x3C;
                    CFG->f160 = 0.2f;
                    CFG->f180 = 0.1f;
                    tag = g_effect_default_params;
                    CFG->f16C = 0;
                    actuator_play_pattern(0x1C);
                    SpawnExplosion(object->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.666f, 20.0f, 1, 1, 0, 0);
                    level_release_slot_list(st + 0x4E0);
                    PlayMobySound(3, 0, object);
                    object->command = 6;
                    object->flags = (object->flags | 0x41) & 0xFBFF;
                    object->state_time = 0x64;
                    FastVecScale(&v50, &v50, math_random_float_range(0.1f, 0.2f));
                    dir = &v70;
                    SPAWN(0xB3D /* moby class 2877 */, 0.0f, 0.05f)
                    SPAWN(0xB3E /* moby class 2878 */, 0.0f, 0.05f)
                    SPAWN(0xB3F /* moby class 2879 */, 0.0f, 0.0f)
                    SPAWN(0xB40 /* moby class 2880 */, 0.0f, 0.05f)
                    SPAWN(0xB40 /* moby class 2880 */, 0.0f, 0.05f)
                    if (I(0x1DC) != -1) {
                        v90.q = *(VecQuad *)object->position;
                        v90.f[2] = v90.f[2] + 0.25f;
                        v80.f[0] = FastCos(object->rot[2]);
                        v80.f[1] = FastSin(object->rot[2]);
                        v80.f[2] = 0.0f;
                        add_vectors(&spray_pos_a, &v80, &v90);
                        if (CollLine(&v90, &v80, 2, 0, 0) != 0) {
                            if (GetCollHitMaterial() != result) {
                                L04_HoverTarget *hit = (L04_HoverTarget *)g_hover_target_buffer;
                                float f20;
                                x = fast_arc_tan(hit->v[2], vec_length_xy(hit->v));
                                f20 = FastAddRotations(fast_arc_tan(hit->v[0], hit->v[1]), 3.1415927f);
                                FastDiffRots(fast_arc_tan(v80.f[0], v80.f[1]), f20);
                                if (x > 1.2217306f) height_above_ground = 0.0f;
                            }
                        }
                    }
                }
            }
            break;
        }
    } else {
        I(0x750) = 0;
    }
    }
    FastVecSub(&scratch, &start_position, object->position);
    scratch.i[2] = 0;
    *(float *)(st + 0x280) = FastVecLength(&scratch);
    if (*(float *)(st + 0x280) < 0.01f) I(0x750) = I(0x750) + 1;
    {
        VecQuad q = *(VecQuad *)object->position;
        *(VecQuad *)&g_hero.motion = q;
        *(VecQuad *)g_hero.motion.rot = *(VecQuad *)object->rot;
        Hero_ProbeGround(q);
    }
}
