#include "names.h"
/* Copies the quad at +0x10 of the object to the stack with the approved qcopy helper and
   stores func_L08_003D8290(&copy, v + 3, v - 20), v the float at +0x3E8 of its state, at
   +0x434 of the state. */
#include "common.h"
#include "pvars/crawler.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float coll_find_ground_height_between(void *, float, float);

/* Finds the ground height below the object and stores it in its private data. */
void moby_store_ground_height(Moby *moby) {
    VecQuad position;
    CrawlerVars *vars = moby->pvars;
    float base_height;
    qcopy(&position, moby->position);
    base_height = vars->target_position[2];
    vars->ground_z = coll_find_ground_height_between(&position, base_height + 3.0f, base_height - 20.0f);
}
