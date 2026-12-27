#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l10;
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} PartSpawnSmokePuffData;

/* Throws out one dark puff of smoke from the object, flying away at a random angle. A
   nonzero joint makes it a slower, flatter puff. */
void part_spawn_smoke_puff(Moby *object, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    Particle *particle;
    PartSpawnSmokePuffData *data;
    int one = 1;

    vec_copy(initial, object->position);
    heading = fast_arc_tan(g_camera_l10.pos[0] - object->position[0],
                            g_camera_l10.pos[1] - object->position[1]);
    point[0] = initial[0] + math_random_signed_float_range(0, radius);
    point[1] = initial[1] + math_random_signed_float_range(0, radius);
    point[2] = initial[2] + math_random_signed_float_range(0, radius);
    if (joint != 0) {
        speed = math_random_float_range(radius * PER_SEC(1), radius * 2 * PER_SEC(1));
        tilt = math_random_signed_float_range(0, DEG(80));
    } else {
        speed = math_random_float_range(radius * 2 * PER_SEC(1), radius * PER_SEC(4));
        tilt = math_random_signed_float_range(DEG(40), DEG(50));
    }
    yaw = FastAddRotations(heading, math_random_signed_float_range(0, DEG(90)));
    vec_build_spherical_offset(velocity, speed, yaw, tilt);
    particle = SpawnSpinningSparkParticle(point, 0, 1.0f, 1.01f, -one, velocity, radius * 210000.0f, 0x101010, 0);
    if (particle != 0) {
        particle->blend = 0x44;
        particle->timer = math_random_int_range(40, 70);
        particle->draw_range = FloatToInt(4.0f) + 0x60;
        data = particle->data;
        data->unk_1C = IntToFloat(math_random_int_range(1, 10));
        data->unk_04 = 3;
        ((u8 *)data)[0xA] = 0x7F;
        ((u8 *)data)[0xB] = (*(unsigned char *)(&particle->timer));
    }
}
