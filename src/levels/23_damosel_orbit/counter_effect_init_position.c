#include "common.h"
#include "structs/moby.h"

typedef int Quadword __attribute__((mode(TI)));
extern void moby_set_state(u8 *, u8, int);

/* Sets up the object the first time it runs: places it at a fixed spot and starts its first state. */
void counter_effect_init_position(Moby *object) {
    float position[4];
    int *state = object->pvars;
    if (object->state == 0) {
        object->draw_dist = 0x50;
        object->update_dist = 0xFF;
        state[0] = 0;
        state[1] = 0;
        *(Quadword *)position = 0;
        position[0] = 500.0f;
        position[1] = 500.0f;
        position[2] = 585.0f;
        *(Quadword *)object->position = *(Quadword *)position;
        moby_set_state(object, 1, 0);
    }
}
