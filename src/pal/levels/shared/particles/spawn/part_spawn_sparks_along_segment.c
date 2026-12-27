#include "common.h"
#include "vector_math.h"
#include "structs/particle.h"

#define ALPHA 0x7F000000

extern char *SpawnSpinningSparkParticle_pal(float,float,float,float,char *,int,char *,unsigned int,int);

/* Spawn six sparks along a segment centred on pos and running along direction. */
void part_spawn_sparks_along_segment_pal(void *unused, void *position, void *direction)
{
    float place[4], half_unit[4], local[4];
    float length = FastVecLength(direction);
    float size;
    int i;
    unsigned int gray, green, color;
    unsigned int alpha;
    Particle *particle;

    if (length == 0.0f)
        return;

    {
        float inverse;

        inverse = 1.0f / length;
        FastVecScale(half_unit, direction, inverse * 0.5f);
    }
    FastVecAdd(place, position, half_unit);

    alpha = ALPHA;
    for (i = 5; i >= 0; i--) {
        /* Nothing uses these two. */
        math_random_int_below(2);
        math_random_int_below(2);
        size = math_random_float_range(70000.0f, 150000.0f);
        gray = math_random_int_range(10, 127);
        green = (gray << 8) | alpha;
        color = (gray << 16) | green;
        gray = color | gray;
        vec_random_direction(local, 2.0000003e-05f, 0.008f);
        particle = SpawnSpinningSparkParticle_pal(0.3f, 1.0f, 1.01f, size, (char *)place, 0, (char *)local, gray, 1);
        if (particle != 0) {
            char *ext = particle->data;

            particle->timer = 100;
            *(int *)(ext + 4) = 2;
            ext[10] = 127;
            ext[11] = *(unsigned char *)((u8 *)particle + 0xA);
        }
    }
}
