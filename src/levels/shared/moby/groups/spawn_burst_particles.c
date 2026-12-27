#include "common.h"
#include "structs/particle.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/camera.h"
#include "globals/part_tex_by_type.h"
#include "structs/moby.h"

extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern PartTexByType g_particle_texture_table_l00;
extern float g_particle_effect_size_scale __attribute__((sda));
extern float g_particle_effect_speed_scale __attribute__((sda));
extern int g_particle_effect_texture __attribute__((sda));
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, unsigned int, int);

typedef struct {
    short life, timer, delay, pad06;
    float outer, inner, fade, scale;
    int flags, control, brightCount, largeCount, smallCount, smokeCount, enabled, shockwave;
} EffectBurstState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} SpawnBurstParticlesParticleState;

/* Spawns a burst's particles: fixed sprites at the object, the three counted groups from the state record,
   an optional shockwave and the counted smoke group. */
void SpawnBurstParticles(char *object, char *unused)
{
    Vec4 position, velocity;
    Moby *self = (Moby *)object;
    EffectBurstState *state = self->pvars;
    float heading;
    int i, sign;
    {
        int i, j;
        for (i = 0; i < 1; i++) {
            Particle *particle;
            float size, speed;
            FastVecScale(&position, self->rot_rows[0], 0.5f);
            qcopy(&velocity, self->position);
            FastVecAdd(&velocity, &velocity, &position);
            size = g_particle_effect_size_scale * state->scale * 210000.0f;
            speed = g_particle_effect_speed_scale * state->scale * 210000.0f;
            particle = part_spawn_gravity_fade(&velocity, &g_zero_vector_l00, g_particle_effect_texture, 0xF78E38, 0, 100, 0, size, speed, 0.0f, 0);
            if (particle) particle->texture = g_particle_texture_table_l00.fire_colors[0];
            particle = part_spawn_gravity_fade(&velocity, &g_zero_vector_l00, g_particle_effect_texture, 0xF7, 0, 100, 0, size, speed, 0.0f, 0);
            if (particle) particle->texture = g_particle_texture_table_l00.fire_colors[0];
            for (j = 0; j < 2; j++) {
                Particle *particle;
                particle = part_spawn_gravity_fade(&velocity, &g_zero_vector_l00, g_particle_effect_texture, 0xF78E38, 0, 127, 0, size, speed, 0.0f, 0);
                if (particle) particle->texture = g_particle_texture_table_l00.fire_colors[5];
            }
            for (j = 0; j < 2; j++) {
                Particle *particle;
                particle = part_spawn_gravity_fade(&velocity, &g_zero_vector_l00, g_particle_effect_texture, 0xF78E38, 0, 127, 0, size, speed, 0.0f, 0);
                if (particle) particle->texture = g_particle_texture_table_l00.fire_colors[6];
            }
        }
    }
    for (i = 0; i < state->brightCount; i++) {
        Particle *particle;
        float size, speed, angle, dir;
        int turn, life;
        angle = fast_arc_tan(((CameraSystem *)&g_camera_l00)->pos[0] - self->position[0],
                               ((CameraSystem *)&g_camera_l00)->pos[1] - self->position[1]);
        turn = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        position.f[0] = self->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        position.f[1] = self->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        position.f[2] = self->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        size = math_random_float_range(0.6f, 1.0f) * state->scale;
        speed = 2.0f * (math_random_float_range(9.0f, 12.0f) * state->scale);
        dir = FastAddRotations(angle, math_random_signed_float_range(0.0f, DEG(80)));
        velocity.f[0] = FastCos(dir) * PER_SEC(1) * speed;
        velocity.f[1] = FastSin(dir) * PER_SEC(1) * speed;
        velocity.f[2] = 0.0f;
        speed = 2.0f * (math_random_float_range(3.0f, 12.0f) * state->scale);
        velocity.f[2] = speed * PER_SEC(1);
        part_spawn_fading_drift(&position, &velocity, life, 0xF78E38, turn, 127, 127, size * 210000.0f, state->scale * 2100.0f, 0.004055556f, 1);
        particle = part_spawn_fading_drift(&position, &velocity, life, 0xF71E00, turn * -2, 48, 48, size * 1260000.0f, state->scale * 4200.0f, 0.004055556f, 0);
        if (particle) particle->texture = g_particle_texture_table_l00.spark_colors[0];
    }
    for (i = 0; i < state->largeCount; i++) {
        float size, speed, angle, dir;
        int turn, life;
        angle = fast_arc_tan(((CameraSystem *)&g_camera_l00)->pos[0] - self->position[0],
                               ((CameraSystem *)&g_camera_l00)->pos[1] - self->position[1]);
        turn = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        position.f[0] = self->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        position.f[1] = self->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        position.f[2] = self->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        size = math_random_float_range(0.75f, 1.5f) * state->scale;
        speed = 2.0f * (math_random_float_range(9.0f, 12.0f) * state->scale);
        dir = FastAddRotations(angle, math_random_signed_float_range(0.0f, DEG(80)));
        velocity.f[0] = FastCos(dir) * PER_SEC(1) * speed;
        velocity.f[1] = FastSin(dir) * PER_SEC(1) * speed;
        velocity.f[2] = 0.0f;
        speed = 2.0f * (math_random_float_range(3.0f, 12.0f) * state->scale);
        velocity.f[2] = speed * PER_SEC(1);
        part_spawn_fading_drift(&position, &velocity, life, 0xF78E38, turn, 127, 127, size * 210000.0f, state->scale * 2100.0f, 0.004055556f, 5);
    }
    for (i = 0; i < state->smallCount; i++) {
        float size, speed, angle, dir;
        int turn, life;
        angle = fast_arc_tan(((CameraSystem *)&g_camera_l00)->pos[0] - self->position[0],
                               ((CameraSystem *)&g_camera_l00)->pos[1] - self->position[1]);
        turn = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
        life = math_random_int_range(30, 50);
        position.f[0] = self->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        position.f[1] = self->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        position.f[2] = self->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->scale;
        size = math_random_float_range(0.6f, 1.0f) * state->scale;
        speed = math_random_float_range(9.0f, 12.0f) * state->scale;
        dir = FastAddRotations(angle, math_random_signed_float_range(0.0f, DEG(80)));
        velocity.f[0] = FastCos(dir) * PER_SEC(1) * speed;
        velocity.f[1] = FastSin(dir) * PER_SEC(1) * speed;
        velocity.f[2] = 0.0f;
        speed = math_random_float_range(0.0f, 12.0f) * state->scale;
        velocity.f[2] = speed * PER_SEC(1);
        part_spawn_fading_drift(&position, &velocity, life, 0xF71E00, turn, 127, 127, size * 210000.0f, state->scale * 2100.0f, 0.004055556f, 3);
    }
    if (state->shockwave) {
        velocity.q = 0;
        velocity.f[2] = state->scale * PER_SEC(8);
        position.q = velocity.q;
        part_spawn_shockwave_ring(object, self->position, &position, 16, 0, 0, 255, 40, state->scale * 3.5f);
    }
    heading = fast_arc_tan(((CameraSystem *)&g_camera_l00)->pos[0] - self->position[0],
                           ((CameraSystem *)&g_camera_l00)->pos[1] - self->position[1]);
    sign = 1;
    for (i = 0; i < state->smokeCount; i++) {
        Particle *particle;
        float size, spread, angle;

        sign = -sign;
        position.f[0] = self->position[0] + math_random_signed_float_range(0.0f, 1.0f) * state->scale;
        position.f[1] = self->position[1] + math_random_signed_float_range(0.0f, 1.0f) * state->scale;
        position.f[2] = self->position[2] + math_random_signed_float_range(0.0f, 1.0f) * state->scale;
        size = math_random_float_range(PER_SEC(1), PER_SEC(2)) * state->scale;
        spread = math_random_signed_float_range(0.0f, DEG(80));
        angle = math_random_signed_float_range(0.0f, DEG(90));
        angle = FastAddRotations(heading, angle);
        vec_build_spherical_offset(&velocity, size, angle, spread);
        particle = SpawnSpinningSparkParticle(&position, 0.0f, 1.0f, 1.01f, sign, &velocity, state->scale * 315000.0f, 0x323232, 0);
        if (particle) {
            SpawnBurstParticlesParticleState *particleState = particle->data;
            particle->blend = 0x44;
            particle->timer = math_random_int_range(40, 70);
            particle->draw_range = FloatToInt(4.0f) + 64;
            particleState->unk_1C = IntToFloat(math_random_int_range(1, 10));
            particleState->unk_04 = 3;
            ((u8 *)particleState)[0xA] = 127;
            ((u8 *)particleState)[0xB] = particle->timer;
        }
    }
}
