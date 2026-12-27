#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern CameraSystem g_camera_l00;
extern void *part_spawn_spinning_debris_pal(float *, float *, int, int, int);
#include "structs/vector.h"

/* Emits ten particles at POSITION: one thrown towards g_camera_eye_l00 with a random spread, then
   nine at random upward angles turned by the object's matrix, about a third of them (rand() % 3
   == 0) in mode 1. */
void part_spawn_blast_sparks_pal(Moby *object, float *position)
{
    Vector to_camera, velocity, random;
    float distance;
    int divisor = 3;
    int i = 8;
    int mode;

    FastVecSub(to_camera, g_camera_l00.pos, position);
    distance = FastVecLength(to_camera);
    *(VecQuad *)random = 0;
    random[0] = math_random_float_range(-1.0f, 1.0f);
    random[1] = math_random_float_range(-1.0f, 1.0f);
    random[2] = math_random_float_range(-1.0f, 1.0f);
    to_camera[2] += distance * 0.5f;
    vec_copy(velocity, random);
    vec_scale_to_length(velocity, velocity, distance * 0.004f);
    vec_scale_to_length(to_camera, to_camera, (distance + distance) * PAL_SPEED(PER_SEC(1)));
    FastVecAdd(velocity, velocity, to_camera);
    clamp_vector_length(velocity, velocity, PAL_SPEED(PER_SEC(10)));
    part_spawn_spinning_debris_pal(position, velocity, math_random_int_range(50, 75), 0, 0);
    for (; i >= 0; i--) {
        float pitch, yaw, speed;

        mode = 0;
        pitch = math_random_float_range(DEG_PER_SEC(900), DEG(75));
        yaw = math_random_angle();
        speed = math_random_float_range(8.0f, 12.0f);
        vec_build_spherical_offset(random, speed * PAL_SPEED(PER_SEC(1)), yaw, pitch);
        random[2] += 0.060000002f;
        if (rand() % divisor == 0)
            mode = 1;
        matrix_mul_vec3(random, random, object->rot_rows[0]);
        part_spawn_spinning_debris_pal(position, random, math_random_int_range(50, 75), mode, 0);
    }
}
