#include "common.h"
#include "structs/particle.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/camera.h"
#include "globals/part_tex_by_type.h"
/* burst_effects_spawn_pal, the PAL copy of SpawnBurstEffects: the same C, with the particle counts and
 * lifetimes scaled to 50 Hz ((x * 5 + 2) / 6, the fire lifetimes at the calls) and the per-frame rates
 * multiplied by 6/5. The flash group reads the object's position into a local before the forward-vector
 * call: the longer life lets the loop pass hoist it past the larger PAL loop, which gives it its own slot.
 *
 * SpawnBurstEffects: offset explosion burst (family F6, see part_l16_spawn_explosion_burst). One flash group half
 * a forward vector ahead of the object, then the configured particle groups. The two fire loops count
 * up in the source: the loop pass reverses them after hoisting the colour table address, which is what
 * orders the first loop's preheader. The emitters take their float parameters interleaved with the ints.
 */
#include "structs/vector.h"
#include "structs/moby.h"

extern float g_explosion_l00_inner_scale __attribute__((sda)), g_explosion_l00_outer_scale __attribute__((sda));
extern int g_explosion_l00_particle_kind __attribute__((sda));
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern PartTexByType g_particle_texture_table_l00;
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
extern Particle *SpawnSpinningSparkParticle(void *, float, float, int, void *, int, int, float, float);
typedef struct BurstSettings {
    u8 pad00[0x14];
    float scale;
    u8 pad18[8];
    int count20, count24, count28, count2C, count30, enabled34;
} BurstSettings;
/* Makes an explosion burst at the object: a fireball, flying sparks, smoke puffs and a shock ring, all scaled by the object's settings. (PAL: 50 Hz timings) */
void burst_effects_spawn_pal(Moby *object, void *up)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    BurstSettings *state = object->pvars;

    {
        float inner, outer;
        int i, j;
        Particle *effect;
        for (j = 0; j < 1; j++) {
            float *origin = object->position;
            FastVecScale(position, object->rot_rows[0], 0.5f);
            qcopy(velocity, origin);
            FastVecAdd(velocity, velocity, position);
            inner = g_explosion_l00_inner_scale * state->scale * 210000.0f;
            outer = g_explosion_l00_outer_scale * state->scale * 210000.0f;
            effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, PAL_FRAMES(g_explosion_l00_particle_kind), 0x388EF7, 0, 100, 0,
                inner, outer, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[0];
            effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, PAL_FRAMES(g_explosion_l00_particle_kind), 0xF7, 0, 100, 0,
                inner, outer, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[0];
            for (i = 0; i < 2; i++) {
                effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, PAL_FRAMES(g_explosion_l00_particle_kind), 0x388EF7, 0,
                    127, 0, inner, outer, 0.0f, 0);
                if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[5];
            }
            for (i = 0; i < 2; i++) {
                effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, PAL_FRAMES(g_explosion_l00_particle_kind), 0x388EF7, 0,
                    127, 0, inner, outer, 0.0f, 0);
                if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[6];
            }
        }
    }
    {
        int i;
        for (i = 0; i < state->count20; i++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            Particle *effect;
            heading = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
                g_camera_l00.pos[1] - object->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            size = math_random_float_range(0.6f, 1.0f) * state->scale;
            speed = math_random_float_range(9.0f, 12.0f) * state->scale * 2.0f;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
            velocity[0] = FastCos(angle) * 0.020000001f * speed;
            velocity[1] = FastSin(angle) * 0.020000001f * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(3.0f, 12.0f) * state->scale * 2.0f;
            velocity[2] = speed * 0.020000001f;
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x148EF7, phase, 127, 127,
                size * 210000.0f, state->scale * 2100.0f, 0.00584f, 1);
            phase *= 2;
            effect = part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x1E1EF7, -phase, 48, 48,
                size * 1260000.0f, state->scale * 4200.0f, 0.00584f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.spark_colors[0];
        }
    }
    {
        int i;
        for (i = 0; i < state->count24; i++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            heading = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
                g_camera_l00.pos[1] - object->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            size = math_random_float_range(0.75f, 1.5f) * state->scale;
            speed = math_random_float_range(9.0f, 12.0f) * state->scale * 2.0f;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
            velocity[0] = FastCos(angle) * 0.020000001f * speed;
            velocity[1] = FastSin(angle) * 0.020000001f * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(3.0f, 12.0f) * state->scale * 2.0f;
            velocity[2] = speed * 0.020000001f;
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x328EF7, phase, 127, 127,
                size * 210000.0f, state->scale * 2100.0f, 0.00584f, 5);
        }
    }
    {
        int i;
        for (i = 0; i < state->count28; i++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            heading = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
                g_camera_l00.pos[1] - object->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
            size = math_random_float_range(0.6f, 1.0f) * state->scale;
            speed = math_random_float_range(9.0f, 12.0f) * state->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, 1.3962636f));
            velocity[0] = FastCos(angle) * 0.020000001f * speed;
            velocity[1] = FastSin(angle) * 0.020000001f * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * state->scale;
            velocity[2] = speed * 0.020000001f;
            part_spawn_fading_drift(position, velocity, PAL_FRAMES(lifetime), 0x1EF7, phase, 127, 127,
                size * 210000.0f, state->scale * 2100.0f, 0.00584f, 3);
        }
    }
    if (state->enabled34) {
        *(VecQuad *)velocity = 0;
        velocity[2] = state->scale * 0.16000001f;
        vec_copy(position, velocity);
        part_spawn_shockwave_ring(object, object->position, position, PAL_FRAMES(16), 0, 0, 255, 40,
            state->scale * 3.5f);
    }
    {
        int sign = 1, i;
        float angle;
        angle = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
            g_camera_l00.pos[1] - object->position[1]);
        for (i = 0; i < state->count2C; i++) {
            float radius, roll, turn;
            Particle *effect;
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 1.0f) * state->scale;
            sign = -sign;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 1.0f) * state->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 1.0f) * state->scale;
            radius = math_random_float_range(0.020000001f, 0.040000003f) * state->scale;
            roll = math_random_signed_float_range(0.0f, 1.3962636f);
            turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, 1.5707965f));
            vec_build_spherical_offset(velocity, radius, turn, roll);
            effect = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, sign, velocity, 0x323232, 0, 1.01f,
                state->scale * 315000.0f);
            if (effect) {
                BurstParticle *particle = (BurstParticle *)effect;
                BurstPayload *payload = &particle->payload;
                effect->blend = 0x44;
                particle->lifetime = PAL_FRAMES(math_random_int_range(40, 70));
                particle->rate = FloatToInt(4.0f) + 64;
                payload->size = IntToFloat(PAL_FRAMES(math_random_int_range(1, 10)));
                payload->kind = 3;
                payload->alpha = 127;
                payload->fade = particle->lifetime;
            }
        }
    }
}
