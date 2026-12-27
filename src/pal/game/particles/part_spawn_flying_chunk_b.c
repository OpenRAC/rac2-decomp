#include "common.h"
#include "moby_classes.h"
#include "pvars/falling_chunk.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"


/* Creates a flying chunk moby at data, moving by source, with random spin; starts fully opaque
   and half size (PAL: same as USA v1.01). */
char *part_spawn_flying_chunk_b_pal(int id, void *data, void *source)
{
    Moby *self = CreateMoby(MOBY_CLASS_FALLING_CHUNK);
    FallingChunkVars *state;
    int alpha;

    if (self != 0) {
        state = self->pvars;
        state->owner = id;
        vec_copy(self->position, data);
        vec_copy(state->velocity, source);
        state->unk_10 = 0;
        state->pitch_speed = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        state->yaw_speed = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        self->state = 0;
        alpha = 0xFF;
        self->draw_dist = alpha;
        self->update_dist = alpha;
        self->scale *= 0.5f;
        refresh_moby_spatial_bounds(self);
    }
    return self;
}
