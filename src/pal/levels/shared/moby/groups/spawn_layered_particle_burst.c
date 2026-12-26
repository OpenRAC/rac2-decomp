#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"

#include "structs/hero.h"
#include "structs/vector.h"
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    unsigned char pad0[3];
    unsigned char flags;
    unsigned char pad4[5];
    unsigned char tile;
    union { short frames; unsigned char bytes[2]; } life;
} ContactParticle;
extern char *part_spawn_spinning_spark_pal(void *, float, float, float, int, void *, float, unsigned int, int);
extern char *part_spawn_cloud_pal(void *, void *, unsigned int, int, int, int, float, float, float, float, float);
extern char *part_spawn_spark_pal(void *, void *, int, int, int, int, int, int, int, float);

/* Spawn layered particles and two falling streaks at the supplied position. */
void SpawnLayeredParticleBurst_pal(void *owner, void *position)
{
    Vector rotation, direction, base, origin, velocity, jitter, drift, offset, scatter;
    float angle = 0.0f;
    int count;

    *(VecQuad *)base = 0;
    base[0] = 0.3f;
    base[1] = -1.0f;
    base[3] = 1.0f;
    qcopy(origin, position);
    math_apply_axis_rotation_to_quat(base, *(Vector *)g_hero.basis, *(Vector *)g_hero.basis[1], DEG(20));
    qcopy(direction, base);
    /* This clear precedes every read of drift; surrounding objects do not alias it. */
    qzero_nc(drift);
    if (g_hero.grounded_frames)
        FastVecScale(drift, *(Vector *)g_hero.motion.displacement, 1.7f);
    FastVecScale(offset, *(Vector *)g_hero.basis, 0.4f);
    FastVecAdd(origin, origin, offset);
    for (count = 19; count >= 0; count--) {
        ContactParticle *particle;
        float size;
        int spin;
        angle = FastAddRotations(angle, math_random_float_range(0.0f, DEG(36)));
        FastVecScale(velocity, direction, math_random_float_range(0.24000001f, PAL_SPEED(PER_SEC(16))));
        FastVecAdd(velocity, velocity, drift);
        jitter[0] = origin[0] + math_random_signed_float_range(0.0f, 0.3f);
        jitter[1] = origin[1] + math_random_signed_float_range(0.0f, 0.3f);
        jitter[2] = origin[2] + math_random_signed_float_range(0.0f, 0.3f);
        spin = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        size = math_random_float_range(0.2f, 0.75f) * 210000.0f;
        particle = part_spawn_spinning_spark_pal(jitter, 0.0f, 1.0f, 1.01f, spin,
                                 *(Vector *)g_hero.motion.displacement, size, 0x7F202020, 0);
        if (particle) {
            char *tail = (u8 *)particle + 0x20;
            particle->flags = 0x44;
            particle->life.frames = 50;
            particle->tile = FloatToInt(4.0f) + 0x40;
            *(float *)(tail + 0x1C) = IntToFloat(4);
            *(int *)(tail + 4) = 3;
            *(unsigned char *)(tail + 0xA) = 0x30;
            *(unsigned char *)(tail + 0xB) = particle->life.bytes[0];
        }
        jitter[0] = origin[0] + math_random_signed_float_range(0.0f, 0.6f);
        jitter[1] = origin[1] + math_random_signed_float_range(0.0f, 0.6f);
        jitter[2] = origin[2] + math_random_signed_float_range(0.0f, 0.6f);
        size = math_random_float_range(0.2f, 1.75f) * 210000.0f;
        FastVecSub(jitter, jitter, velocity);
        part_spawn_cloud_pal(jitter, velocity, 5, 0x7F, 0x404040, spin,
                      size, 500.0f, 0.95f, 0.0f, 0.0f);
        if (math_fabs(angle) > 0.00001f) {
            math_build_axis_angle_quat(rotation, (int)*(Vector *)g_hero.basis, angle);
            vec_rotate_by_quaternion(direction, base, rotation);
        }
    }
    {
        int streak_count;
        float speed = math_random_float_range(8.0f, 12.0f);
        float scale = 0.5f;
        FastVecScale(base, *(Vector *)g_hero.basis, speed * (0.020000001f));
        for (streak_count = 1; streak_count >= 0; streak_count--) {
            float cone = math_random_float_range(DEG_PER_SEC(900), DEG(80));
            float heading = math_random_angle();
            float length = math_random_float_range(7.0f, 10.5f);
            int first_color, second_color, life;
            vec_build_spherical_offset(scatter, scale * (0.020000001f) * length, heading, cone);
            FastVecAdd(scatter, scatter, base);
            scatter[2] += 0.060000002f;
            first_color = gfx_swap_packed_color_channels(0x4F007FFF, 0);
            second_color = gfx_swap_packed_color_channels(0x1F00007F, 0);
            life = math_random_int_range(50, 100);
            part_spawn_spark_pal(position, scatter, first_color, second_color, life, 1, -1, -1, 0, scale * 40000.0f);
        }
    }
}
