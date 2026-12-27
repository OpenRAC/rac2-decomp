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
    CameraSystem *input = (CameraSystem *)(*(char **)(obj + 0x70) + 0x50);
    char blend[16];
    char scratch[16];

    state->to_view[0][0] = (input->view_matrix[2][2]
                            / (input->view_matrix[3][2] * DEG(1)))
                           * state->follow.side_dist;
    state->to_view[0][1] = (-input->view_matrix[2][1]
                            / (input->view_matrix[3][1] * DEG(1)))
                           * state->follow.up_dist;
    FastVecScale(blend, obj_alias, state->follow.hero_dist);
    FastVecAdd(blend, obj_alias + 0x30, blend);
    FastVecScale(scratch, obj_alias + 0x10, state->to_view[0][0]);
    FastVecAdd(blend, blend, scratch);
    FastVecScale(scratch, obj_alias + 0x20, state->to_view[0][1]);
    FastVecAdd(state->to_view[2], blend, scratch);
}
