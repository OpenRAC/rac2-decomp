#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "vector_math.h"

extern CameraSystem g_camera_l00;
extern void *part_spawn_cloud_pal(float *, float *, int, int, unsigned int, int,
                          float, float, float, float, float);
extern char *SpawnSpinningSparkParticle_pal(char *p, float fa, float fb, float fc, float fd, int v, char *local,
                            unsigned int color, int flag);
extern void *part_spawn_cloud_pal(float *out, float *dir, int a, int b, unsigned int color, int id,
                           float fa, float fb, float fc, float fd, float fe);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ f32 unk_1C;
} PartSpawnImpactSparkBurstExtra;

/* Twenty times over: take the angle of the constant vector at g_camera_eye_l00 and the point,
   scale the hero facing direction by a random small amount, spawn a particle at the point
   jittered by a random amount on each axis and fill the new record's fields, then spawn a
   second particle along a random direction with a random magnitude; the original game role
   is unknown. */
void part_spawn_impact_spark_burst_l00_pal(float *origin)
{
    float toCamera[4];
    float dir[4];
    float spawnPos[4];
    float ang;
    float scale;
    float mag;
    float angle;
    float randomValue;
    int id;
    int i;
    Particle *particle;
    PartSpawnImpactSparkBurstExtra *extra;

    FastVecSub(toCamera, g_camera_l00.pos, origin);
    ang = fast_arc_tan(toCamera[0], toCamera[1]);

    for (i = 19; i >= 0; i--) {
        randomValue = math_random_float_range(0.2f, 3.0f);
        FastVecScale(dir, g_hero.gravity_dir, -(randomValue * PAL_SPEED(PER_SEC(1))));
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        randomValue = math_random_float_range(0.3f, 0.75f) * 210000.0f;
        spawnPos[0] = origin[0] + math_random_signed_float_range(0.0f, 0.2f);
        spawnPos[1] = origin[1] + math_random_signed_float_range(0.0f, 0.2f);
        spawnPos[2] = origin[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = SpawnSpinningSparkParticle_pal((char *)spawnPos, 0.0f, 1.0f, 1.01f, randomValue, id, (char *)dir, 0x7F202020, 1);
        if (particle != 0) {
            extra = particle->data;
            particle->blend = 0x44;
            particle->timer = 0x4B;
            particle->draw_range = FloatToInt(4.0f) + 0x40;
            extra->unk_1C = IntToFloat(4);
            extra->unk_04 = 3;
            extra->unk_0A = 0x30;
            extra->unk_0B = *(unsigned char *)(&particle->timer);
        }
        scale = math_random_float_range(1.0f, 2.0f);
        mag = math_random_float_range(0.0f, DEG(80));
        angle = FastAddRotations(ang, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(dir, scale * PAL_SPEED(PER_SEC(1)), angle, mag);
        spawnPos[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud_pal(spawnPos, dir, 25, 127, 0x007F7F7F, id,
                      math_random_float_range(0.1f, 0.5f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}

/* Twenty rounds: take the angle of the constant vector at g_camera_eye_l00 and the point,
   build a direction from a random step and a random magnitude, jitter the point by a
   random small amount on each axis and hand the result to the spawn helper with
   210000.0f, 500.0f, 1.0f, 0.0f and 1.0f; the original game role is unknown. */
void part_spawn_small_spark_burst_pal(float *origin)
{
    float toCamera[4];
    float direction[4];
    float spawnPos[4];
    float ang;
    float angle;
    float scale;
    float mag;
    float speed;
    int id;
    int i;

    FastVecSub(toCamera, g_camera_l00.pos, origin);
    ang = fast_arc_tan(toCamera[0], toCamera[1]);

    for (i = 19; i >= 0; i--) {
        scale = math_random_float_range(0.5f, 1.0f);
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        math_random_float_range(0.05f, 0.2f);
        speed = 210000.0f;
        mag = math_random_float_range(0.0f, DEG(80));
        angle = FastAddRotations(ang, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(direction, scale * PAL_SPEED(PER_SEC(1)), angle, mag);
        spawnPos[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        spawnPos[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud_pal(spawnPos, direction, 25, 127, 0x007F7F7F, id,
                      math_random_float_range(0.05f, 0.2f) * speed, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
