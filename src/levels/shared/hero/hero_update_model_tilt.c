#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"


/* Updates the hero model for one special state. It tilts the model and copies a height value onto it, then moves the model by a small offset. */
void hero_update_model_tilt(void)
{
    Hero *hero = &g_hero;
    float offset[4];
    float matrix[16];

    if (hero->state.current == HERO_STATE_FREEZE_IN_WATER)
        moby_bob(hero->moby, &hero->bob_phase, &hero->bob_offset, 0.3f, 0.1163553f, -1.0f);
    if (hero->grind_rolls == 0)
        return;
    if (hero->rail_switching != 0)
        return;
    hero->moby->rot[1] = hero->grind_roll;
    *(VecQuad *)offset = 0;
    offset[2] = 2.0f;
    euler_to_matrix(matrix, hero->moby->rot);
    transform_vector(offset, offset, matrix);
    FastVecAdd(hero->moby->position, (&hero->motion), offset);
}
