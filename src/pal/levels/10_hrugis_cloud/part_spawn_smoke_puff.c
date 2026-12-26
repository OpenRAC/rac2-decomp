#include "names.h"
/* part_spawn_smoke_puff_pal, the PAL copy of part_spawn_smoke_puff: the same C, where the
 * 1/60 and 4/60 speeds become 1/50 and 4/50 and two frame counts scale by 5/6. */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l10_state;
extern unsigned char *SpawnSpinningSparkParticle(float, float, float, float,
                                    void *, int, void *, int, int);

/* Spawns one spinning spark of smoke around an object, thrown away from the camera (PAL copy of part_spawn_smoke_puff, 50 Hz timings). */
void part_spawn_smoke_puff_pal(Moby *object, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    Particle *particle;
    unsigned char *data;
    int one = 1;

    vec_copy(initial, object->position);
    heading = fast_arc_tan(g_camera_l10_state.pos[0] - object->position[0],
                            g_camera_l10_state.pos[1] - object->position[1]);
    point[0] = initial[0] + math_random_signed_float_range(0, radius);
    point[1] = initial[1] + math_random_signed_float_range(0, radius);
    point[2] = initial[2] + math_random_signed_float_range(0, radius);
    if (joint != 0) {
        speed = math_random_float_range(radius * PAL_SPEED(PER_SEC(1)), radius * 2 * PAL_SPEED(PER_SEC(1)));
        tilt = math_random_signed_float_range(0, DEG(80));
    } else {
        speed = math_random_float_range(radius * 2 * PAL_SPEED(PER_SEC(1)), radius * PAL_SPEED(PER_SEC(4)));
        tilt = math_random_signed_float_range(DEG(40), DEG(50));
    }
    yaw = FastAddRotations(heading, math_random_signed_float_range(0, DEG(90)));
    vec_build_spherical_offset(velocity, speed, yaw, tilt);
    particle = SpawnSpinningSparkParticle(0, 1.0f, 1.01f, radius * 210000.0f,
                             point, -one, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->blend = 0x44;
        particle->timer = PAL_FRAMES(math_random_int_range(40, 70));
        particle->draw_range = FloatToInt(4.0f) + 0x60;
        data = particle->data;
        *(float *)(data + 0x1C) = IntToFloat((math_random_int_range(1, 10) * 5 + 2) / 6);
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = (*(unsigned char *)(&particle->timer));
    }
}
