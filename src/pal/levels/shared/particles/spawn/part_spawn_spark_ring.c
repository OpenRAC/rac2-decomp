#include "common.h"
#include "structs/particles/fading_puff.h"
#include "structs/camera.h"
#include "units.h"
#include "vector_math.h"

#include "structs/vector.h"
#include "structs/particle.h"
#include "structs/moby.h"

typedef struct {
    unsigned char pad0[4];
    int w4;
    unsigned char pad8[2];
    unsigned char ba;
    unsigned char bb;
} PartSparkRingPart;
extern float g_spark_ring_radius __attribute__((sda));
extern int g_spark_ring_spark_count __attribute__((sda));
extern unsigned short g_spark_ring_life __attribute__((sda));
extern float g_spark_ring_speed __attribute__((sda));
extern float g_spark_ring_size __attribute__((sda));
extern int g_spark_ring_color __attribute__((sda));
extern unsigned char g_spark_ring_alpha __attribute__((sda));
extern float g_spark_ring_max_growth __attribute__((sda));
extern CameraSystem g_camera_l00;
extern u8 *SpawnSpinningSparkParticle_pal(u8 *p, float fa, float fb, float fc, float fd, int v, void *local, int a3, int t0);

/* Spawns a ring of sparks around the object, spread evenly around the line to the camera. (PAL: 50
 * Hz timings) */
void part_spawn_spark_ring_l00_pal(Moby *moby)
{
    Vec4 radius;
    Vec4 to_camera;
    Vec4 direction;
    Vec4 velocity;
    float angle_step;
    int i;

    radius.q = 0;
    radius.f[2] = g_spark_ring_radius;
    FastVecSub(&to_camera, g_camera_l00.pos, moby->position);
    angle_step = (2 * PI) / IntToFloat(g_spark_ring_spark_count);
    for (i = 0; i < g_spark_ring_spark_count; i++) {
        Particle *particle;
        int spin_speed;

        math_apply_axis_rotation_to_quat(&direction, &radius, &to_camera, (float)i * angle_step);
        vec_scale_to_length(&velocity, &direction, g_spark_ring_speed * 0.020000001f);
        spin_speed = math_random_int_below(16);
        if (math_random_int_below(2) != 0) {
            spin_speed = -spin_speed;
        }
        particle = SpawnSpinningSparkParticle_pal(moby->position, 0.5f, 1.0f, g_spark_ring_max_growth, g_spark_ring_size * 210000.0f, spin_speed, &velocity, g_spark_ring_color, 0);
        if (particle != 0) {
            PartSparkRingPart *puff = (PartSparkRingPart *)(particle->data);
            particle->timer = g_spark_ring_life;
            puff->w4 = PUFF_FADES_OUT_FROM_MAX;
            puff->ba = g_spark_ring_alpha;
            puff->bb = ((u8 *)particle)[0xA];
        }
    }
}
