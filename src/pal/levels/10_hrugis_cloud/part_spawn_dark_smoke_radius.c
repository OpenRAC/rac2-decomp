#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/camera.h"

/* part_spawn_dark_smoke_radius_pal, the PAL copy of part_spawn_dark_smoke_radius: the same C, where rename-macro SpawnSpinningSparkParticle becomes part_spawn_spinning_spark_pal; scale (func_00335200(1, 10)); scale func_00335200(40, 70); rename func_003091E8 becomes fast_arc_tan; rename func_003352B8 becomes math_random_signed_float_range; rename func_00335258 becomes math_random_float_range; rename func_00309B38 becomes FastAddRotations; rename func_0033D090 becomes vec_build_spherical_offset; rename func_00348DA0 becomes part_spawn_spinning_spark_pal; rename func_00335200 becomes math_random_int_range; rename func_00309C90 becomes FloatToInt; rename func_00309C80 becomes IntToFloat. */

extern CameraSystem g_camera_l10_state;
extern unsigned char *g_smoke_particle_colors;
extern unsigned char *part_spawn_spinning_spark_pal(float, float, float, float,
                                    void *, int, void *, int, int);

/* Spawns one dark smoke particle around an object, thrown away from the camera (PAL copy of part_spawn_dark_smoke_radius, 50 Hz timings). */
void part_spawn_dark_smoke_radius_pal(Moby *object, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    Particle *particle;
    unsigned char *data;

    vec_copy(initial, object->position);
    heading = fast_arc_tan(g_camera_l10_state.pos[0] - object->position[0],
                            g_camera_l10_state.pos[1] - object->position[1]);
    point[0] = initial[0] + math_random_signed_float_range(0, radius);
    point[1] = initial[1] + math_random_signed_float_range(0, radius);
    point[2] = initial[2] + math_random_signed_float_range(0, radius);
    speed = math_random_float_range(radius * PAL_SPEED(PER_SEC_SQ(30)),
                          radius * PAL_SPEED(PER_SEC(1)));
    tilt = math_random_signed_float_range(0, DEG(80));
    yaw = FastAddRotations(heading, math_random_signed_float_range(0, DEG(90)));
    vec_build_spherical_offset(velocity, speed, yaw, tilt);
    particle = part_spawn_spinning_spark_pal(0, 1.0f, 1.01f, radius * 210000.0f,
                             point, -1, velocity, 0x307F7F7F, 0);
    if (particle != 0) {
        particle->blend = 0x48;
        particle->timer = PAL_FRAMES(math_random_int_range(40, 70));
        particle->draw_range = FloatToInt(4.0f) + 0x60;
        data = particle->data;
        *(float *)(data + 0x1C) = IntToFloat(((int)((math_random_int_range(1, 10))) * 5 + 2) / 6);
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = (*(unsigned char *)((char *)particle + 0xA));
        particle->texture = g_smoke_particle_colors[1];
    }
}
