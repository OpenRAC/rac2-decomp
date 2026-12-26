#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/moby.h"
/* hoverboard_update_rider_physics: hover board physics for the rider (Barlow, Joba). A unit of its own for
 * -G8, -g, -frac2-hazard-labels and -frac2-frame-pointer-liveness (config/cflags.txt). The hazard
 * option puts the 00414AD8 bc1f target on the nop at 00414BF8, as retail. Without the liveness
 * option flow keeps $fp live after reload and reorg annuls the slot of the branch at 004147A8
 * (bnel where retail has bne, same slot `addiu $fp,$s7,0x10`; docs/build/compiler-notes.md).
 * g_race_bike_mode and g_hoverboard_debug_flag are sda ($gp); g_hoverboard_rotation and g_pad_pressed_flags are NOT_SDA (absolute);
 * g_moby_l04_pool is plain (unsplit -G8 macro load); g_effect_default_params is MACRO_ADDR (unsplit la).
 * Source notes:
 *  - x is one float reused for the sink factor, the saved *(float *)(object + 0xF0) and the case-2 pitch (all retail
 *    $f21); yaw stays a separate block-local.
 *  - object + 0xC0, object + 0x10 and st + 0x2A0 are written as expressions at every use: gcse's PRE
 *    makes retail's reaching-register copies, and a local pseudo would block $s5 for st and object.
 *  - SPAWN's `r` is block-scoped, one pseudo per spawn, so local-alloc takes each (single-death rule)
 *    and the case-2 constants land in retail's $f20-$f24.
 *  - Retail keeps a dead pitch comparison: `if (x > 1.2217306f) height = 0.0f;`. flow1 deletes the
 *    dead store and jump2 the empty branch; the c.lt.s stays.
 *  - The block-scope `extern int g_hoverboard_debug_flag;` in one arm is a second declaration without the sda
 *    flag, which gives retail's absolute read there.
 */
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/hoverbike_racer.h"
typedef union { VecQuad q; float f[4]; int i[4]; } Vec;
extern u8 g_hover_config[];
extern u8 g_hover_target_buffer[];
extern VecQuad g_hover_debug_quad;
extern int g_pad_pressed_flags NOT_SDA;
extern int g_hoverboard_debug_flag __attribute__((sda));
extern int g_race_bike_mode __attribute__((sda));
extern u8 *g_moby_l04_pool;
extern float g_hover_direction_vec[];
extern char g_effect_default_params[] MACRO_ADDR;
extern void hoverbike_update_route_steering(u8 *, u8 *);
extern void part_spawn_impact_smoke_and_sparks(Vec *, int, int, float, float);
extern void *part_spawn_sparkle(void *, void *, u32, float);
extern void bike_compute_target_height(u8 *, u8 *, float, float, float, float, float);
extern void part_spawn_spark_and_smoke_burst(Vec *, Vec *, int, u8 *, float);
extern void mat_aim_with_spring(void *, void *, void *, void *, float, float, float);
extern void math_step_angle_offset(void *, void *, float, float);
extern int ResolveVehicleMovementCollisions(u8 *, u8 *, u8 *, u8 *, Vec *, Vec *, u8 *, int *, int, int *,
                             float, float, float, float, float);
extern void * SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void * debris_spawn(u8 *, int, Vec *, u8 *, int, int, Vec *, char *, char *, float, float);
extern void Hero_ProbeGround(VecQuad);
typedef struct { u8 pad000[0x158]; float f158; u8 pad15C[4]; float f160; u8 pad164[4]; int f168; int f16C;
                 u8 pad170[0x10]; float f180; u8 pad184[4]; int f188; } L04_HoverCfg;
typedef struct { u8 pad00[0x40]; float v[4]; } L04_HoverTarget;
#define CFG ((L04_HoverCfg *)g_hover_config)
#define I(o) (*(s32 *)(st + (o)))

#define SPAWN(id, a, b) { float r = math_random_angle(); vec_build_spherical_offset(dir->f, 0.083333336f, r, math_random_float_range(0.78539824f, 1.5707965f)); add_vectors(&v80, dir, &v50); debris_spawn(object, id, (Vec *)((u8 *)object + 0x10), (u8 *)object + 0xF0, 0, 0, dir, tag, tag, a, b); }

/* Hover board physics for the rider: steering, speed, landing and crash handling. */
void hoverboard_update_rider_physics(Moby *object, HoverbikeRacerVars *st)
{
    Vec scratch, hit_point, burst_velocity, v50, start_position, v70, v80, v90, spray_pos_a, spray_pos_b, spray_velocity, sparkle_pos_b, sparkle_pos_a, wake_pos;
    int hit_kind, wall_hit, normal_speed_control, debug_flag;
    float ground_height, height_above_ground, turn_limit, speed, speed_ratio, damping_factor, damping, x;

    hit_kind = 0;
    start_position.q = *(VecQuad *)object->position;
    ground_height = coll_probe_ground_height_below(object->position, 0, 0.5f);
    height_above_ground = object->position[2] - ground_height;
    if ((GetCollHitMaterial() != 0 || st->is_airborne != 0) && snd_is_voice_playing_for_owner(object, st->slide_voice) != 0) {
        { int h = st->slide_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->slide_voice = -1; }
    }
    if (object->state == 3) hoverbike_update_route_steering(object, st);
    if (object->command == 5) {
        if (object->state != 3) {
            pad_clamp_stick_to_unit_range(&scratch, st->stick_input, 0.12f);
            g_hero.motion.move_yaw = FastAddRotations(CFG->f158,
                                       fast_arc_tan(math_fabs(scratch.f[1]), scratch.f[0]));
        } else {
            float t = fast_arc_tan(st->route_point[0] - object->position[0], st->route_point[1] - object->position[1]);
            (g_hero.motion.move_yaw) = t;
            if (st->stuck_frames >= 11) (g_hero.motion.move_yaw) = FastAddRotations(t, (float)*(s32 *)(&st->stuck_frames) * 0.01f);
        }
        normal_speed_control = 1;
        if (st->is_drift_ready != 0 && st->unk_4D8 == 0) {
            normal_speed_control = 0;
            ApproachValue(&st->speed, 0.050000004f, 0.0030555557f);
        } else {
            if (GetCollHitMaterial() == 0 && st->is_airborne == 0) {
                u8 *s0;
                float yaw, z;
                if (st->speed > 0.19166668f) {
                    normal_speed_control = 0;
                    ApproachValue(&st->speed, 0.19166668f, 0.0031944446f);
                }
                st->start_delay = 0;
                FastVecScale(&v70, object->rot_rows, 0.95f);
                s0 = object->rot_rows[1];
                FastVecScale(&v80, s0, 0.45f);
                FastVecScale(&v90, s0, -0.45f);
                moby_transform_joint_to_world(object, 0, &spray_pos_a);
                FastVecAdd(&spray_pos_a, &spray_pos_a, &v70);
                FastVecAdd(&spray_pos_a, &spray_pos_a, &v80);
                z = ground_height - 0.25f;
                spray_pos_a.f[2] = ground_height;
                part_spawn_impact_smoke_and_sparks(&spray_pos_a, 1, 0, z, st->speed);
                moby_transform_joint_to_world(object, 1, &spray_pos_b);
                FastVecAdd(&spray_pos_b, &spray_pos_b, &v70);
                FastVecAdd(&spray_pos_b, &spray_pos_b, &v90);
                spray_pos_b.f[2] = ground_height;
                part_spawn_impact_smoke_and_sparks(&spray_pos_b, 1, 0, z, st->speed);
                qcopy(&sparkle_pos_b, &spray_pos_b);
                qcopy(&sparkle_pos_a, &spray_pos_a);
                yaw = object->rot[2];
                spray_velocity.f[0] = FastCos(yaw) * math_random_float_range(0.031666666f, 0.06666667f);
                spray_velocity.f[1] = FastSin(yaw) * math_random_float_range(0.031666666f, 0.06666667f);
                spray_velocity.f[2] = st->speed * 0.5f;
                if (math_random_int_below(FloatToInt(1.0f / st->speed) - 1) == 0) {
                    if (st->speed >= 0.1f) {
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
                if (st->speed <= 0.1f && math_random_int_below(2) == 0) {
                    FastVecScale(&v70, object->rot_rows, 0.5f);
                    FastVecAdd(&wake_pos, object->position, &v70);
                    wake_pos.f[2] = ground_height;
                    part_spawn_ripple(&wake_pos, 0, 0x40645050, 0.8f, 14700.0f);
                }
                if (snd_is_voice_playing_for_owner(object, st->slide_voice) == 0 && object->state != 3) {
                    st->slide_voice = PlayMobySound(0x10, 4, object);
                    if (height_above_ground < 0.5f) PlayMobySound(6, 0, object);
                }
            }
        }
        if (GetCollHitMaterial() == 7 && st->is_airborne == 0) {
            if (g_race_bike_mode == 0) PlayMobySound(0x11, 0, object);
            if (snd_is_voice_playing_for_owner(object, st->water_voice) == 0) st->water_voice = PlayMobySound(0x12, 4, object);
            if (snd_is_voice_playing_for_owner(object, st->water_voice_2) == 0) st->water_voice_2 = PlayMobySound(0x13, 4, object);
            g_race_bike_mode = 1;
        } else {
            { int h = st->water_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->water_voice = -1; }
            { int h = st->water_voice_2; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->water_voice_2 = -1; }
            g_race_bike_mode = 0;
        }
        if (normal_speed_control) {
            if ((g_pad_pressed_flags & 0x40) || object->state == 3) {
                math_spring_float_to_goal(&st->speed, &st->speed_change, 0.33333334f,
                              g_race_bike_mode != 0 ? 0.011f : 0.022f, 0.5f,
                              g_race_bike_mode != 0 ? 0.013888889f : 0.027777778f);
            } else {
                ApproachValue(&st->speed, 0.050000004f, 0.0027777778f);
            }
        }
        speed = st->speed + st->boost_speed;
    } else {
        speed = 0.0f;
    }
    speed_ratio = st->speed * 3.0f;
    damping = 0.016f;
    if (speed_ratio > 1.0f) speed_ratio = 1.0f;
    turn_limit = math_lerp_float(0.05817765f, st->unk_338 != 0 ? 0.01658063f : 0.021816619f, speed_ratio);
    damping_factor = (1.0f - speed_ratio) + 1.0f;
    if (damping_factor > 1.9f) damping_factor = 1.9f;
    if (g_race_bike_mode != 0) {
        damping_factor = 2.75f;
        turn_limit = turn_limit * 1.25f;
    }
    if (st->bomb != 0) {
        damping_factor = 4.0f;
        turn_limit = turn_limit * st->turn_scale;
    }
    damping = damping_factor * damping;
    if (object->command == 5) {
        if (object->state != 3) turn_limit = turn_limit * g_hero.stick_magnitude;
        if (turn_limit < 0.000029088826f) turn_limit = 0.000029088826f;
        math_approach_with_velocity(&object->rot[2], (g_hero.motion.move_yaw), &st->yaw_change, damping, 0.3f, turn_limit, 0);
    }
    if (g_race_bike_mode != 0) {
        if (st->push_frames != 0 && st->push_is_added != 0) {
            FastVecScale(&scratch, st->push_velocity, (float)*(s32 *)(&st->push_frames) * 0.025f);
            FastVecSub(st->velocity, st->velocity, &scratch);
            st->push_is_added = 0;
        }
        vec_build_spherical_offset(scratch.f, speed, object->rot[2], 0.0f);
        FastVecScale(&scratch, &scratch, 0.025f);
        FastVecAdd(st->velocity, st->velocity, &scratch);
        vec_clamp_length(st->velocity, speed);
    } else {
        vec_build_spherical_offset(st->velocity, speed, object->rot[2], 0.0f);
        vec_clamp_length(st->velocity, speed);
        qcopy(&scratch, object->rot_rows[1]);
        vec_scale_to_length(scratch.f, scratch.f, st->speed * (st->yaw_change * -1.75f));
        FastVecAdd(st->velocity, st->velocity, &scratch);
    }
    if (fast_dec_word_timer(&st->push_frames) == 0) {
        extern int g_hoverboard_debug_flag;
        FastVecScale(&scratch, st->push_velocity, (float)*(s32 *)(&st->push_frames) * 0.025f);
        FastVecAdd(st->velocity, st->velocity, &scratch);
        *(s32 *)(((u8 *)st) + 0x71C) = 1;
        debug_flag = g_hoverboard_debug_flag;
    } else {
        debug_flag = g_hoverboard_debug_flag;
    }
    if (debug_flag != 0) qcopy(&g_hover_debug_quad, &scratch);
    bike_compute_target_height(object, st, height_above_ground, 0.2f, 0.23f, 12.0f, 0.1f);
    if (height_above_ground > 0.44f) {
        st->is_airborne = 1;
        st->air_frames = st->air_frames + 1;
    } else {
        if (st->is_airborne != 0 && st->air_frames >= 13 && st->fall_speed < 0.0f && GetCollHitMaterial() != 0) {
            if (st->air_frames >= 46) {
                FastVecScale(&hit_point, st->last_velocity, 0.5f);
                add_vectors(&v70, &hit_point, object->position);
                burst_velocity.q = *(VecQuad *)(st->last_velocity);
                hit_point.f[2] = object->position[2];
                burst_velocity.f[2] = 0.016666668f;
                FastVecScale(&burst_velocity, &burst_velocity, 0.85f);
                part_spawn_spark_and_smoke_burst(&hit_point, &burst_velocity, 0, object, st->speed);
                part_l04_spawn_burst(&hit_point, &burst_velocity, 8, 1);
                if (object->state != 3) {
                    { int h = st->scrape_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->scrape_voice = -1; }
                    st->scrape_voice = PlayMobySound(4, 4, object);
                    st->scrape_sound = 4;
                    st->scrape_frames = 15;
                }
            }
            if (st->is_landing == 0 && GetCollHitMaterial() != 5) {
                float sink;
                if (st->fall_speed > -0.05f) st->fall_speed = -0.05f;
                sink = st->fall_speed;
                x = 1.0f - (sink + 0.35f) * 2.857143f;
                if (x > 1.0f) x = 1.0f;
                if (x < 0.0f) x = 0.0f;
                st->landing_frames = (int)(x * 5.0f) + 15;
                if (x < 0.5f) x = 0.5f;
                st->is_landing = 1;
                st->landing_pitch = x * 0.06f;
                st->last_velocity[2] = sink * -0.3f;
            }
        }
        st->is_airborne = 0;
        st->air_frames = 0;
    }
    x = object->rot[0];
    if (st->is_landing != 0) {
        object->rot[1] = object->rot[1] + st->landing_pitch;
        fast_dec_word_timer(&st->landing_frames);
        if (st->landing_frames == 0) st->is_landing = 0;
    } else if (st->is_airborne == 0) {
        vec_scale_to_length(st->up, g_hover_direction_vec, 1.0f);
        mat_aim_with_spring(object->rot_rows, object->rot, &st->tilt_change, st->up, 0.03f, 0.3f, 0.0f);
    } else {
        vec_build_spherical_offset(st->up, 1.0f, FastAddRotations(object->rot[2], 3.1415927f), 0.99483776f);
        mat_aim_with_spring(object->rot_rows, object->rot, &st->tilt_change, st->up, 0.03f, 0.3f, 0.0f);
    }
    object->rot[0] = x;
    math_step_angle_offset(object, st, 0.15f, 0.004f);
    *(VecQuad *)(st->last_velocity) = *(VecQuad *)(st->velocity);
    st->fall_speed = st->last_velocity[2];
    {
    int result = ResolveVehicleMovementCollisions(object, object->position, st->velocity, st->last_velocity, &hit_point, &v50, st->up, &hit_kind, 1, &wall_hit,
                                   st->speed + st->boost_speed, st->moved, 0.16666667f, st->move.clearance, st->move.radius);
    if (result != 0) {
        if (g_race_bike_mode != 0) FastVecScale(st->velocity, st->velocity, 0.85f);
        if (wall_hit != 0)
            st->wall_frames = st->wall_frames + 1;
        else
            st->wall_frames = 0;
        switch (result) {
        case 1:
            if (st->linked_moby != -1) {
                u8 *target = g_moby_l04_pool + (st->linked_moby << 8);
                float a = fast_subtract_rotations(object->rot[2], fast_arc_tan(hit_point.f[0] - object->position[0], hit_point.f[1] - object->position[1]));
                int dir;
                if (a > 0.52359885f && a < 2.617994f) {
                    dir = 3;
                } else {
                    dir = 5;
                    if (a < -0.52359885f && a > -2.617994f) dir = 4;
                }
                if (st->rider_lean_frames != 0 && st->rider_lean_anim == dir) {
                    st->rider_lean_frames = 30;
                } else {
                    st->rider_lean_frames = 30;
                    st->rider_lean_anim = dir;
                    anim_start_blended(target, dir, 3, 3);
                }
            }
            switch (hit_kind) {
            case 0:
                if (object->state != 3) {
                    if (st->scrape_sound != 4) {
                        { int h = st->scrape_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->scrape_voice = -1; }
                        st->scrape_voice = PlayMobySound(4, 4, object);
                        st->scrape_sound = 4;
                        st->scrape_frames = 15;
                    } else {
                        st->scrape_frames = 15;
                    }
                }
                break;
            case 1:
                if (object->state != 3) {
                    if (st->scrape_sound != 5) {
                        { int h = st->scrape_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->scrape_voice = -1; }
                        st->scrape_voice = PlayMobySound(5, 4, object);
                        st->scrape_sound = 5;
                        st->scrape_frames = 15;
                    } else {
                        st->scrape_frames = 15;
                    }
                }
                break;
            case 2:
                if (object->state != 3) PlayMobySound(2, 0, object);
                break;
            case 3:
                if (st->unk_4D8 == 0) st->speed = st->speed * 0.25f;
                break;
            }
            hit_point.f[2] = object->position[2] + 0.05f;
            part_spawn_spark_and_smoke_burst(&hit_point, (Vec *)(st->velocity), hit_kind, object, st->speed);
            break;
        case 2:
            if (st->unk_4D8 == 0) {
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
                    SpawnExplosion(object->position, 0.666f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 20.0f);
                    moby_trail_end(st->trail.pos);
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
                    if (st->linked_moby != -1) {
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
        st->stuck_frames = 0;
    }
    }
    FastVecSub(&scratch, &start_position, object->position);
    scratch.i[2] = 0;
    st->moved = FastVecLength(&scratch);
    if (st->moved < 0.01f) st->stuck_frames = st->stuck_frames + 1;
    {
        VecQuad q = *(VecQuad *)object->position;
        *(VecQuad *)&g_hero.motion = q;
        *(VecQuad *)g_hero.motion.rot = *(VecQuad *)object->rot;
        Hero_ProbeGround(q);
    }
}
