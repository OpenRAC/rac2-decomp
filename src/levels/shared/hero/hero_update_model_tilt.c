#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"


/* Updates the hero model for one special state. It tilts the model and copies a height value onto it, then moves the model by a small offset. */
void hero_update_model_tilt(void)
{
    float offset[4];
    float matrix[16];

    if (g_hero.state.current == HERO_STATE_FREEZE_IN_WATER)
        moby_bob(g_hero.moby, &g_hero.bob_phase, &g_hero.bob_offset, 0.3f, DEG_PER_SEC(400), -1.0f);
    if (g_hero.grind_rolls == 0)
        return;
    if (g_hero.rail_switching != 0)
        return;
    g_hero.moby->rot[1] = g_hero.grind_roll;
    *(VecQuad *)offset = 0;
    offset[2] = 2.0f;
    euler_to_matrix(matrix, g_hero.moby->rot);
    transform_vector(offset, offset, matrix);
    FastVecAdd(g_hero.moby->position, (&g_hero.motion), offset);
}
