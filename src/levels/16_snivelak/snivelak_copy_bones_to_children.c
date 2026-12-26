#include "common.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/gameplay.h"


/* Copies body and arm bone transforms to the corresponding child objects. */
void snivelak_copy_bones_to_children(Moby *moby)
{
    float bone[16] __attribute__((aligned(16)));
    SnivelakVars *state = moby->pvars;
    Moby *body = state->body;
    u8 **arms = (u8 **)&state->first_light;
    int i;
    moby_transform_joint_to_world((char *)moby, 2, (char *)(body->position));
    body->rot[2] = moby->rot[2];
    *(float *)(((u8 *)state->body) + 0x48) = moby->anim_speed;
    refresh_moby_spatial_bounds(state->body);
    for (i = 0; i < 2; i++, arms++) {
        u8 *arm;
        moby_transform_joint_point((char *)body, i, (char *)bone);
        copy_matrix3x4(*arms + 0xc0, bone);
        arm = *arms;
        *(VecQuad *)(arm + 0x10) = *(VecQuad *)(bone + 0xC);
        refresh_moby_spatial_bounds(arm);
    }
}
