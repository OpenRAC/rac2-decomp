#include "common.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/moby.h"

/* Creates a moby of class 3755 at the given position and fills in its start vector, direction and owner. */
Moby *projectile_create(int owner, VecQuad *pos, void *target_pos, VecQuad *start_vec)
{
    Moby *moby;
    char *vars;

    moby = CreateMoby(0xEAB /* moby class 3755 */);
    if (moby != 0) {
        vars = moby->pvars;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        moby->state = 0;
        *(VecQuad *)moby->position = *pos;
        *(VecQuad *)vars = *start_vec;
        *(int *)(vars + 0x30) = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
        FastVecSub(vars + 0x20, target_pos, pos);
        *(int *)(vars + 0x34) = owner;
    }
    return moby;
}
