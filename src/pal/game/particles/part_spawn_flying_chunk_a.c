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
    Moby *self = CreateMoby(MOBY_CLASS_THROWN_BURST_PROJECTILE);
    ThrownBurstVars *state;
    int flags;

    if (self != 0) {
        state = self->pvars;
        state->owner = id;
        vec_copy(self->position, data);
        vec_copy(state->velocity, source);
        state->unk_10 = 0;
        state->unk_14 = math_random_signed_float_range(180.0f, 360.0f) * 0.0003490659f;
        state->unk_18 = math_random_signed_float_range(180.0f, 360.0f) * 0.0003490659f;
        flags = 0xFF;
        self->draw_dist = flags;
        self->update_dist = flags;
        self->scale *= 0.5f;
        self->state = 0;
        state->burst_delay = 0x19;
        refresh_moby_spatial_bounds(self);
    }
    return self;
}
