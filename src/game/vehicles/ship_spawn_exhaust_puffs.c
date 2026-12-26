#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"

extern f32 g_exhaust_puff_offset[4] __attribute__((sda));

/* Two puffs at the object's offset point, each with a small random drift and growth. */
/* Puffs out two small clouds of smoke from the ship. */
void ship_spawn_exhaust_puffs(Moby *object)
{
    f32 position[4] __attribute__((aligned(16)));
    f32 from[4] __attribute__((aligned(16)));
    f32 to[4] __attribute__((aligned(16)));
    int i;

    matrix_mul_vec3(position, g_exhaust_puff_offset, object->rot_rows);
    FastVecAdd(position, position, object->position);
    for (i = 0; i < 2; i++) {
        from[0] = math_random_float_range(-PER_SEC_SQ(30), PER_SEC_SQ(30));
        from[1] = math_random_float_range(-PER_SEC_SQ(30), PER_SEC_SQ(30));
        from[2] = math_random_float_range(-PER_SEC_SQ(30), PER_SEC_SQ(30));
        from[3] = math_random_float_range(0.6f, 0.8f);
        qcopy(to, from);
        to[3] = from[3] + math_random_float_range(0.1f, 0.2f);
        part_spawn_trail(position, from, to, 0x30C0C0C0, 0x20C0C0C0, 4, 0x10, math_random_int_below(0xC) + 8, 0x17);
    }
}
