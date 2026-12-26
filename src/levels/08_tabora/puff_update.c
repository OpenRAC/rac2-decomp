#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);

typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} Quad __attribute__((aligned(16)));

/* Waits for a trigger and then keeps puffing out a small burst of effect particles until the object is removed. */
void puff_update(Moby *moby) {
    int state = moby->state;
    Quad puff;

    switch (state) {
    case 0:
        moby->state = 1;
        break;
    case 1:
        if (moby->command != 0)
            moby->state = 2;
        break;
    case 2:
        qzero(&puff);
        puff.f[2] = 0.15f;
        part_spawn_masked_debris(moby, 0x7F, &puff, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        DeleteMoby(moby);
        break;
    }
}
