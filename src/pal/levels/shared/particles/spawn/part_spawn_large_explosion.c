#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/moby.h"
#include "pvars/part_l16_spawn_explosion_burst.h"

/* part_spawn_large_explosion_pal, the PAL copy of part_spawn_large_explosion: the same C, where emitter
 * counts and lifetimes take the 50 Hz scale, per-frame rates become 6/5 (0.00405556 becomes
 * 0.00584, 1/60 becomes 0.02), 16 becomes 13, and the two-pass loops count up. */

extern float g_large_explosion_inner_scale __attribute__((sda)), g_large_explosion_outer_scale __attribute__((sda));
extern int g_large_explosion_flash_life __attribute__((sda));
/* Keep the full vector size: sda selects symbolic address formation in cc1,
 * while the assembler keeps this 16 - byte object absolute under -G8. */
extern float g_effect_direction_vec[4] __attribute__((sda));
typedef struct Cam_00435CE8 Cam_00435CE8;
extern CameraSystem g_camera_l05_state;
extern u8 *g_part_tex_l05_by_type[] NOT_SDA;
/* Integer and FP arguments retain their respective EE ABI bank order. */
typedef struct BurstPayload {
    u8 pad00[4];
    int kind;
    u8 pad08[2];
    u8 alpha, fade;
    u8 pad0C[0x10];
    float size;
} BurstPayload;
typedef struct BurstParticle {
    u8 pad00[9];
    u8 rate;
    u16 lifetime;
    u8 pad0C[0x14];
    BurstPayload payload;
} BurstParticle;
extern u8 *SpawnSpinningSparkParticle(void *, float, float, int, void *, int, float, float, int);
typedef struct BurstSettings {
    u8 pad00[0x14];
    float scale;
    u8 pad18[8];
    int count20, count24, count28, count2C, count30, enabled34;
} BurstSettings;
/* Spawns the large explosion: flares, smoke, sparks, trails, a shockwave ring and spinning sparks, sized by the object's settings. */
void part_spawn_large_explosion_pal(Moby *object)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float rotation[4];
    PartL16SpawnExplosionBurstVars *state = object->pvars;

    /* The initial emitters share one result variable; later groups own theirs. */
    {
        float inner, outer;
        int i;
        u8 *effect;
        inner = g_large_explosion_inner_scale * state->spread * 210000.0f;
        outer = g_large_explosion_outer_scale * state->spread * 210000.0f;
        effect = part_spawn_gravity_fade(object->position, g_effect_direction_vec, PAL_FRAMES(g_large_explosion_flash_life), 0x388EF7,
            0, 100, 0, inner, outer, 0.0f, 0);
        if (effect) effect[2] = g_part_tex_l05_by_type[92][0];
        effect = part_spawn_gravity_fade(object->position, g_effect_direction_vec, PAL_FRAMES(g_large_explosion_flash_life), 0x63F7,
            0, 100, 0, inner, outer, 0.0f, 0);
        if (effect) effect[2] = g_part_tex_l05_by_type[92][0];
        for (i = 0; i < 2; i++) {
            effect = part_spawn_gravity_fade(object->position, g_effect_direction_vec, PAL_FRAMES(g_large_explosion_flash_life),
                0x388EF7, 0, 127, 0, inner, outer, 0.0f, 0);
            if (effect) effect[2] = g_part_tex_l05_by_type[92][5];
        }
        for (i = 0; i < 2; i++) {
            effect = part_spawn_gravity_fade(object->position, g_effect_direction_vec, PAL_FRAMES(g_large_explosion_flash_life),
                0x388EF7, 0, 127, 0, inner, outer, 0.0f, 0);
            if (effect) effect[2] = g_part_tex_l05_by_type[92][6];
        }
    }
    {
        int i;
        for (i = 0; i < state->ring_count; i++) {
            /* Heading and perturbed angle have separate lifetimes. Speed is reused
             * for the later vertical component. */
            float size;
            int phase, lifetime;
            u8 *effect;
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            size = math_random_float_range(0.6f, 1.0f) * state->spread;
            part_spawn_random_direction_effect(velocity, 0.5f, 0.8f);
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x407FFF, phase, 127, 127,
                size * 210000.0f, state->spread * 2100.0f, 0.00584f, 1);
            phase *= 2;
            effect = part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x20FF, -phase, 48, 48,
                size * 1260000.0f, state->spread * 4200.0f, 0.00584f, 0);
            if (effect) effect[2] = g_part_tex_l05_by_type[53][0];
        }
    }
    {
        int i;
        for (i = 0; i < state->ring_size; i++) {
            float size;
            int phase, lifetime;
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            size = math_random_float_range(0.75f, 1.5f) * state->spread;
            part_spawn_random_direction_effect(velocity, 0.5f, 0.8f);
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x8FFF, phase, 127, 127,
                size * 210000.0f, state->spread * 2100.0f, 0.00584f, 5);
        }
    }
    {
        int i;
        for (i = 0; i < state->unk_28; i++) {
            float size;
            int phase, lifetime;
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            size = math_random_float_range(0.6f, 1.0f) * state->spread;
            part_spawn_random_direction_effect(velocity, 0.5f, 0.8f);
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x3064FF, phase, 127, 127,
                size * 210000.0f, state->spread * 2100.0f, 0.00584f, 3);
        }
    }
    {
        int i;
        for (i = 0; i < state->unk_30; i++) {
            float speed, roll, turn;
            int lifetime;
            speed = math_random_float_range(15.0f, 20.0f) * state->spread * 0.020000001f;
            FastVecScale(position, object->rot_rows[0], speed);
            roll = math_random_signed_float_range(0.26179942f, 1.3962636f);
            turn = math_random_signed_float_range(0.26179942f, 1.3962636f);
            math_build_axis_angle_quat(rotation, (int)object->rot_rows[1], roll);
            vec_rotate_by_quaternion(velocity, position, rotation);
            math_build_axis_angle_quat(rotation, (int)object->rot_rows[0], turn);
            vec_rotate_by_quaternion(velocity, velocity, rotation);
            lifetime = math_random_int_range(20, 35);
            part_spawn_trail_2(object->position, velocity, PAL_FRAMES(lifetime), 0.00584f);
        }
    }
    if (state->unk_34) {
        *(VecQuad *)velocity = 0;
        velocity[2] = state->spread * PAL_SPEED(PER_SEC(8));
        vec_copy(position, velocity);
        part_spawn_shockwave_ring(object, object->position, position, 13, 255, 0, 0, 40, state->spread * 3.5f);
    }
    SpawnExplosionEffects(object, g_effect_direction_vec, object->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, -1,
        state->spread * 20.0f, 0, 0, -1, 0, 0x810001);
    {
        int sign = 1, i;
        float angle;
        angle = fast_arc_tan(g_camera_l05_state.pos[0] - object->position[0],
            g_camera_l05_state.pos[1] - object->position[1]);
        for (i = 0; i < state->c2c; i++) {
            float radius, roll, turn;
            u8 *effect;
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 1.0f) * state->spread;
            sign = -sign;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 1.0f) * state->spread;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 1.0f) * state->spread;
            radius = math_random_float_range(0.020000001f, 0.040000003f) * state->spread;
            roll = math_random_signed_float_range(0.0f, 1.3962636f);
            turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, 1.5707965f));
            vec_build_spherical_offset(velocity, radius, turn, roll);
            effect = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, sign, velocity, 0x7F60A0FF, 1.01f,
                state->spread * 315000.0f, 0);
            if (effect) {
                BurstParticle *particle = (BurstParticle *)effect;
                BurstPayload *payload = &particle->payload;
                particle->lifetime = PAL_FRAMES(math_random_int_range(40, 70));
                particle->rate = FloatToInt(4.0f) + 64;
                payload->kind = 3;
                payload->size = IntToFloat(PAL_FRAMES(math_random_int_range(1, 10)));
                payload->alpha = 64;
                payload->fade = particle->lifetime;
            }
        }
    }
}
