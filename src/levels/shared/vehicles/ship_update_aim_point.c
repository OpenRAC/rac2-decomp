#include "common.h"
#include "units.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "vector_math.h"


/* Works out where the ship is aiming from its lean and turn, and stores that aim point in the driven moby. */
void ship_update_aim_point(char *obj, Moby *moby)
{
    CameraSystem *state = moby->pvars;
    char *obj_alias = obj;
    char *input = *(char **)(obj + 0x70) + 0x50;
    char blend[16];
    char scratch[16];

    *(float *)((char *)state + 0x0) = (*(float *)(input + 0x68)
                            / (*(float *)(input + 0x78) * DEG(1)))
                           * state->follow.side_dist;
    state->to_view[0][1] = (-*(float *)(input + 0x64)
                            / (*(float *)(input + 0x74) * DEG(1)))
                           * state->follow.up_dist;
    FastVecScale(blend, obj_alias, state->follow.hero_dist);
    FastVecAdd(blend, obj_alias + 0x30, blend);
    FastVecScale(scratch, obj_alias + 0x10, *(float *)((char *)state + 0x0));
    FastVecAdd(blend, blend, scratch);
    FastVecScale(scratch, obj_alias + 0x20, state->to_view[0][1]);
    FastVecAdd(state->to_view[2], blend, scratch);
}
