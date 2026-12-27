#include "common.h"
#include "moby_classes.h"
#include "pvars/projectile4850.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* Spawns an object of type 0x12F2 and fills its position and its sub-record vector. */
/* Creates a Yeedil shot at a position with a direction and a size, owned by another object. */
char *projectile_spawn_l20(char *owner, char *position, char *direction, float radius) {
    Projectile4850Vars *vars;
    Moby *moby = CreateMoby(MOBY_CLASS_PROJECTILE_5);

    if (moby != 0) {
        *(int *)&moby->parent = (int)owner;
        vec_copy(moby->position, position);
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        vec_copy(vars->velocity, direction);
        vars->radius = radius;
        vars->life = 0x12C;
    }
    return moby;
}
