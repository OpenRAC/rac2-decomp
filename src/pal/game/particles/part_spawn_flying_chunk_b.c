#include "common.h"
#include "pvars/falling_chunk.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float math_random_float_range(float, float);
extern void func_002A0F48(void *);

/* Creates a flying chunk moby at data, moving by source, with random spin; starts fully opaque
   and half size (PAL: same as USA v1.01). */
char *part_spawn_flying_chunk_b_pal(int id, void *data, void *source)
{
    Moby *self = CreateMoby(0xBD8);
    FallingChunkVars *state;
    int alpha;

    if (self != 0) {
        state = self->pvars;
        state->owner = id;
        *(VecQuad *)self->position = *(VecQuad *)data;
        *(VecQuad *)state->velocity = *(VecQuad *)source;
        state->unk_10 = 0;
        state->pitch_speed = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        state->yaw_speed = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        self->state = 0;
        alpha = 0xFF;
        self->draw_dist = alpha;
        self->update_dist = alpha;
        self->scale *= 0.5f;
        func_002A0F48(self);
    }
    return self;
}
