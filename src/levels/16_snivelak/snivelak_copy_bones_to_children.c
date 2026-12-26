#include "common.h"
#include "pvars/snivelak.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_transform_joint_point(char *, int, char *);
extern void copy_matrix3x4(void *, void *);
extern void func_002A0F48(void *);

/* Copies body and arm bone transforms to the corresponding child objects. */
void snivelak_copy_bones_to_children(Moby *moby)
{
    float bone[16] __attribute__((aligned(16)));
    SnivelakVars *state = moby->pvars;
    u8 *body = state->body;
    u8 **arms = (u8 **)&state->first_light;
    int i;
    moby_transform_joint_to_world((char *)moby, 2, (char *)(body + 0x10));
    *(float *)(body + 0xf8) = moby->rot[2];
    *(float *)(((u8 *)state->body) + 0x48) = moby->anim_speed;
    func_002A0F48(state->body);
    for (i = 0; i < 2; i++, arms++) {
        u8 *arm;
        moby_transform_joint_point((char *)body, i, (char *)bone);
        copy_matrix3x4(*arms + 0xc0, bone);
        arm = *arms;
        *(VecQuad *)(arm + 0x10) = *(VecQuad *)(bone + 0xC);
        func_002A0F48(arm);
    }
}
