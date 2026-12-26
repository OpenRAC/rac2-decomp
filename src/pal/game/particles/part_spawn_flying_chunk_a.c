#include "common.h"
#include "structs/moby.h"

typedef int Quadword __attribute__((mode(TI)));
extern float math_random_signed_float_range(float, float);
extern void func_002A0F48(void *);

/* Creates a small flying object (class 3031) at a given place, with a random spin. */
char *part_spawn_flying_chunk_a_pal(int id, void *data, void *source)
{
    Moby *self = CreateMoby(0xBD7);
    char *state;
    int flags;

    if (self != 0) {
        state = self->pvars;
        *(int *)(state + 0x40) = id;
        *(Quadword *)self->position = *(Quadword *)data;
        *(Quadword *)state = *(Quadword *)source;
        *(int *)(state + 0x10) = 0;
        *(float *)(state + 0x14) = math_random_signed_float_range(180.0f, 360.0f) * 0.0003490659f;
        *(float *)(state + 0x18) = math_random_signed_float_range(180.0f, 360.0f) * 0.0003490659f;
        flags = 0xFF;
        self->draw_dist = flags;
        self->update_dist = flags;
        self->scale *= 0.5f;
        self->state = 0;
        *(int *)(state + 0x5C) = 0x19;
        func_002A0F48(self);
    }
    return self;
}
