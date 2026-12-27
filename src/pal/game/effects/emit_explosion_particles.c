#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/particles.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/camera.h"
/* EmitExplosionParticles_pal, the PAL copy of EmitExplosionParticles: the same C, where the per-frame steps 1/60 become 1/50
 * (0.0166667f, 0.0333333f, 0.0040556f, 0.133333f become 0.02f, 0.04f, 0.00584f, 0.16f) and frame counts
 * pass through the 50 Hz scale ((x) * 5 + 2) / 6.  The two fixed-count loops count up here. */
#include "pvars/emit_explosion_particles.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_explosion_angle_scale __attribute__((sda));
extern float g_explosion_size_scale __attribute__((sda));
extern int g_explosion_particle_kind __attribute__((sda));
extern unsigned char *g_part_tex_flash_puffs_table __attribute__((section(".data")));
typedef struct {
    char pad0[0xD4];
    unsigned char *a;
    char pad1[0x98];
    unsigned char *b;
} EffectTextures;
extern unsigned char *g_particle_texture_table[];
extern Vec4 g_zero_vector __attribute__((sda));
extern CameraSystem g_camera;
/* These typed interleavings preserve the EE integer and floating-point argument banks. */
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, float, int, void *, int, int);

typedef struct {
    int unused, mode;
    char pad[2];
    unsigned char alpha, life;
    char padC[16];
    float growth;
} EffectParticleData;

/* Emits the explosion layers, debris and spinning sparks configured by the object. */
void EmitExplosionParticles_pal(Moby *object, void *radial, void *attachment, float distance)
{
    Vec4A pos, velocity, rotated;
    EmitExplosionParticlesVars *state = object->pvars;
    Particle *particle;
    int i, sign;
    {
        float angle, size;
        angle = g_explosion_angle_scale * state->spread * 210000.0f;
        size = g_explosion_size_scale * state->spread * 210000.0f;
        {
            particle = part_spawn_gravity_fade(object->position, attachment, PAL_FRAMES(g_explosion_particle_kind), 0x388EF7, 0, 100, 0, angle, size, 0.0f, 0);
            if (particle) particle->texture = g_part_tex_flash_puffs_table[0];
            particle = part_spawn_gravity_fade(object->position, attachment, PAL_FRAMES(g_explosion_particle_kind), 0x63F7, 0, 100, 0, angle, size, 0.0f, 0);
            if (particle) particle->texture = g_part_tex_flash_puffs_table[0];
        }
        {
            int i;
            for (i = 0; i < 2; i++) {
                particle = part_spawn_gravity_fade(object->position, attachment, PAL_FRAMES(g_explosion_particle_kind), 0x388EF7, 0, 127, 0, angle, size, 0.0f, 0);
                if (particle) particle->texture = ((EffectTextures *)g_particle_texture_table)->b[5];
            }
        }
        {
            int i;
            for (i = 0; i < 2; i++) {
                particle = part_spawn_gravity_fade(object->position, attachment, PAL_FRAMES(g_explosion_particle_kind), 0x388EF7, 0, 127, 0, angle, size, 0.0f, 0);
                if (particle) particle->texture = ((EffectTextures *)g_particle_texture_table)->b[6];
            }
        }
    }
    {
        int i;
        for (i = 0; i < state->smoke_count; i++) {
            int spin, life;
            Particle *particle;
            float facing, size, speed, angle;
            facing = fast_arc_tan(g_camera.pos[0] - object->position[0], g_camera.pos[1] - object->position[1]);
            spin = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(30, 50);
            pos.x = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            pos.y = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            pos.z = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            size = math_random_float_range(0.6f, 1.0f) * state->spread;
            speed = math_random_float_range(9.0f, 12.0f) * state->spread;
            angle = FastAddRotations(facing, math_random_signed_float_range(0.0f, DEG(80)));
            velocity.x = FastCos(angle) * PAL_SPEED(PER_SEC(1)) * speed;
            velocity.y = FastSin(angle) * PAL_SPEED(PER_SEC(1)) * speed;
            velocity.z = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * state->spread;
            velocity.z = speed * PAL_SPEED(PER_SEC(1));
            FastVecAdd(&velocity, &velocity, attachment);
            particle = part_spawn_fading_drift(&pos, &velocity, PAL_FRAMES(life), 0x407FFF, spin, 127, 127, size * 210000.0f, state->spread * 2100.0f, 0.00584f, 1);
            particle = part_spawn_fading_drift(&pos, &velocity, PAL_FRAMES(life), 0x20FF, -(spin * 2), 48, 48, size * 1260000.0f, state->spread * 4200.0f, 0.00584f, 0);
            if (particle) particle->texture = ((EffectTextures *)g_particle_texture_table)->a[0];
        }
    }
    {
        int i;
        for (i = 0; i < state->spark_count; i++) {
            int spin, life;
            Particle *particle;
            float facing, size, speed, angle;
            facing = fast_arc_tan(g_camera.pos[0] - object->position[0], g_camera.pos[1] - object->position[1]);
            spin = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(30, 50);
            pos.x = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            pos.y = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            pos.z = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            size = math_random_float_range(0.75f, 1.5f) * state->spread;
            speed = math_random_float_range(9.0f, 12.0f) * state->spread;
            angle = FastAddRotations(facing, math_random_signed_float_range(0.0f, DEG(80)));
            velocity.x = FastCos(angle) * PAL_SPEED(PER_SEC(1)) * speed;
            velocity.y = FastSin(angle) * PAL_SPEED(PER_SEC(1)) * speed;
            velocity.z = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * state->spread;
            velocity.z = speed * PAL_SPEED(PER_SEC(1));
            FastVecAdd(&velocity, &velocity, attachment);
            particle = part_spawn_fading_drift(&pos, &velocity, PAL_FRAMES(life), 0x8FFF, spin, 127, 127, size * 210000.0f, state->spread * 2100.0f, 0.00584f, 5);
        }
    }
    {
        int i;
        for (i = 0; i < state->flash_count; i++) {
            int spin, life;
            Particle *particle;
            float facing, size, speed, angle;
            facing = fast_arc_tan(g_camera.pos[0] - object->position[0], g_camera.pos[1] - object->position[1]);
            spin = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            life = math_random_int_range(30, 50);
            pos.x = object->position[0] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            pos.y = object->position[1] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            pos.z = object->position[2] + math_random_signed_float_range(0.0f, 0.1f) * state->spread;
            size = math_random_float_range(0.6f, 1.0f) * state->spread;
            speed = math_random_float_range(9.0f, 12.0f) * state->spread;
            angle = FastAddRotations(facing, math_random_signed_float_range(0.0f, DEG(80)));
            velocity.x = FastCos(angle) * PAL_SPEED(PER_SEC(1)) * speed;
            velocity.y = FastSin(angle) * PAL_SPEED(PER_SEC(1)) * speed;
            velocity.z = 0.0f;
            speed = math_random_float_range(0.0f, 12.0f) * state->spread;
            velocity.z = speed * PAL_SPEED(PER_SEC(1));
            FastVecAdd(&velocity, &velocity, attachment);
            particle = part_spawn_fading_drift(&pos, &velocity, PAL_FRAMES(life), 0x3064FF, spin, 127, 127, size * 210000.0f, state->spread * 2100.0f, 0.00584f, 3);
        }
    }
    {
        int i;
        for (i = 0; i < state->ring_count; i++) {
            float speed, angle, turn;
            int life;
            speed = math_random_float_range(15.0f, 20.0f) * state->spread;
            FastVecScale(&pos, object->rot_rows, speed * PAL_SPEED(PER_SEC(1)));
            angle = math_random_signed_float_range(DEG_PER_SEC(900), DEG(80));
            turn = math_random_signed_float_range(DEG_PER_SEC(900), DEG(80));
            math_build_axis_angle_quat(&rotated, object->rot_rows[1], angle);
            vec_rotate_by_quaternion(&velocity, &pos, &rotated);
            math_build_axis_angle_quat(&rotated, object->rot_rows, turn);
            vec_rotate_by_quaternion(&velocity, &velocity, &rotated);
            FastVecAdd(&velocity, &velocity, attachment);
            life = math_random_int_range(20, 35);
            part_spawn_trail_2(object->position, &velocity, PAL_FRAMES(life), 0.00584f);
        }
    }
    if (state->has_sound) {
        *(VecQuad *)&velocity = 0;
        velocity.z = state->spread * PAL_SPEED(PER_SEC(8));
        vec_copy(&pos, &velocity);
        FastVecAdd(&pos, &pos, attachment);
        part_spawn_shockwave_ring(object, object->position, &pos, PAL_FRAMES(16), 255, 0, 0, 40, state->spread * 3.5f);
    }
    SpawnExplosionEffects(object, &g_zero_vector, object->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, -1, distance * state->spread, 0, 0, -1, 0, 0x810001);
    {
        float angle;
        sign = 1;
        angle = fast_arc_tan(g_camera.pos[0] - object->position[0], g_camera.pos[1] - object->position[1]);
        for (i = 0; i < state->debris_count; i++) {
            float size, turn, height;
            Particle *particle;
            sign = -sign;
            pos.x = object->position[0] + math_random_signed_float_range(0.0f, 1.0f) * state->spread;
            pos.y = object->position[1] + math_random_signed_float_range(0.0f, 1.0f) * state->spread;
            pos.z = object->position[2] + math_random_signed_float_range(0.0f, 1.0f) * state->spread;
            size = math_random_float_range(PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(2))) * state->spread;
            turn = math_random_signed_float_range(0.0f, DEG(80));
            height = FastAddRotations(angle, math_random_signed_float_range(0.0f, DEG(90)));
            vec_build_spherical_offset(&velocity, size, height, turn);
            FastVecAdd(&velocity, &velocity, attachment);
            particle = SpawnSpinningSparkParticle(&pos, 0.0f, 1.0f, 1.01f, state->spread * 315000.0f, sign, &velocity, 0x7F60A0FF, 0);
            if (particle) {
                EffectParticleData *data = (EffectParticleData *)particle->data;
                particle->timer = (math_random_int_range(40, 70) * 5 + 2) / 6;
                particle->draw_range = FloatToInt(4.0f) + 64;
                data->mode = 3;
                data->growth = IntToFloat(PAL_FRAMES(math_random_int_range(1, 10)));
                data->alpha = 64;
                data->life = *(char *)&particle->timer;
            }
        }
    }
}
