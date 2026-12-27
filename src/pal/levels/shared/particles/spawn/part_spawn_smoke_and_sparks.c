#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "vector_math.h"

#define PUFF_COUNT 20

extern char *flare_spawn_pal(float *p, float a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
extern char *part_spawn_spinning_spark_pal(char *p, float fa, float fb, float fc, float fd, int v, char *local,
                            unsigned int color, int flag);
extern char *part_spawn_cloud_pal(float *out, float *dir, int a, int b, unsigned int color, int id,
                            float fa, float fb, float fc, float fd, float fe);
extern CameraSystem g_camera_l00;
extern u8 *g_particle_texture_table_alt[]; /* the pictures of each PARTICLE_* type */

/* Throws out a puff of grey smoke and bright sparks at a point. The sparks are red when the flag is set and green otherwise. (PAL: 50 Hz timings) */
void part_spawn_smoke_and_sparks_pal(float *position, int unused, int is_red)
{
    float to_camera[4];
    float dir[4];
    float point[4];
    float camera_yaw;
    float speed;
    float pitch;
    float yaw;
    float value; /* first the speed of a puff, then its size */
    int spin_speed;
    int i;
    unsigned int color;
    Particle *particle;
    char *puff;

    if (is_red != 0) {
        color = 0x7F2020FF;
        flare_spawn_pal(position, 0.25f, 0, 15, 10, 0, 20, 0, 0, 1, 0);
    } else {
        color = 0x7F20FF20;
    }
    FastVecSub(to_camera, g_camera_l00.pos, position);
    camera_yaw = fast_arc_tan(to_camera[0], to_camera[1]);

    for (i = PUFF_COUNT - 1; i >= 0; i--) {
        value = math_random_float_range(0.2f, 3.0f);
        FastVecScale(dir, g_hero.gravity_dir, -(value * PAL_SPEED(PER_SEC(1))));
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        value = math_random_float_range(0.3f, 0.75f) * PARTICLE_SIZE_ONE;
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.2f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.2f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = part_spawn_spinning_spark_pal((char *)point, 0.0f, 1.0f, 1.01f, value, spin_speed, (char *)dir, 0x7F202020, 0);
        if (particle != 0) {
            puff = particle->data;
            particle->blend = PARTICLE_BLENDS;
            particle->timer = 0x4B;
            particle->draw_range = FloatToInt(4.0f) + 0x40;
            *(float *)(puff + 0x1C) = IntToFloat(4);
            *(int *)(puff + 4) = 3;
            *(unsigned char *)(puff + 0xA) = 0x30;
            *(unsigned char *)(puff + 0xB) = *(unsigned char *)((char *)particle + 0xA);
        }
        speed = math_random_float_range(1.0f, 2.0f);
        pitch = math_random_float_range(0.0f, DEG(80));
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(dir, speed * PAL_SPEED(PER_SEC(1)), yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.1f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.1f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.1f);
        particle = part_spawn_cloud_pal(point, dir, 25, 127, color, spin_speed,
                          math_random_float_range(0.25f, 0.7f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) {
            particle->texture = g_particle_texture_table_alt[PARTICLE_FADING_DRIFT_ALT][6];
        }
    }
}
