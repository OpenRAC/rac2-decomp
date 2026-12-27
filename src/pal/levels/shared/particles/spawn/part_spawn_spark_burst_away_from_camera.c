#include "common.h"
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "vector_math.h"
/* part_spawn_spark_burst_away_from_camera_pal, the PAL copy of part_spawn_spark_burst_away_from_camera: the same C, where rename SpawnSpinningSparkParticle becomes SpawnSpinningSparkParticle_pal; scale g_spark_burst_life; wrap g_spark_ring_radius_l00 / IntToFloat(angle) (({e}) * 1.2f). */
#include "structs/vector.h"

extern char *SpawnSpinningSparkParticle_pal(char *, float, float, float, float, int, char *, int, int);
extern CameraSystem g_camera_l00;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern float g_spark_burst_glow_size __attribute__((sda));
extern int g_spark_burst_color __attribute__((sda));
extern int g_spark_burst_life __attribute__((sda));
extern float g_spark_ring_radius_l00 __attribute__((sda));
extern float g_spark_burst_cloud_size __attribute__((sda));
extern int g_spark_second_color __attribute__((sda));
extern int g_spark_second_alpha __attribute__((sda));

/* Throws a spinning spark away from the camera, and now and then a smaller second one. (PAL: 50 Hz
 * timings) */
void part_spawn_spark_burst_away_from_camera_pal(char *object)
{
    union { VecQuad q; float f[4]; } position;
    float to_camera[4], offset[4], spawn_pos[4], velocity[4];
    int angle;
    int spin_speed;
    float speed;
    Particle *particle;
    position.q = 0;
    position.f[2] = g_spark_ring_radius_l00;
    FastVecSub(to_camera, g_camera_l00.pos, object + 0x10);
    math_apply_axis_rotation_to_quat(offset, &position, to_camera, math_random_angle());
    FastVecAdd(spawn_pos, object + 0x10, offset);
    spin_speed = math_random_int_below(0x10);
    if (math_random_int_below(2))
        spin_speed = -spin_speed;
    angle = PAL_FRAMES(g_spark_burst_life);
    speed = ((g_spark_ring_radius_l00 / IntToFloat(angle)) * 1.2f);
    vec_scale_to_length(velocity, offset, -speed);
    particle = SpawnSpinningSparkParticle_pal((char *)spawn_pos, 0.5f, 1.0f, 0.99f, g_spark_burst_glow_size * 210000.0f, spin_speed, (char *)velocity, g_spark_burst_color, 0);
    if (particle) {
        char *puff = particle->data;
        particle->timer = angle;
        ((FadingPuff *)puff)->state = PUFF_FADES_IN_TO_MAX;
        puff[0xA] = 0x7F;
        puff[0xB] = *(unsigned char *)((u8 *)particle + 0xA);
    }
    if (math_random_int_below(3) == 0) {
        vec_scale_to_length(to_camera, to_camera, -0.5f);
        FastVecAdd(spawn_pos, object + 0x10, to_camera);
        particle = SpawnSpinningSparkParticle_pal((char *)spawn_pos, 0.1f, 1.0f, 0.8f, g_spark_burst_cloud_size * 210000.0f, spin_speed, &g_zero_vector_l00, (g_spark_second_color & PARTICLE_RGB) | (g_spark_second_alpha << 24), 0);
        if (particle) {
            FadingPuff *puff = (FadingPuff *)particle->data;

            particle->timer = PAL_FRAMES(60);
            particle->blend = PARTICLE_BLENDS;
            puff->state = PUFF_FADES_IN_TO_MAX;
            puff->max_alpha = g_spark_second_alpha;
            puff->max_timer = particle->timer;
        }
    }
}
