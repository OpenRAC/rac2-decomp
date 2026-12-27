#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "vector_math.h"

extern CameraSystem g_camera_l00;
extern void *part_spawn_cloud_pal(float *out, float *in, int a2, int a3, unsigned int a4, int a5,
                           float f1, float f2, float f3, float f4, float f5);

/* Points the level's fixed vector at the given position, then spawns twenty
   particles around it, each one a random offset along the fixed vector.
   `size` is written but never read: that second reference to 210000.0f is what
   makes the compiler hold the constant in a saved float register ($f29) instead
   of rematerialising it at the call, which is what the retail does. */
void rocket_spawn_smoke_burst_pal(float *position)
{
    float to_camera[4];
    float velocity[4];
    float spawn_point[4];
    float elevation;
    float speed_scale;
    float camera_yaw;
    float size;
    float r;
    int particles_left;
    int id;

    FastVecSub(to_camera, g_camera_l00.pos, position);
    camera_yaw = fast_arc_tan(to_camera[0], to_camera[1]);
    particles_left = 19;
    do {
        particles_left--;
        speed_scale = math_random_float_range(0.5f, 1.0f);
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        size = math_random_float_range(0.05f, 0.2f) * 210000.0f;
        elevation = math_random_float_range(0.0f, DEG(80));
        r = FastAddRotations(camera_yaw, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(velocity, speed_scale * (0.020000001f), r, elevation);
        r = math_random_signed_float_range(0.0f, 0.1f);
        spawn_point[0] = position[0] + r;
        r = math_random_signed_float_range(0.0f, 0.1f);
        spawn_point[1] = position[1] + r;
        r = math_random_signed_float_range(0.0f, 0.1f);
        spawn_point[2] = position[2] + r;
        part_spawn_cloud_pal(spawn_point, velocity, 25, 127, 0x7F7F7F, id,
                      math_random_float_range(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    } while (particles_left >= 0);
}
