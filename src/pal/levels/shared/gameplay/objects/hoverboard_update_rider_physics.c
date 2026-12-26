#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/particles.h"
/* hoverboard_update_rider_physics_pal, the PAL copy of hoverboard_update_rider_physics: the same C, where rename hoverbike_update_route_steering becomes hoverbike_update_route_steering_pal; rename part_spawn_sparkle becomes part_spawn_sparkle_pal; rename bike_compute_target_height becomes bike_compute_target_height_pal; rename part_spawn_spark_and_smoke_burst becomes part_spawn_spark_and_smoke_burst_pal; rename part_l04_spawn_burst becomes part_l04_spawn_burst_pal; rename ResolveVehicleMovementCollisions becomes resolve_vehicle_movement_collisions_pal; rename anim_start_blended becomes anim_start_blended_pal; rename SpawnExplosion becomes SpawnExplosion_pal; rename debris_spawn becomes debris_spawn_pal; scale (int)(x * 5.0f) + 2; lit 15 becomes 12; lit 15 becomes 12. */
/* hoverboard_update_rider_physics_pal: hover board physics for the rider (Barlow, Joba). A unit of its own for
 * -G8, -g, -frac2-hazard-labels and -frac2-frame-pointer-liveness (config/cflags.txt). The hazard
 * option puts the 00414AD8 bc1f target on the nop at 00414BF8, as retail. Without the liveness
 * option flow keeps $fp live after reload and reorg annuls the slot of the branch at 004147A8
 * (bnel where retail has bne, same slot `addiu $fp,$s7,0x10`; docs/COMPILER-NOTES.md).
 * g_race_bike_mode and g_hoverboard_debug_flag are sda ($gp); *(float *)g_hero.motion.move_yaw and g_pad_state.held are NOT_SDA (absolute);
 * g_moby_l04_pool is plain (unsplit -G8 macro load); g_effect_default_params is MACRO_ADDR (unsplit la).
 * Source notes:
 *  - x is one float reused for the sink factor, the saved object->rot[0] and the case-2 pitch (all retail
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
#include "structs/pad.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/hoverbike_racer.h"

extern u8 g_hover_config[];
extern u8 g_hover_target_buffer[];
extern VecQuad g_hover_debug_quad;
extern int g_hoverboard_debug_flag __attribute__((sda));
extern int g_race_bike_mode __attribute__((sda));
extern u8 *g_moby_l04_pool;
extern float g_hover_direction_vec[];
extern char g_effect_default_params[] MACRO_ADDR;
extern void hoverbike_update_route_steering_pal(u8 *, u8 *);
extern void part_spawn_impact_smoke_and_sparks(Vec4 *, int, int, float, float);
extern void *part_spawn_sparkle_pal(void *, void *, u32, float);
extern void bike_compute_target_height_pal(u8 *, u8 *, float, float, float, float, float);
extern void part_spawn_spark_and_smoke_burst_pal(Vec4 *, Vec4 *, int, u8 *, float);
extern void part_l04_spawn_burst_pal(Vec4 *, Vec4 *, int, int);
extern void mat_aim_with_spring(void *, void *, void *, void *, float, float, float);
extern void math_step_angle_offset(void *, void *, float, float);
extern int resolve_vehicle_movement_collisions_pal(u8 *, u8 *, u8 *, u8 *, Vec4 *, Vec4 *, u8 *, int *, int, int *,
                             float, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void * SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void * debris_spawn_pal(u8 *, int, Vec4 *, u8 *, int, int, Vec4 *, char *, char *, float, float);
extern void Hero_ProbeGround(VecQuad);
typedef struct { u8 pad000[0x158]; float unk_158; u8 pad15C[4]; float unk_160; u8 pad164[4]; int unk_168; int unk_16C;
                 u8 pad170[0x10]; float unk_180; u8 pad184[4]; int unk_188; } L04_HoverCfg;
typedef struct { u8 pad00[0x40]; float v[4]; } L04_HoverTarget;
#define I(o) (*(s32 *)(st + (o)))

#define SPAWN(id, a, b) { float r = math_random_angle(); vec_build_spherical_offset(dir->f, 0.10000001f, r, math_random_float_range(0.78539824f, 1.5707965f)); add_vectors(&vec_80, dir, &vec_50); debris_spawn_pal(object, id, (Vec4 *)((u8 *)object + 0x10), (u8 *)object + 0xF0, 0, 0, dir, tag, tag, a, b); }

/* Hover board physics for the rider: steering, speed, landing and crash handling. */
void hoverboard_update_rider_physics_pal(Moby *object, HoverbikeRacerVars *st)
{
    Vec4 vec_20, vec_30, vec_40, vec_50, start, vec_70, vec_80, vec_90, vec_A0, vec_B0, vec_C0, vec_D0, vec_E0, vec_F0;
    int flag, flag2, idle, dbg;
    float ground, height, limit, speed, grip, factor, damping, x;

    flag = 0;
    start.q = *(VecQuad *)object->position;
    ground = coll_probe_ground_height_below(object->position, 0, 0.5f);
    height = object->position[2] - ground;
    if ((GetCollHitMaterial() != 0 || st->is_airborne != 0) && snd_is_voice_playing_for_owner(object, st->slide_voice) != 0) {
        { int h = st->slide_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->slide_voice = -1; }
    }
    if (object->state == 3) hoverbike_update_route_steering_pal(object, st);
    if (object->command == 5) {
        if (object->state != 3) {
            pad_clamp_stick_to_unit_range(&vec_20, st->stick_input, 0.1728f);
            g_hero.motion.move_yaw = FastAddRotations(((L04_HoverCfg *)g_hover_config)->unk_158,
                                       fast_arc_tan(math_fabs(vec_20.f[1]), vec_20.f[0]));
        } else {
            float t = fast_arc_tan(st->route_point[0] - object->position[0], st->route_point[1] - object->position[1]);
            g_hero.motion.move_yaw = t;
            if (st->stuck_frames >= 9) g_hero.motion.move_yaw = FastAddRotations(t, (float)*(s32 *)(&st->stuck_frames) * 0.01f);
        }
        idle = 1;
        if (st->is_drift_ready != 0 && st->unk_4D8 == 0) {
            idle = 0;
            ApproachValue(&st->speed, 0.060000002f, 0.0044f);
        } else {
            if (GetCollHitMaterial() == 0 && st->is_airborne == 0) {
                u8 *axis_ptr;
                float yaw, z;
                if (st->speed > PAL_SPEED(PER_SEC(11.5f))) {
                    idle = 0;
                    ApproachValue(&st->speed, PAL_SPEED(PER_SEC(11.5f)), 0.0046f);
                }
                st->start_delay = 0;
                FastVecScale(&vec_70, object->rot_rows, 0.95f);
                axis_ptr = object->rot_rows[1];
                FastVecScale(&vec_80, axis_ptr, 0.45f);
                FastVecScale(&vec_90, axis_ptr, -0.45f);
                moby_transform_joint_to_world(object, 0, &vec_A0);
                FastVecAdd(&vec_A0, &vec_A0, &vec_70);
                FastVecAdd(&vec_A0, &vec_A0, &vec_80);
                z = ground - 0.25f;
                vec_A0.f[2] = ground;
                part_spawn_impact_smoke_and_sparks(&vec_A0, 1, 0, z, st->speed);
                moby_transform_joint_to_world(object, 1, &vec_B0);
                FastVecAdd(&vec_B0, &vec_B0, &vec_70);
                FastVecAdd(&vec_B0, &vec_B0, &vec_90);
                vec_B0.f[2] = ground;
                part_spawn_impact_smoke_and_sparks(&vec_B0, 1, 0, z, st->speed);
                qcopy(&vec_D0, &vec_B0);
                qcopy(&vec_E0, &vec_A0);
                yaw = object->rot[2];
                vec_C0.f[0] = FastCos(yaw) * math_random_float_range(PAL_SPEED(PER_SEC_SQ(114)), PAL_SPEED(PER_SEC(4)));
                vec_C0.f[1] = FastSin(yaw) * math_random_float_range(PAL_SPEED(PER_SEC_SQ(114)), PAL_SPEED(PER_SEC(4)));
                vec_C0.f[2] = st->speed * 0.5f;
                if (math_random_int_below(FloatToInt(1.0f / st->speed) - 1) == 0) {
                    if (st->speed >= 0.1f) {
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
                if (st->speed <= 0.1f && math_random_int_below(2) == 0) {
                    FastVecScale(&vec_70, object->rot_rows, 0.5f);
                    FastVecAdd(&vec_F0, object->position, &vec_70);
                    vec_F0.f[2] = ground;
                    part_spawn_ripple(&vec_F0, 0, 0x40645050, 0.8f, 14700.0f);
                }
                if (snd_is_voice_playing_for_owner(object, st->slide_voice) == 0 && object->state != 3) {
                    st->slide_voice = PlayMobySound(0x10, 4, object);
                    if (height < 0.5f) PlayMobySound(6, 0, object);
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
        if (idle) {
            if ((g_pad_state.held & PAD_CROSS) || object->state == 3) {
                math_spring_float_to_goal(&st->speed, &st->speed_change, PAL_SPEED(PER_SEC(20)),
                              g_race_bike_mode != 0 ? PAL_ACCEL(0.011f) : PAL_ACCEL(0.022f), PAL_ACCEL(0.5f),
                              g_race_bike_mode != 0 ? PAL_ACCEL(PER_SEC_SQ(50)) : PAL_ACCEL(PER_SEC_SQ(100)));
            } else {
                ApproachValue(&st->speed, 0.060000002f, PAL_ACCEL(PER_SEC_SQ(10)));
            }
        }
        speed = st->speed + st->boost_speed;
    } else {
        speed = 0.0f;
    }
    grip = st->speed * 2.4999998f;
    damping = PAL_ACCEL(0.016f);
    if (grip > 1.0f) grip = 1.0f;
    limit = math_lerp_float(0.06981318f, st->unk_338 != 0 ? PAL_SPEED(DEG_PER_SEC(57)) : PAL_SPEED(DEG_PER_SEC(75)), grip);
    factor = (1.0f - grip) + 1.0f;
    if (factor > 1.9f) factor = 1.9f;
    if (g_race_bike_mode != 0) {
        factor = 2.75f;
        limit = limit * 1.25f;
    }
    if (st->bomb != 0) {
        factor = 4.0f;
        limit = limit * st->turn_scale;
    }
    damping = factor * damping;
    if (object->command == 5) {
        if (object->state != 3) limit = limit * g_hero.stick_magnitude;
        if (limit < PAL_SPEED(PER_SEC(DEG(0.1f)))) limit = PAL_SPEED(PER_SEC(DEG(0.1f)));
        math_approach_with_velocity(&object->rot[2], g_hero.motion.move_yaw, &st->yaw_change, damping, PAL_ACCEL(0.3f), limit, 0);
    }
    if (g_race_bike_mode != 0) {
        if (st->push_frames != 0 && st->push_is_added != 0) {
            FastVecScale(&vec_20, st->push_velocity, (float)*(s32 *)(&st->push_frames) * 0.030303031f);
            FastVecSub(st->velocity, st->velocity, &vec_20);
            st->push_is_added = 0;
        }
        vec_build_spherical_offset(vec_20.f, speed, object->rot[2], 0.0f);
        FastVecScale(&vec_20, &vec_20, 0.025f);
        FastVecAdd(st->velocity, st->velocity, &vec_20);
        vec_clamp_length(st->velocity, speed);
    } else {
        vec_build_spherical_offset(st->velocity, speed, object->rot[2], 0.0f);
        vec_clamp_length(st->velocity, speed);
        qcopy(&vec_20, object->rot_rows[1]);
        vec_scale_to_length(vec_20.f, vec_20.f, st->speed * (st->yaw_change * -1.75f));
        FastVecAdd(st->velocity, st->velocity, &vec_20);
    }
    if (fast_dec_word_timer(&st->push_frames) == 0) {
        extern int g_hoverboard_debug_flag;
        FastVecScale(&vec_20, st->push_velocity, (float)*(s32 *)(&st->push_frames) * 0.030303031f);
        FastVecAdd(st->velocity, st->velocity, &vec_20);
        *(s32 *)(((u8 *)st) + 0x71C) = 1;
        dbg = g_hoverboard_debug_flag;
    } else {
        dbg = g_hoverboard_debug_flag;
    }
    if (dbg != 0) qcopy(&g_hover_debug_quad, &vec_20);
    bike_compute_target_height_pal(object, st, height, 0.2f, 0.23f, 12.0f, 0.1f);
    if (height > 0.44f) {
        st->is_airborne = 1;
        st->air_frames = st->air_frames + 1;
    } else {
        if (st->is_airborne != 0 && st->air_frames >= 11 && st->fall_speed < 0.0f && GetCollHitMaterial() != 0) {
            if (st->air_frames >= 38) {
                FastVecScale(&vec_30, st->last_velocity, 0.75f);
                add_vectors(&vec_70, &vec_30, object->position);
                vec_40.q = *(VecQuad *)st->last_velocity;
                vec_30.f[2] = object->position[2];
                vec_40.f[2] = PAL_ACCEL(PER_SEC_SQ(50));
                FastVecScale(&vec_40, &vec_40, 0.85f);
                part_spawn_spark_and_smoke_burst_pal(&vec_30, &vec_40, 0, object, st->speed);
                part_l04_spawn_burst_pal(&vec_30, &vec_40, 8, 1);
                if (object->state != 3) {
                    { int h = st->scrape_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->scrape_voice = -1; }
                    st->scrape_voice = PlayMobySound(4, 4, object);
                    st->scrape_sound = 4;
                    st->scrape_frames = 12;
                }
            }
            if (st->is_landing == 0 && GetCollHitMaterial() != 5) {
                float sink;
                if (st->fall_speed > -0.05f) st->fall_speed = -0.05f;
                sink = st->fall_speed;
                x = 1.0f - (sink + 0.35f) * 2.857143f;
                if (x > 1.0f) x = 1.0f;
                if (x < 0.0f) x = 0.0f;
                st->landing_frames = PAL_FRAMES((int)(x * 5.0f) + 15);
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
        vec_build_spherical_offset(st->up, 1.0f, FastAddRotations(object->rot[2], PI), DEG(57));
        mat_aim_with_spring(object->rot_rows, object->rot, &st->tilt_change, st->up, 0.03f, 0.3f, 0.0f);
    }
    object->rot[0] = x;
    math_step_angle_offset(object, st, 0.15f, 0.004f);
    vec_copy(st->last_velocity, st->velocity);
    st->fall_speed = st->last_velocity[2];
    {
    int result = resolve_vehicle_movement_collisions_pal(object, object->position, st->velocity, st->last_velocity, &vec_30, &vec_50, st->up, &flag, 1, &flag2,
                                   st->speed + st->boost_speed, st->moved, PAL_SPEED(PER_SEC(10)), st->move.clearance, st->move.radius);
    if (result != 0) {
        if (g_race_bike_mode != 0) FastVecScale(st->velocity, st->velocity, 0.85f);
        if (flag2 != 0)
            st->wall_frames = st->wall_frames + 1;
        else
            st->wall_frames = 0;
        switch (result) {
        case 1:
            if (st->linked_moby != -1) {
                u8 *target = g_moby_l04_pool + (st->linked_moby << 8);
                float a = fast_subtract_rotations(object->rot[2], fast_arc_tan(vec_30.f[0] - object->position[0], vec_30.f[1] - object->position[1]));
                int dir;
                if (a > DEG(30) && a < DEG(150)) {
                    dir = 3;
                } else {
                    dir = 5;
                    if (a < -DEG(30) && a > -DEG(150)) dir = 4;
                }
                if (st->rider_lean_frames != 0 && st->rider_lean_anim == dir) {
                    st->rider_lean_frames = 25;
                } else {
                    st->rider_lean_frames = 25;
                    st->rider_lean_anim = dir;
                    anim_start_blended_pal(target, dir, 3, 2);
                }
            }
            switch (flag) {
            case 0:
                if (object->state != 3) {
                    if (st->scrape_sound != 4) {
                        { int h = st->scrape_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->scrape_voice = -1; }
                        st->scrape_voice = PlayMobySound(4, 4, object);
                        st->scrape_sound = 4;
                        st->scrape_frames = 12;
                    } else {
                        st->scrape_frames = 12;
                    }
                }
                break;
            case 1:
                if (object->state != 3) {
                    if (st->scrape_sound != 5) {
                        { int h = st->scrape_voice; if (h != -1) { VoicePoolRow *e = VOICE_ROW(h); if ((u8 *)e->voice.moby == object && e->voice.state != VOICE_FREE) snd_stop_voice(h); } st->scrape_voice = -1; }
                        st->scrape_voice = PlayMobySound(5, 4, object);
                        st->scrape_sound = 5;
                        st->scrape_frames = 12;
                    } else {
                        st->scrape_frames = 12;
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
            vec_30.f[2] = object->position[2] + 0.05f;
            part_spawn_spark_and_smoke_burst_pal(&vec_30, (Vec4 *)st->velocity, flag, object, st->speed);
            break;
        case 2:
            if (st->unk_4D8 == 0) {
                if (object->state != 3) {
                    char *tag;
                    Vec4 *dir;
                    racer_release_sound_handles(object, st);
                    ((L04_HoverCfg *)g_hover_config)->unk_188 = 0x4b;
                    ((L04_HoverCfg *)g_hover_config)->unk_168 = 0x32;
                    ((L04_HoverCfg *)g_hover_config)->unk_160 = 0.2f;
                    ((L04_HoverCfg *)g_hover_config)->unk_180 = 0.1f;
                    tag = g_effect_default_params;
                    ((L04_HoverCfg *)g_hover_config)->unk_16C = 0;
                    actuator_play_pattern(0x1C);
                    SpawnExplosion_pal(object->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.666f, 20.0f, 1, 1, 0, 0);
                    moby_trail_end(st->trail.pos);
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
                    if (st->linked_moby != -1) {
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
                                hit_angle = FastAddRotations(fast_arc_tan(hit->v[0], hit->v[1]), PI);
                                FastDiffRots(fast_arc_tan(vec_80.f[0], vec_80.f[1]), hit_angle);
                                if (x > DEG(70)) height = 0.0f;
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
    FastVecSub(&vec_20, &start, object->position);
    vec_20.i[2] = 0;
    st->moved = FastVecLength(&vec_20);
    if (st->moved < 0.01f) st->stuck_frames = st->stuck_frames + 1;
    {
        VecQuad q = *(VecQuad *)object->position;
        *(VecQuad *)&g_hero.motion = q;
        vec_copy(g_hero.motion.rot, object->rot);
        Hero_ProbeGround(q);
    }
}
