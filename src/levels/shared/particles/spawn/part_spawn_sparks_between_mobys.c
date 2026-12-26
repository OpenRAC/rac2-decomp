#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


extern int g_moby_link_spark_count __attribute__((sda));
extern float g_moby_link_spark_max_life __attribute__((sda));
extern float g_moby_link_spark_scale __attribute__((sda));
extern int func_1163B0(void); /* rand */
extern void add_vectors(void *out, void *a, void *b);
extern Particle *part_spawn_hero_relative(void *position, void *velocity, int color, int life, int spin,
                                          int follows_hero, float size);
/* swap16 is private to this unit: retail swaps the two 16-byte values with lq/lq/sq/sq through the parameters' stack homes, which plain C does not emit. Allowed by owner ruling (2026-11-09). */
static __inline__ void swap16(void *x, void *y) {
    __asm__ __volatile__("lq $2,0x0(%0)\n\tlq $3,0x0(%1)\n\tsq $2,0x0(%1)\n\tsq $3,0x0(%0)"
                         : : "r"(x), "r"(y) : "$2", "$3", "memory");
}

/* Throws sparks between two mobys of the same class: each starts at one of them and flies towards the other. */
void part_spawn_sparks_between_mobys(Moby *from, Moby *to)
{
    float along[4], position[4], to_other[4];
    int i, life;
    u8 life_byte;
    float distance;

    if (!to || (to->oclass != from->oclass)) {
        return;
    }
    if (to->state != MOBY_FREE) {
        if (to->state != MOBY_DELETED) {
            for (i = 0; i < g_moby_link_spark_count;) {
                /* Half of them fly the other way. */
                if (func_1163B0() & 1) {
                    swap16(&from, &to);
                }
                i++;
                *(VecQuad *)position = *(VecQuad *)from->position;
                life = FloatToInt(math_random_float_range(g_moby_link_spark_max_life * 0.5f,
                                                          g_moby_link_spark_max_life));
                life_byte = life;
                FastVecSub(to_other, to->position, position);
                *(VecQuad *)along = *(VecQuad *)to_other;
                distance = FastVecLength(along);
                FastVecScale(along, along, math_random_float_range(0, 0.9f));
                /* BUG: this place on the line is not used, so every spark starts at the moby (assumed). */
                add_vectors(to_other, position, along);
                vec_scale_to_length(along, along,
                                    math_random_float_range(1.0f / 6.0f, distance / IntToFloat(life * 4)));
                {
                    int spin = math_random_int_below(255);

                    part_spawn_hero_relative(position, along, 0x604040FF, life_byte, (u8)spin, 0,
                                             g_moby_link_spark_scale);
                }
            }
        }
    }
}
