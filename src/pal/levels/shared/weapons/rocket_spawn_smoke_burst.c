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
void rocket_spawn_smoke_burst_pal(float *pos)
{
    float to_camera[4];
    float dir[4];
    float out[4];
    float pitch;
    float speed_scale;
    float view_yaw;
    float size;
    float r;
    int n;
    int id;

    FastVecSub(to_camera, g_camera_l00.pos, pos);
    view_yaw = fast_arc_tan(to_camera[0], to_camera[1]);
    n = 19;
    do {
        n--;
        speed_scale = math_random_float_range(0.5f, 1.0f);
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        size = math_random_float_range(0.05f, 0.2f) * 210000.0f;
        pitch = math_random_float_range(0.0f, DEG(80));
        r = FastAddRotations(view_yaw, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(dir, speed_scale * (0.020000001f), r, pitch);
        r = math_random_signed_float_range(0.0f, 0.1f);
        out[0] = pos[0] + r;
        r = math_random_signed_float_range(0.0f, 0.1f);
        out[1] = pos[1] + r;
        r = math_random_signed_float_range(0.0f, 0.1f);
        out[2] = pos[2] + r;
        part_spawn_cloud_pal(out, dir, 25, 127, 0x7F7F7F, id,
                      math_random_float_range(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    } while (n >= 0);
}
