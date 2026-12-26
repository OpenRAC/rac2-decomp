#include "common.h"
#include "pvars/projectile4850.h"
#include "structs/moby.h"
#include "structs/vector.h"



/* Spawns an object of type 0x12F2 and fills its position and its sub-record vector. */
/* Creates a Yeedil shot at a position with a direction and a size, owned by another object. */
char *projectile_l20_spawn(char *owner, char *position, char *direction, float radius) {
    Projectile4850Vars *vars;
    Moby *moby = CreateMoby(0x12F2 /* moby class 4850 */);

    if (moby != 0) {
        *(int *)&moby->parent = (int)owner;
        *(VecQuad *)moby->position = *(VecQuad *)position;
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        *(VecQuad *)vars->unk_10 = *(VecQuad *)direction;
        vars->radius = radius;
        vars->unk_20 = 0x12C;
    }
    return moby;
}
