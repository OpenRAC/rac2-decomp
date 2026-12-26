#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BonesToVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ void *unk_1F0;
} BonesToVars;

typedef int BossQuadword __attribute__((mode(TI)));
extern void moby_transform_joint_point(char *, int, char *);
extern void copy_matrix3x4(void *, void *);
extern void func_002A0F48(void *);

/* Copies body and arm bone transforms to the corresponding child objects. */
void snivelak_copy_bones_to_children(Moby *moby)
{
    float bone[16] __attribute__((aligned(16)));
    BonesToVars *state = moby->pvars;
    u8 *body = state->unk_1F0;
    u8 **arms = (u8 **)((u8 *)state + 0x238);
    int i;
    moby_transform_joint_to_world((char *)moby, 2, (char *)(body + 0x10));
    *(float *)(body + 0xf8) = moby->rot[2];
    *(float *)(((u8 *)state->unk_1F0) + 0x48) = moby->anim_speed;
    func_002A0F48(state->unk_1F0);
    for (i = 0; i < 2; i++, arms++) {
        u8 *arm;
        moby_transform_joint_point((char *)body, i, (char *)bone);
        copy_matrix3x4(*arms + 0xc0, bone);
        arm = *arms;
        *(BossQuadword *)(arm + 0x10) = *(BossQuadword *)(bone + 12);
        func_002A0F48(arm);
    }
}
