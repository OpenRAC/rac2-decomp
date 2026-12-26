#include "names.h"
/* func_PAL_L04_00418DE8, the PAL copy of func_L04_00414698: the same C, where rename func_L04_004135B8 becomes func_PAL_L04_00417CB0; rename func_L04_00362768 becomes func_PAL_L04_00364B90; rename func_L04_00412C58 becomes func_PAL_L04_00417310; rename func_L04_0040BED0 becomes func_PAL_L04_00410488; rename func_L04_0040C0C0 becomes func_PAL_L04_00410678; rename func_L04_00413A38 becomes func_PAL_L04_00418180; rename func_002A7470 becomes func_PAL_002A7E68; rename func_0032C700 becomes func_PAL_L00_003FB330; rename func_L04_00407078 becomes func_PAL_L04_0040B520; scale (int)(x * 5.0f) + 2; lit 15 becomes 12; lit 15 becomes 12. */
/* func_PAL_L04_00418DE8: hover board physics for the rider (Barlow, Joba). A unit of its own for
 * -G8, -g, -frac2-hazard-labels and -frac2-frame-pointer-liveness (config/cflags.txt). The hazard
 * option puts the 00414AD8 bc1f target on the nop at 00414BF8, as retail. Without the liveness
 * option flow keeps $fp live after reload and reorg annuls the slot of the branch at 004147A8
 * (bnel where retail has bne, same slot `addiu $fp,$s7,0x10`; docs/COMPILER-NOTES.md).
 * D_L04_001B08F0 and D_001A7CC0 are sda ($gp); *(float *)g_hero.motion.move_yaw and D_00138320 are NOT_SDA (absolute);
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
extern void hoverbike_update_route_steering_pal(u8 *, u8 *);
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
extern void *part_spawn_sparkle_pal(void *, void *, u32, float);
extern void * part_spawn_ripple(void *, int, int, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);
extern float math_lerp_float(float, float, float);
extern float math_approach_with_velocity(float *, float, float *, float, float, float, int);
extern void vec_build_spherical_offset(float *, float, float, float);
extern void vec_clamp_length(float *, float);
extern void vec_scale_to_length(float *, float *, float);
extern int fast_dec_word_timer(void *);
extern void bike_compute_target_height_pal(u8 *, u8 *, float, float, float, float, float);
extern void part_spawn_spark_and_smoke_burst_pal(Vec *, Vec *, int, u8 *, float);
extern void part_l04_spawn_burst_pal(Vec *, Vec *, int, int);
extern void mat_aim_with_spring(void *, void *, void *, void *, float, float, float);
extern void math_step_angle_offset(void *, void *, float, float);
extern int resolve_vehicle_movement_collisions_pal(u8 *, u8 *, u8 *, u8 *, Vec *, Vec *, u8 *, int *, int, int *,
                             float, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void racer_release_sound_handles(u8 *, u8 *);
extern int actuator_play_pattern(int);
extern void * SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void level_release_slot_list(void *);
extern float math_random_angle(void);
extern void * debris_spawn_pal(u8 *, int, Vec *, u8 *, int, int, Vec *, char *, char *, float, float);
extern int CollLine(void *, void *, int, void *, int);
extern float vec_length_xy(void *);
extern float fast_subtract_rotations(float, float);
extern float FastDiffRots(float, float);
extern float FastVecLength(void *);
extern void Hero_ProbeGround(VecQuad);
typedef struct { u8 pad000[0x158]; float unk_158; u8 pad15C[4]; float unk_160; u8 pad164[4]; int unk_168; int unk_16C;
                 u8 pad170[0x10]; float unk_180; u8 pad184[4]; int unk_188; } L04_HoverCfg;
typedef struct { u8 pad00[0x40]; float v[4]; } L04_HoverTarget;
#define I(o) (*(s32 *)(st + (o)))

#define SPAWN(id, a, b) { float r = func_002A7940(); func_002AF000(dir->f, 0.10000001f, r, func_002A7878(0.78539824f, 1.5707965f)); func_00282CD8(&vec_80, dir, &vec_50); func_PAL_L04_0040B520(object, id, (Vec *)((u8 *)object + 0x10), (u8 *)object + 0xF0, 0, 0, dir, tag, tag, a, b); }

/* Hover board physics for the rider: steering, speed, landing and crash handling. */
void hoverboard_update_rider_physics_pal(Moby *object, u8 *st)
{
    Vec vec_20, vec_30, vec_40, vec_50, start, vec_70, vec_80, vec_90, vec_A0, vec_B0, vec_C0, vec_D0, vec_E0, vec_F0;
    int flag, flag2, idle, dbg;
    float ground, height, limit, speed, grip, factor, damping, x;

    flag = 0;
    start.q = *(VecQuad *)object->position;
    ground = coll_probe_ground_height_below(object->position, 0, 0.5f);
    height = object->position[2] - ground;
    if ((GetCollHitMaterial() != 0 || *(s16 *)(st + 0x274) != 0) && snd_is_voice_playing_for_owner(object, I(0x3BC)) != 0) {
        { int h = I(0x3BC); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x3BC) = -1; }
    }
    if (object->state == 3) hoverbike_update_route_steering_pal(object, st);
    if (object->command == 5) {
        if (object->state != 3) {
            pad_clamp_stick_to_unit_range(&vec_20, st + 0x2C0, 0.1728f);
            g_hero.motion.move_yaw = FastAddRotations(((L04_HoverCfg *)g_hover_config)->unk_158,
                                       fast_arc_tan(math_fabs(vec_20.f[1]), vec_20.f[0]));
        } else {
            float t = fast_arc_tan(*(float *)(st + 0x6A0) - object->position[0], *(float *)(st + 0x6A4) - object->position[1]);
            g_hero.motion.move_yaw = t;
            if (I(0x750) >= 9) g_hero.motion.move_yaw = FastAddRotations(t, (float)I(0x750) * 0.01f);
        }
        idle = 1;
        if (st[0x348] != 0 && I(0x4D8) == 0) {
            idle = 0;
            ApproachValue((float *)(st + 0x30C), 0.060000002f, 0.0044f);
        } else {
            if (GetCollHitMaterial() == 0 && *(s16 *)(st + 0x274) == 0) {
                u8 *axis_ptr;
                float yaw, z;
                if (*(float *)(st + 0x30C) > 0.23000002f) {
                    idle = 0;
                    ApproachValue((float *)(st + 0x30C), 0.23000002f, 0.0046f);
                }
                I(0x278) = 0;
                FastVecScale(&vec_70, object->rot_rows, 0.95f);
                axis_ptr = object->rot_rows[1];
                FastVecScale(&vec_80, axis_ptr, 0.45f);
                FastVecScale(&vec_90, axis_ptr, -0.45f);
                moby_transform_joint_to_world(object, 0, &vec_A0);
                FastVecAdd(&vec_A0, &vec_A0, &vec_70);
                FastVecAdd(&vec_A0, &vec_A0, &vec_80);
                z = ground - 0.25f;
                vec_A0.f[2] = ground;
                part_spawn_impact_smoke_and_sparks(&vec_A0, 1, 0, z, *(float *)(st + 0x30C));
                moby_transform_joint_to_world(object, 1, &vec_B0);
                FastVecAdd(&vec_B0, &vec_B0, &vec_70);
                FastVecAdd(&vec_B0, &vec_B0, &vec_90);
                vec_B0.f[2] = ground;
                part_spawn_impact_smoke_and_sparks(&vec_B0, 1, 0, z, *(float *)(st + 0x30C));
                qcopy(&vec_D0, &vec_B0);
                qcopy(&vec_E0, &vec_A0);
                yaw = object->rot[2];
                vec_C0.f[0] = FastCos(yaw) * math_random_float_range(0.038000003f, 0.080000006f);
                vec_C0.f[1] = FastSin(yaw) * math_random_float_range(0.038000003f, 0.080000006f);
                vec_C0.f[2] = *(float *)(st + 0x30C) * 0.5f;
                if (math_random_int_below(FloatToInt(1.0f / *(float *)(st + 0x30C)) - 1) == 0) {
                    if (*(float *)(st + 0x30C) >= 0.1f) {
                        part_spawn_sparkle_pal(&vec_D0, &vec_C0, 0x40, 0.6f);
                        FastVecScale(&vec_70, object->rot_rows, -0.4f);
                        FastVecAdd(&vec_D0, &vec_D0, &vec_70);
                        part_spawn_sparkle_pal(&vec_D0, &vec_C0, 0x40, 0.7f);
                        FastVecAdd(&vec_D0, &vec_D0, &vec_70);
                        part_spawn_sparkle_pal(&vec_D0, &vec_C0, 0x40, 0.8f);
                        part_spawn_sparkle_pal(&vec_E0, &vec_C0, 0x40, 0.6f);
                        FastVecScale(&vec_70, object->rot_rows, -0.4f);
                        FastVecAdd(&vec_E0, &vec_E0, &vec_70);
                        part_spawn_sparkle_pal(&vec_E0, &vec_C0, 0x40, 0.7f);
                        FastVecAdd(&vec_E0, &vec_E0, &vec_70);
                        part_spawn_sparkle_pal(&vec_E0, &vec_C0, 0x40, 0.8f);
                    }
                }
                if (*(float *)(st + 0x30C) <= 0.1f && math_random_int_below(2) == 0) {
                    FastVecScale(&vec_70, object->rot_rows, 0.5f);
                    FastVecAdd(&vec_F0, object->position, &vec_70);
                    vec_F0.f[2] = ground;
                    part_spawn_ripple(&vec_F0, 0, 0x40645050, 0.8f, 14700.0f);
                }
                if (snd_is_voice_playing_for_owner(object, I(0x3BC)) == 0 && object->state != 3) {
                    I(0x3BC) = PlayMobySound(0x10, 4, object);
                    if (height < 0.5f) PlayMobySound(6, 0, object);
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
        if (idle) {
            if ((g_pad_pressed_flags & 0x40) || object->state == 3) {
                math_spring_float_to_goal((float *)(st + 0x30C), (float *)(st + 0x288), 0.40000004f,
                              g_race_bike_mode != 0 ? 0.015840001f : 0.031680003f, 0.72f,
                              g_race_bike_mode != 0 ? 0.020000001f : 0.040000003f);
            } else {
                ApproachValue((float *)(st + 0x30C), 0.060000002f, 0.004f);
            }
        }
        speed = *(float *)(st + 0x30C) + *(float *)(st + 0x27C);
    } else {
        speed = 0.0f;
    }
    grip = *(float *)(st + 0x30C) * 2.4999998f;
    damping = 0.023040002f;
    if (grip > 1.0f) grip = 1.0f;
    limit = math_lerp_float(0.06981318f, I(0x338) != 0 ? 0.019896757f : 0.026179943f, grip);
    factor = (1.0f - grip) + 1.0f;
    if (factor > 1.9f) factor = 1.9f;
    if (g_race_bike_mode != 0) {
        factor = 2.75f;
        limit = limit * 1.25f;
    }
    if (I(0x4C4) != 0) {
        factor = 4.0f;
        limit = limit * *(float *)(st + 0x63C);
    }
    damping = factor * damping;
    if (object->command == 5) {
        if (object->state != 3) limit = limit * g_hero.stick_magnitude;
        if (limit < 3.4906592e-05f) limit = 3.4906592e-05f;
        math_approach_with_velocity(&object->rot[2], g_hero.motion.move_yaw, (float *)(st + 0x308), damping, 0.43200004f, limit, 0);
    }
    if (g_race_bike_mode != 0) {
        if (I(0x64C) != 0 && I(0x71C) != 0) {
            FastVecScale(&vec_20, st + 0x2F0, (float)I(0x64C) * 0.030303031f);
            FastVecSub((st + 0x290), (st + 0x290), &vec_20);
            I(0x71C) = 0;
        }
        vec_build_spherical_offset(vec_20.f, speed, object->rot[2], 0.0f);
        FastVecScale(&vec_20, &vec_20, 0.025f);
        FastVecAdd((st + 0x290), (st + 0x290), &vec_20);
        vec_clamp_length((float *)(st + 0x290), speed);
    } else {
        vec_build_spherical_offset((float *)(st + 0x290), speed, object->rot[2], 0.0f);
        vec_clamp_length((float *)(st + 0x290), speed);
        qcopy(&vec_20, object->rot_rows[1]);
        vec_scale_to_length(vec_20.f, vec_20.f, *(float *)(st + 0x30C) * (*(float *)(st + 0x308) * -1.75f));
        FastVecAdd((st + 0x290), (st + 0x290), &vec_20);
    }
    if (fast_dec_word_timer(st + 0x64C) == 0) {
        extern int g_hoverboard_debug_flag;
        FastVecScale(&vec_20, st + 0x2F0, (float)I(0x64C) * 0.030303031f);
        FastVecAdd((st + 0x290), (st + 0x290), &vec_20);
        I(0x71C) = 1;
        dbg = g_hoverboard_debug_flag;
    } else {
        dbg = g_hoverboard_debug_flag;
    }
    if (dbg != 0) qcopy(&g_hover_debug_quad, &vec_20);
    bike_compute_target_height_pal(object, st, height, 0.2f, 0.23f, 12.0f, 0.1f);
    if (height > 0.44f) {
        *(s16 *)(st + 0x274) = 1;
        *(u16 *)(st + 0x276) = *(u16 *)(st + 0x276) + 1;
    } else {
        if (*(s16 *)(st + 0x274) != 0 && *(s16 *)(st + 0x276) >= 11 && *(float *)(st + 0x358) < 0.0f && GetCollHitMaterial() != 0) {
            if (*(s16 *)(st + 0x276) >= 38) {
                FastVecScale(&vec_30, (st + 0x2A0), 0.75f);
                add_vectors(&vec_70, &vec_30, object->position);
                vec_40.q = *(VecQuad *)(st + 0x2A0);
                vec_30.f[2] = object->position[2];
                vec_40.f[2] = 0.020000001f;
                FastVecScale(&vec_40, &vec_40, 0.85f);
                part_spawn_spark_and_smoke_burst_pal(&vec_30, &vec_40, 0, object, *(float *)(st + 0x30C));
                part_l04_spawn_burst_pal(&vec_30, &vec_40, 8, 1);
                if (object->state != 3) {
                    { int h = I(0x328); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x328) = -1; }
                    I(0x328) = PlayMobySound(4, 4, object);
                    I(0x32C) = 4;
                    I(0x324) = 12;
                }
            }
            if (st[0x349] == 0 && GetCollHitMaterial() != 5) {
                float sink;
                if (*(float *)(st + 0x358) > -0.05f) *(float *)(st + 0x358) = -0.05f;
                sink = *(float *)(st + 0x358);
                x = 1.0f - (sink + 0.35f) * 2.857143f;
                if (x > 1.0f) x = 1.0f;
                if (x < 0.0f) x = 0.0f;
                I(0x34C) = (((int)((int)(x * 5.0f) + 15) * 5 + 2) / 6);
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
    int result = resolve_vehicle_movement_collisions_pal(object, object->position, (st + 0x290), (st + 0x2A0), &vec_30, &vec_50, (st + 0x2B0), &flag, 1, &flag2,
                                   *(float *)(st + 0x30C) + *(float *)(st + 0x27C), *(float *)(st + 0x280), 0.20000002f, *(float *)(st + 0x24), *(float *)(st + 0x20));
    if (result != 0) {
        if (g_race_bike_mode != 0) FastVecScale((st + 0x290), (st + 0x290), 0.85f);
        if (flag2 != 0)
            I(0x70C) = I(0x70C) + 1;
        else
            I(0x70C) = 0;
        switch (result) {
        case 1:
            if (I(0x1DC) != -1) {
                u8 *target = g_moby_l04_pool + (I(0x1DC) << 8);
                float a = fast_subtract_rotations(object->rot[2], fast_arc_tan(vec_30.f[0] - object->position[0], vec_30.f[1] - object->position[1]));
                int dir;
                if (a > 0.52359885f && a < 2.617994f) {
                    dir = 3;
                } else {
                    dir = 5;
                    if (a < -0.52359885f && a > -2.617994f) dir = 4;
                }
                if (I(0x36C) != 0 && *(s16 *)(st + 0x34A) == dir) {
                    I(0x36C) = 25;
                } else {
                    I(0x36C) = 25;
                    *(s16 *)(st + 0x34A) = dir;
                    anim_start_blended_pal(target, dir, 3, 2);
                }
            }
            switch (flag) {
            case 0:
                if (object->state != 3) {
                    if (I(0x32C) != 4) {
                        { int h = I(0x328); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x328) = -1; }
                        I(0x328) = PlayMobySound(4, 4, object);
                        I(0x32C) = 4;
                        I(0x324) = 12;
                    } else {
                        I(0x324) = 12;
                    }
                }
                break;
            case 1:
                if (object->state != 3) {
                    if (I(0x32C) != 5) {
                        { int h = I(0x328); if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } I(0x328) = -1; }
                        I(0x328) = PlayMobySound(5, 4, object);
                        I(0x32C) = 5;
                        I(0x324) = 12;
                    } else {
                        I(0x324) = 12;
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
            vec_30.f[2] = object->position[2] + 0.05f;
            part_spawn_spark_and_smoke_burst_pal(&vec_30, (Vec *)(st + 0x290), flag, object, *(float *)(st + 0x30C));
            break;
        case 2:
            if (I(0x4D8) == 0) {
                if (object->state != 3) {
                    char *tag;
                    Vec *dir;
                    racer_release_sound_handles(object, st);
                    ((L04_HoverCfg *)g_hover_config)->unk_188 = 0x4b;
                    ((L04_HoverCfg *)g_hover_config)->unk_168 = 0x32;
                    ((L04_HoverCfg *)g_hover_config)->unk_160 = 0.2f;
                    ((L04_HoverCfg *)g_hover_config)->unk_180 = 0.1f;
                    tag = g_effect_default_params;
                    ((L04_HoverCfg *)g_hover_config)->unk_16C = 0;
                    actuator_play_pattern(0x1C);
                    SpawnExplosion_pal(object->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.666f, 20.0f, 1, 1, 0, 0);
                    level_release_slot_list(st + 0x4E0);
                    PlayMobySound(3, 0, object);
                    object->command = 6;
                    object->flags = (object->flags | 0x41) & 0xFBFF;
                    object->state_time = 0x53;
                    FastVecScale(&vec_50, &vec_50, math_random_float_range(0.1f, 0.2f));
                    dir = &vec_70;
                    SPAWN(0xB3D, 0.0f, 0.05f)
                    SPAWN(0xB3E, 0.0f, 0.05f)
                    SPAWN(0xB3F, 0.0f, 0.0f)
                    SPAWN(0xB40, 0.0f, 0.05f)
                    SPAWN(0xB40, 0.0f, 0.05f)
                    if (I(0x1DC) != -1) {
                        vec_90.q = *(VecQuad *)object->position;
                        vec_90.f[2] = vec_90.f[2] + 0.25f;
                        vec_80.f[0] = FastCos(object->rot[2]);
                        vec_80.f[1] = FastSin(object->rot[2]);
                        vec_80.f[2] = 0.0f;
                        add_vectors(&vec_A0, &vec_80, &vec_90);
                        if (CollLine(&vec_90, &vec_80, 2, 0, 0) != 0) {
                            if (GetCollHitMaterial() != result) {
                                L04_HoverTarget *hit = (L04_HoverTarget *)g_hover_target_buffer;
                                float hit_angle;
                                x = fast_arc_tan(hit->v[2], vec_length_xy(hit->v));
                                hit_angle = FastAddRotations(fast_arc_tan(hit->v[0], hit->v[1]), 3.1415927f);
                                FastDiffRots(fast_arc_tan(vec_80.f[0], vec_80.f[1]), hit_angle);
                                if (x > 1.2217306f) height = 0.0f;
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
    FastVecSub(&vec_20, &start, object->position);
    vec_20.i[2] = 0;
    *(float *)(st + 0x280) = FastVecLength(&vec_20);
    if (*(float *)(st + 0x280) < 0.01f) I(0x750) = I(0x750) + 1;
    {
        VecQuad q = *(VecQuad *)object->position;
        *(VecQuad *)&g_hero.motion = q;
        *(VecQuad *)g_hero.motion.rot = *(VecQuad *)object->rot;
        Hero_ProbeGround(q);
    }
}
