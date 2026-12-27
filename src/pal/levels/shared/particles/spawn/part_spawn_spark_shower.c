#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "structs/particle.h"
#include "pal_frames.h"

extern char *SpawnSpinningSparkParticle_pal(float fa, float fb, float fc, float fd, char *p, int z,
                     char *direction, unsigned int color, int one);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
} PartSpawnSparkShowerExtra;

/* Runs 20 direction iterations; the first two calls each pass integer 2 to the same bound target; on each non-null final result, stores a short at +10, an int at +36, and bytes at +42 and +43. */
void part_spawn_spark_shower_l00_pal(char *unused, char *origin)
{
    char direction[16];
    float speed;
    int i;
    unsigned int shade;
    unsigned int shade_high;
    unsigned int color_bits;
    Particle *particle;

    i = 19;
    do {
        math_random_int_below(2);
        i = i - 1;
        math_random_int_below(2);
        speed = math_random_float_range(70000.0f, 150000.0f);
        shade = math_random_int_range(10, 127);
        shade_high = (shade << 8) | 0x7f000000;
        color_bits = (shade << 16) | shade_high;
        shade = color_bits | shade;
        vec_random_direction(direction, PAL_SPEED(0.000016666669f),
                0.008f);
        particle = SpawnSpinningSparkParticle_pal(0.3f, 1.0f, 1.01f, speed, origin, 0, direction, shade, 1);
        if (particle != 0) {
            PartSpawnSparkShowerExtra *extra = particle->data;

            particle->timer = PAL_FRAMES(120);
            extra->unk_04 = 2;
            extra->unk_0A = 127;
            extra->unk_0B = *(unsigned char *)(&particle->timer);
        }
    } while (i >= 0);
}
