/* func_PAL_L00_00419448, the PAL copy of func_L00_00414540: the same C, where the per-frame steps 1/60
 * become 1/50, frame counts pass through the 50 Hz scale ((x) * 5 + 2) / 6, and the two fixed-count
 * loops count up. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartSpawnExplosionBurstWithDriftVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
} PartSpawnExplosionBurstWithDriftVars;

typedef int Quad __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct { u8 pad[0x140]; float target[4]; } CameraView;
typedef struct { u8 pad[0xD4]; u8 *sparkColors; u8 pad2[0x98]; u8 *fireColors; } EffectTables;

extern float g_explosion_burst_inner_scale __attribute__((sda));
extern float g_explosion_burst_outer_scale __attribute__((sda));
extern int g_explosion_burst_flash_life __attribute__((sda));
extern float g_default_vector[4] MACRO_ADDR;
extern CameraView g_camera_l00_state;
extern EffectTables g_part_tex_l00_by_type;

extern u8 *part_spawn_gravity_fade(void *, void *, int, int, int, int, int, float, float, float, int);
extern float fast_arc_tan(float, float);
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern u8 *part_spawn_fading_drift(void *, void *, int, int, int, int, int, float, float, float, int);
extern void FastVecScale(void *, void *, float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern u8 *part_spawn_trail_2(void *, void *, int, float);
extern char *part_spawn_shockwave_ring(void *, void *, void *, int, int, int, int, int, float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, int, int, int, int, int, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern u8 *SpawnSpinningSparkParticle(void *, float, float, int, void *, int, int, float, float);
extern float IntToFloat(int);

/* Sets off an explosion with fire, sparks, smoke and a shockwave. All the pieces also drift with the given speed (PAL: 50 Hz speeds and lifetimes). */
void part_spawn_explosion_burst_with_drift_pal(Moby *object, void *unused, float *drift)
{
    Vec4 position;
    Vec4 velocity;
    Vec4 rotation;
    PartSpawnExplosionBurstWithDriftVars *state = object->pvars;
    float inner, outer, angle, speed;
    u8 *effect;
    int core_idx, glow_idx, bright_idx, large_idx, small_idx, debris_idx, smoke_idx, sign;

    inner = g_explosion_burst_inner_scale * state->unk_14 * 210000.0f;
    outer = g_explosion_burst_outer_scale * state->unk_14 * 210000.0f;
    {
        effect = part_spawn_gravity_fade(object->position, drift, (g_explosion_burst_flash_life * 5 + 2) / 6, 0xF78E38, 0, 100, 0, inner, outer, 0.0f, 0);
        if (effect)
            effect[2] = g_part_tex_l00_by_type.fireColors[0];
    }
    {
        effect = part_spawn_gravity_fade(object->position, drift, (g_explosion_burst_flash_life * 5 + 2) / 6, 0xF76300, 0, 100, 0, inner, outer, 0.0f, 0);
        if (effect)
            effect[2] = g_part_tex_l00_by_type.fireColors[0];
    }
    for (core_idx = 0; core_idx < 2; core_idx++) {
        {
            effect = part_spawn_gravity_fade(object->position, drift, (g_explosion_burst_flash_life * 5 + 2) / 6, 0xF78E38, 0, 127, 0, inner, outer, 0.0f, 0);
            if (effect)
                effect[2] = g_part_tex_l00_by_type.fireColors[5];
        }
    }
    for (glow_idx = 0; glow_idx < 2; glow_idx++) {
        {
            effect = part_spawn_gravity_fade(object->position, drift, (g_explosion_burst_flash_life * 5 + 2) / 6, 0xF78E38, 0, 127, 0, inner, outer, 0.0f, 0);
            if (effect)
                effect[2] = g_part_tex_l00_by_type.fireColors[6];
        }
    }
    for (bright_idx = 0; bright_idx < state->unk_20; bright_idx++) {
        float heading, angle, size, speed;
        int lifetime, phase;
        heading = fast_arc_tan(g_camera_l00_state.target[0] - object->position[0], g_camera_l00_state.target[1] - object->position[1]);
        phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        lifetime = math_random_int_range(30, 50);
        position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        size = math_random_float_range(0.6f, 1.0f) * state->unk_14;
        speed = math_random_float_range(9.0f, 12.0f) * state->unk_14;
        angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
        velocity[0] = FastCos(angle) * 0.020000001f * speed;
        velocity[1] = FastSin(angle) * 0.020000001f * speed;
        velocity[2] = 0.0f;
        speed = math_random_float_range(0.0f, 12.0f) * state->unk_14;
        velocity[2] = speed * 0.020000001f;
        FastVecAdd(velocity, velocity, drift);
        part_spawn_fading_drift(position, velocity, (lifetime * 5 + 2) / 6, 0xFF7F40, phase, 127, 127, size * 210000.0f, state->unk_14 * 2100.0f, 0.00584f, 1);
        {
            u8 *effect = part_spawn_fading_drift(position, velocity, (lifetime * 5 + 2) / 6, 0xFF2000, -(phase * 2), 48, 48, size * 1260000.0f, state->unk_14 * 4200.0f, 0.00584f, 0);
            if (effect)
                effect[2] = g_part_tex_l00_by_type.sparkColors[0];
        }
    }
    for (large_idx = 0; large_idx < state->unk_24; large_idx++) {
        float heading, angle, size, speed;
        int lifetime, phase;
        heading = fast_arc_tan(g_camera_l00_state.target[0] - object->position[0], g_camera_l00_state.target[1] - object->position[1]);
        phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        lifetime = math_random_int_range(30, 50);
        position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        size = math_random_float_range(0.75f, 1.5f) * state->unk_14;
        speed = math_random_float_range(9.0f, 12.0f) * state->unk_14;
        angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
        velocity[0] = FastCos(angle) * 0.020000001f * speed;
        velocity[1] = FastSin(angle) * 0.020000001f * speed;
        velocity[2] = 0.0f;
        speed = math_random_float_range(0.0f, 12.0f) * state->unk_14;
        velocity[2] = speed * 0.020000001f;
        FastVecAdd(velocity, velocity, drift);
        part_spawn_fading_drift(position, velocity, (lifetime * 5 + 2) / 6, 0xFF8F00, phase, 127, 127, size * 210000.0f, state->unk_14 * 2100.0f, 0.00584f, 5);
    }
    for (small_idx = 0; small_idx < state->unk_28; small_idx++) {
        float heading, angle, size, speed;
        int lifetime, phase;
        heading = fast_arc_tan(g_camera_l00_state.target[0] - object->position[0], g_camera_l00_state.target[1] - object->position[1]);
        phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        lifetime = math_random_int_range(30, 50);
        position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->unk_14;
        size = math_random_float_range(0.6f, 1.0f) * state->unk_14;
        speed = math_random_float_range(9.0f, 12.0f) * state->unk_14;
        angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
        velocity[0] = FastCos(angle) * 0.020000001f * speed;
        velocity[1] = FastSin(angle) * 0.020000001f * speed;
        velocity[2] = 0.0f;
        speed = math_random_float_range(0.0f, 12.0f) * state->unk_14;
        velocity[2] = speed * 0.020000001f;
        FastVecAdd(velocity, velocity, drift);
        part_spawn_fading_drift(position, velocity, (lifetime * 5 + 2) / 6, 0xFF6430, phase, 127, 127, size * 210000.0f, state->unk_14 * 2100.0f, 0.00584f, 3);
    }
    for (debris_idx = 0; debris_idx < state->unk_30; debris_idx++) {
        float roll, turn;
        speed = math_random_float_range(15.0f, 20.0f) * state->unk_14 * 0.020000001f;
        FastVecScale(position, object->rot_rows, speed);
        roll = math_random_signed_float_range(0.261799425f, 1.3962636f);
        turn = math_random_signed_float_range(0.261799425f, 1.3962636f);
        math_build_axis_angle_quat(rotation, object->rot_rows[1], roll);
        vec_rotate_by_quaternion(velocity, position, rotation);
        math_build_axis_angle_quat(rotation, object->rot_rows, turn);
        vec_rotate_by_quaternion(velocity, velocity, rotation);
        FastVecAdd(velocity, velocity, drift);
        part_spawn_trail_2(object->position, velocity, (math_random_int_range(20, 35) * 5 + 2) / 6, 0.00584f);
    }
    if (state->unk_34 && !state->unk_3C) {
        *(Quad *)velocity = 0;
        velocity[2] = state->unk_14 * 0.16000001f;
        *(Quad *)position = *(Quad *)velocity;
        FastVecAdd(position, position, drift);
        part_spawn_shockwave_ring(object, object->position, position, (16 * 5 + 2) / 6, 255, 0, 0, 40, state->unk_14 * 3.5f);
    }
    if (state->unk_38)
        SpawnExplosionEffects(object, g_default_vector, object->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, -1, 0, 0, -1, 0, 0x810001, state->unk_14 * 20.0f);
    sign = 1;
    angle = fast_arc_tan(g_camera_l00_state.target[0] - object->position[0], g_camera_l00_state.target[1] - object->position[1]);
    for (smoke_idx = 0; smoke_idx < state->unk_2C; smoke_idx++) {
        float radius, roll, turn;
        position[0] = object->position[0] + math_random_signed_float_range(0.0f, 1.0f) * state->unk_14;
        sign = -sign;
        position[1] = object->position[1] + math_random_signed_float_range(0.0f, 1.0f) * state->unk_14;
        position[2] = object->position[2] + math_random_signed_float_range(0.0f, 1.0f) * state->unk_14;
        radius = math_random_float_range(0.020000001f, 0.040000003f) * state->unk_14;
        roll = math_random_signed_float_range(0.0f, 1.3962636f);
        turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, 1.5707965f));
        vec_build_spherical_offset(velocity, radius, turn, roll);
        FastVecAdd(velocity, velocity, drift);
        {
            u8 *effect = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, sign, velocity, 0x7F60A0FF, 0, 1.01f, state->unk_14 * 315000.0f);
            if (effect) {
                u8 *extra = effect + 0x20;
                *(u16 *)(effect + 0xA) = (math_random_int_range(40, 70) * 5 + 2) / 6;
                effect[9] = FloatToInt(4.0f) + 64;
                *(int *)((u8 *)extra + 0x4) = 3;
                *(float *)((u8 *)extra + 0x1C) = IntToFloat((math_random_int_range(1, 10) * 5 + 2) / 6);
                extra[0xA] = 64;
                extra[0xB] = effect[0xA];
            }
        }
    }
}
