#include "common.h"
#include "structs/moby.h"

typedef int Quadword __attribute__((mode(TI)));
extern float math_random_float_range(float, float);
extern void func_002A0F48(void *);

/* Creates a flying chunk moby at data, moving by source, with random spin; starts fully opaque
   and half size (PAL: same as USA v1.01). */
char *part_spawn_flying_chunk_b_pal(int id, void *data, void *source)
{
    Moby *self = CreateMoby(0xBD8);
    char *state;
    int alpha;

    if (self != 0) {
        state = self->pvars;
        *(int *)(state + 0x30) = id;
        *(Quadword *)self->position = *(Quadword *)data;
        *(Quadword *)state = *(Quadword *)source;
        *(int *)(state + 0x10) = 0;
        *(float *)(state + 0x14) = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        *(float *)(state + 0x18) = math_random_float_range(180.0f, 360.0f) * 0.0003490659f;
        self->state = 0;
        alpha = 0xFF;
        self->draw_dist = alpha;
        self->update_dist = alpha;
        self->scale *= 0.5f;
        func_002A0F48(self);
    }
    return self;
}
