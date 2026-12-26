#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));


/* Spawns an object of type 0x12F2 and fills its position and its sub-record vector. */
/* Creates a Yeedil shot at a position with a direction and a size, owned by another object. */
char *projectile_l20_spawn(char *owner, char *position, char *direction, float radius) {
    char *vars;
    Moby *moby = CreateMoby(0x12F2 /* moby class 4850 */);

    if (moby != 0) {
        *(int *)&moby->parent = (int)owner;
        *(TI128 *)moby->position = *(TI128 *)position;
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        *(TI128 *)(vars + 0x10) = *(TI128 *)direction;
        *(float *)(vars + 0x2C) = radius;
        *(int *)(vars + 0x20) = 0x12C;
    }
    return moby;
}
