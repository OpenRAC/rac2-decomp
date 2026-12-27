#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"

extern CameraSystem g_camera_l00;
extern void *part_spawn_cloud_pal(float *, float *, int, int, unsigned int, int,
                          float, float, float, float, float);

/* Twenty rounds that spawn a particle at the point: each round draws a step and a random
   magnitude, jitters the point on each axis and hands the result to the spawn helper with
   210000.0f, 500.0f, 1.0f, 0.0f and 1.0f; the original game role is unknown. */
void part_spawn_small_spark_spray_pal(float *position)
{
    float to_camera[4];
    float velocity[4];
    float point[4];
    float camera_yaw;
    float yaw;
    float speed;
    float pitch;
    float size_one;
    int spin_speed;
    int i;

    FastVecSub(to_camera, g_camera_l00.pos, position);
    camera_yaw = fast_arc_tan(to_camera[0], to_camera[1]);

    for (i = 19; i >= 0; i--) {
        speed = math_random_float_range(0.25f, 0.5f);
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        math_random_float_range(0.05f, 0.2f);
        size_one = 210000.0f;
        pitch = math_random_float_range(0.0f, DEG(80));
        yaw = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(velocity, speed * PAL_SPEED(PER_SEC(1)), yaw, pitch);
        point[0] = position[0] + math_random_signed_float_range(0.0f, 0.075f);
        point[1] = position[1] + math_random_signed_float_range(0.0f, 0.075f);
        point[2] = position[2] + math_random_signed_float_range(0.0f, 0.075f);
        part_spawn_cloud_pal(point, velocity, 12, 127, 0x007F7F7F, spin_speed,
                      math_random_float_range(0.05f, 0.2f) * size_one, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
