#include "common.h"
#include "pal_units.h"
#include "game/particles.h"
#include "vector_math.h"

extern float g_sprite_trail_offsets[][4];

/* Six sparks from the table, each placed by the object's matrices and given a
   small random drift; `height` lifts the drift's z. */
void part_spawn_object_sparks_pal(char *object, float height)
{
    float from[3] __attribute__((aligned(16)));
    float to[3] __attribute__((aligned(16)));
    float position[3] __attribute__((aligned(16)));
    int i;

    for (i = 0; i < 6; i++) {
        from[0] = math_random_float_range(-PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(1)));
        from[1] = math_random_float_range(-PAL_SPEED(PER_SEC(1)), PAL_SPEED(PER_SEC(1)));
        from[2] = height + math_random_float_range(-PAL_SPEED(PER_SEC_SQ(15)), PAL_SPEED(PER_SEC_SQ(15)));
        from[3] = 0.4f;
        qcopy(to, from);
        to[3] = 0.6f;
        qcopy(position, g_sprite_trail_offsets[i]);
        matrix_mul_vec3(position, position, object + 0xC0);
        FastVecAdd(position, position, object + 0x10);
        part_spawn_trail(position, from, to, 0x30F0F0F0, 0x14F0F0F0, 3, 3, math_random_int_below(3) + 3, 0x17);
    }
}
