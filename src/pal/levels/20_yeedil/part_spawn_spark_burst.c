#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"

#include "structs/hero.h"
#include "structs/particle.h"

extern char *SpawnSpinningSparkParticle_pal(char *p, float fa, float fb, float fc, float fd, int v, char *local,
                            unsigned int color, int flag);
extern void *part_spawn_cloud_pal(float *out, float *dir, int a, int b, unsigned int color, int id,
                           float fa, float fb, float fc, float fd, float fe);
extern CameraSystem g_camera_l20;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ f32 unk_1C;
} PartSpawnSparkBurstSmokeExt;

/* Throws 20 bursts of sparks and smoke out from a point. */
void part_spawn_spark_burst_l20_pal(float *origin)
{
    float to_camera[4];
    float dir[4];
    float out[4];
    float ang;
    float scale;
    float mag;
    float angle;
    float rand_value;
    int id;
    int i;
    Particle *smoke;
    PartSpawnSparkBurstSmokeExt *smoke_ext;

    FastVecSub(to_camera, g_camera_l20.pos, origin);
    ang = fast_arc_tan(to_camera[0], to_camera[1]);

    for (i = 19; i >= 0; i--) {
        rand_value = math_random_float_range(0.2f, 3.0f);
        FastVecScale(dir, g_hero.gravity_dir, -(rand_value * PAL_SPEED(PER_SEC(1))));
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        rand_value = math_random_float_range(0.3f, 0.75f) * 210000.0f;
        out[0] = origin[0] + math_random_signed_float_range(0.0f, 0.2f);
        out[1] = origin[1] + math_random_signed_float_range(0.0f, 0.2f);
        out[2] = origin[2] + math_random_signed_float_range(0.0f, 0.2f);
        smoke = SpawnSpinningSparkParticle_pal((char *)out, 0.0f, 1.0f, 1.01f, rand_value, id, (char *)dir, 0x7F202020, 0);
        if (smoke != 0) {
            smoke_ext = smoke->data;
            smoke->blend = 0x44;
            smoke->timer = 0x4B;
            smoke->draw_range = FloatToInt(4.0f) + 0x40;
            smoke_ext->unk_1C = IntToFloat(4);
            smoke_ext->unk_04 = 3;
            smoke_ext->unk_0A = 0x30;
            smoke_ext->unk_0B = *(unsigned char *)(&smoke->timer);
        }
        scale = math_random_float_range(1.0f, 2.0f);
        mag = math_random_float_range(0.0f, DEG(80));
        angle = FastAddRotations(ang, math_random_signed_float_range(0.0f, DEG(80)));
        vec_build_spherical_offset(dir, scale * PAL_SPEED(PER_SEC(1)), angle, mag);
        out[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        out[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        out[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        part_spawn_cloud_pal(out, dir, 25, 127, 0x007F7F7F, id,
                      math_random_float_range(0.1f, 0.5f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
