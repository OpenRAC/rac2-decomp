#include "common.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "structs/moby.h"
#include "pvars/simple_projectile.h"

/* Creates a moby of class 3755 at the given position and fills in its start vector, direction and owner. */
Moby *projectile_create(int owner, VecQuad *pos, void *target_pos, VecQuad *start_vec)
{
    Moby *moby;
    SimpleProjectileVars *vars;

    moby = CreateMoby(MOBY_CLASS_EXPLODING_TRAIL_PROJECTILE);
    if (moby != 0) {
        vars = moby->pvars;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        moby->state = 0;
        *(VecQuad *)moby->position = *pos;
        *(VecQuad *)vars = *start_vec;
        vars->effect_slot = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
        FastVecSub(vars->to_target, target_pos, pos);
        vars->owner = owner;
    }
    return moby;
}
