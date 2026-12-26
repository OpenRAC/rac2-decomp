#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


/* Moves the object the hero is holding to a spot just in front of the hero. */
void hero_place_held_object_in_front(void)
{
    Vec4 offset;
    VecQuad matrix[4];
    if (g_hero.grind_rolls != 0 && g_hero.rail_switching == 0) {
        g_hero.moby->rot[1] = g_hero.grind_roll;
        offset.q = 0;
        offset.f[2] = 2.0f;
        euler_to_matrix(matrix, g_hero.moby->rot);
        transform_vector(&offset, &offset, matrix);
        FastVecAdd(g_hero.moby->position, g_hero.motion.pos, &offset);
    }
}
