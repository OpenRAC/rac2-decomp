#include "common.h"
#include "structs/particles/fading_puff.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"

extern unsigned char *g_part_tex_ground_effect_l00; /* a picture */
extern CameraSystem g_camera_l00;
extern char g_zero_vector_l00[] __attribute__((sda));
extern char *SpawnSpinningSparkParticle_pal(float *, float, float, int, float *, float, float, unsigned, int);
extern char *part_spawn_cloud_pal(float *, float *, int, int, unsigned, int, float, float, float, float, float);
#include "structs/hero.h"

#define SPARK_COUNT 20

/* Emit twenty paired particles around a position, optionally adding two final flashes. */
void part_spawn_spark_burst_3_l00_pal(float *position, int unused, int has_flash)
{
    float to_camera[4], velocity[4], point[4];
    float camera_yaw, size, speed, pitch, yaw;
    int spin_speed, i, spin;
    Particle *particle;
    char *puff;
    FastVecSub(to_camera, g_camera_l00.pos, position);
    camera_yaw = fast_arc_tan(to_camera[0], to_camera[1]);
    for (i = SPARK_COUNT - 1; i >= 0; i--) {
        FastVecScale(velocity, g_hero.gravity_dir, -(math_random_float_range(0.2f, 3.0f) * PAL_SPEED(PER_SEC(1))));
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        size = math_random_float_range(0.3f, 0.75f) * PARTICLE_SIZE_ONE;
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.2f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.2f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = SpawnSpinningSparkParticle_pal(point, 0.0f, 1.0f, spin_speed, velocity, 1.01f, size, 0x7F202020, 1);
        if (particle) {
            particle->blend = 68;
            particle->timer = 75;
            puff = particle->data;
            particle->draw_range = FloatToInt(4.0f) + 64;
            *(float *)(puff + 0x1C) = IntToFloat(4);
            *(int *)(puff + 4) = PUFF_FADES_IN_TO_MAX;
            puff[10] = 48;
            puff[11] = ((u8 *)particle)[10];
        }
        speed = math_random_float_range(1.0f, 2.0f);
        pitch = math_random_float_range(0.0f, DEG(80));
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(velocity, speed * PAL_SPEED(PER_SEC(1)), yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud_pal(point, velocity, 25, 127, 0x7F7F7F, spin_speed,
            math_random_float_range(0.1f, 0.5f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
    if (has_flash == 1) {
        Particle *last;
        size = 525000.0f;
        spin = math_random_int_below(255);
        last = part_spawn_cloud_pal(position, (float *)g_zero_vector_l00, 4, 127, 0x207080, spin, size, 0.0f, 1.0f, 0.0f, 1.0f);
        if (last) last->texture = *g_part_tex_ground_effect_l00;
        last = part_spawn_cloud_pal(position, (float *)g_zero_vector_l00, 4, 127, 0x207080, (spin + 128) & 255, size, 0.0f, 1.0f, 0.0f, 1.0f);
        if (last) last->texture = *g_part_tex_ground_effect_l00;
    }
}
