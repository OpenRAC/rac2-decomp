#include "common.h"
#include "structs/particle.h"
#include "units.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/camera.h"
#include "globals/part_tex_by_type.h"
/* SpawnBurstEffects: offset explosion burst (family F6, see part_l16_spawn_explosion_burst). One flash group half
 * a forward vector ahead of the object, then the configured particle groups. The two fire loops count
 * up in the source: the loop pass reverses them after hoisting the colour table address, which is what
 * orders the first loop's preheader. The emitters take their float parameters interleaved with the ints.
 */
#include "structs/moby.h"
#include "structs/vector.h"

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
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
typedef struct BurstSettings {
    u8 pad00[0x14];
    float scale;
    u8 pad18[8];
    int count20, count24, count28, count2C, count30, enabled34;
} BurstSettings;
/* Makes an explosion burst at the object: a fireball, flying sparks, smoke puffs and a shock ring, all scaled by the object's settings. */
void SpawnBurstEffects(Moby *object, void *up)
{
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    BurstSettings *settings = object->pvars;

    {
        float inner, outer;
        int i, j;
        Particle *effect;
        for (j = 0; j < 1; j++) {
            FastVecScale(position, object->rot_rows[0], 0.5f);
            qcopy(velocity, object->position);
            FastVecAdd(velocity, velocity, position);
            inner = g_explosion_l00_inner_scale * settings->scale * 210000.0f;
            outer = g_explosion_l00_outer_scale * settings->scale * 210000.0f;
            effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, g_explosion_l00_particle_kind, 0x388EF7, 0, 100, 0, inner,
                outer, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[0];
            effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, g_explosion_l00_particle_kind, 0xF7, 0, 100, 0, inner,
                outer, 0.0f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[0];
            for (i = 0; i < 2; i++) {
                effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, g_explosion_l00_particle_kind, 0x388EF7, 0, 127, 0,
                    inner, outer, 0.0f, 0);
                if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[5];
            }
            for (i = 0; i < 2; i++) {
                effect = part_spawn_gravity_fade(velocity, &g_zero_vector_l00, g_explosion_l00_particle_kind, 0x388EF7, 0, 127, 0,
                    inner, outer, 0.0f, 0);
                if (effect) effect->texture = g_particle_texture_table_l00.fire_colors[6];
            }
        }
    }
    {
        int i;
        for (i = 0; i < settings->count20; i++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            Particle *effect;
            heading = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
                g_camera_l00.pos[1] - object->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            size = math_random_float_range(0.6f, 1.0f) * settings->scale;
            speed = math_random_float_range(9.0f, 12.0f) * settings->scale * 2.0f;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, DEG(80)));
            velocity[0] = FastCos(angle) * PER_SEC(1) * speed;
            velocity[1] = FastSin(angle) * PER_SEC(1) * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(3.0f, 12.0f) * settings->scale * 2.0f;
            velocity[2] = speed * PER_SEC(1);
            part_spawn_fading_drift(position, velocity, lifetime, 0x148EF7, phase, 127, 127, size * 210000.0f,
                settings->scale * 2100.0f, 0.004055556f, 1);
            phase *= 2;
            effect = part_spawn_fading_drift(position, velocity, lifetime, 0x1E1EF7, -phase, 48, 48, size * 1260000.0f,
                settings->scale * 4200.0f, 0.004055556f, 0);
            if (effect) effect->texture = g_particle_texture_table_l00.spark_colors[0];
        }
    }
    {
        int i;
        for (i = 0; i < settings->count24; i++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            heading = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
                g_camera_l00.pos[1] - object->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            size = math_random_float_range(0.75f, 1.5f) * settings->scale;
            speed = math_random_float_range(9.0f, 12.0f) * settings->scale * 2.0f;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, DEG(80)));
            velocity[0] = FastCos(angle) * PER_SEC(1) * speed;
            velocity[1] = FastSin(angle) * PER_SEC(1) * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(3.0f, 12.0f) * settings->scale * 2.0f;
            velocity[2] = speed * PER_SEC(1);
            part_spawn_fading_drift(position, velocity, lifetime, 0x328EF7, phase, 127, 127, size * 210000.0f,
                settings->scale * 2100.0f, 0.004055556f, 5);
        }
    }
    {
        int i;
        for (i = 0; i < settings->count28; i++) {
            float heading, angle, size, speed;
            int phase, lifetime;
            heading = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
                g_camera_l00.pos[1] - object->position[1]);
            phase = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            lifetime = math_random_int_range(30, 50);
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * settings->scale;
            size = math_random_float_range(0.6f, 1.0f) * settings->scale;
            speed = math_random_float_range(9.0f, 12.0f) * settings->scale;
            angle = FastAddRotations(heading, math_random_signed_float_range(0.0f, DEG(80)));
            velocity[0] = FastCos(angle) * PER_SEC(1) * speed;
            velocity[1] = FastSin(angle) * PER_SEC(1) * speed;
            velocity[2] = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * settings->scale;
            velocity[2] = speed * PER_SEC(1);
            part_spawn_fading_drift(position, velocity, lifetime, 0x1EF7, phase, 127, 127, size * 210000.0f,
                settings->scale * 2100.0f, 0.004055556f, 3);
        }
    }
    if (settings->enabled34) {
        *(VecQuad *)velocity = 0;
        velocity[2] = settings->scale * PER_SEC(8);
        vec_copy(position, velocity);
        part_spawn_shockwave_ring(object, object->position, position, 16, 0, 0, 255, 40, settings->scale * 3.5f);
    }
    {
        int sign = 1, i;
        float angle;
        angle = fast_arc_tan(g_camera_l00.pos[0] - object->position[0],
            g_camera_l00.pos[1] - object->position[1]);
        for (i = 0; i < settings->count2C; i++) {
            float radius, roll, turn;
            Particle *effect;
            position[0] = object->position[0] + math_random_signed_float_range(0.0f, 1.0f) * settings->scale;
            sign = -sign;
            position[1] = object->position[1] + math_random_signed_float_range(0.0f, 1.0f) * settings->scale;
            position[2] = object->position[2] + math_random_signed_float_range(0.0f, 1.0f) * settings->scale;
            radius = math_random_float_range(PER_SEC(1), PER_SEC(2)) * settings->scale;
            roll = math_random_signed_float_range(0.0f, DEG(80));
            turn = FastAddRotations(angle, math_random_signed_float_range(0.0f, DEG(90)));
            vec_build_spherical_offset(velocity, radius, turn, roll);
            effect = SpawnSpinningSparkParticle(position, 0.0f, 1.0f, 1.01f, sign, velocity, settings->scale * 315000.0f, 0x323232, 0);
            if (effect) {
                BurstParticle *particle = (BurstParticle *)effect;
                BurstPayload *payload = &particle->payload;
                effect->blend = 0x44;
                particle->lifetime = math_random_int_range(40, 70);
                particle->rate = FloatToInt(4.0f) + 64;
                payload->size = IntToFloat(math_random_int_range(1, 10));
                payload->kind = 3;
                payload->alpha = 127;
                payload->fade = particle->lifetime;
            }
        }
    }
}
