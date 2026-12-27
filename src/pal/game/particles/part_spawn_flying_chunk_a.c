#include "common.h"
#include "moby_classes.h"
#include "pvars/thrown_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"


/* Creates a small flying object (class 3031) at a given place, with a random spin. */
char *part_spawn_flying_chunk_a_pal(int id, void *data, void *source)
{
    Moby *moby = CreateMoby(MOBY_CLASS_THROWN_BURST_PROJECTILE);
    ThrownBurstVars *vars;
    int always;

    if (moby != 0) {
        vars = moby->pvars;
        vars->owner = id;
        vec_copy(moby->position, data);
        vec_copy(vars->velocity, source);
        vars->unk_10 = 0;
        vars->unk_14 = math_random_signed_float_range(180.0f, 360.0f) * 0.0003490659f;
        vars->unk_18 = math_random_signed_float_range(180.0f, 360.0f) * 0.0003490659f;
        always = 0xFF;
        moby->draw_dist = always;
        moby->update_dist = always;
        moby->scale *= 0.5f;
        moby->state = 0;
        vars->burst_delay = 0x19;
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
