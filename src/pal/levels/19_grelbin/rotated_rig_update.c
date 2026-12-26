#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RotatedRigVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 moby_group;
    /* 0x08 */ s32 shrub_group;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x52];
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 pad_7B[0x2];
    /* 0x7D */ u8 unk_7D;
} RotatedRigVars;

extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern int g_mover_var_index[];
extern void BuildObjectAttachmentTransforms(char *, char *, int, int, int, int, int, int);
extern void moby_update_attached_transforms(char *, char *);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern u16 *g_group_ptr_table[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern s32 g_max_l19_group_index[] __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern s32 flag_is_third_pending_set(u8 *);
extern void DeleteMoby(u8 *);
extern float g_group_release_speed_min_a[] SDATA(D_L19_001B1ECC);
extern float g_group_release_speed_max_a[] SDATA(D_L19_001B1ED0);
extern float g_group_release_speed_min_b[] SDATA(D_L19_001B1ED4);
extern float g_group_release_speed_max_b[] SDATA(D_L19_001B1ED8);
extern u8 g_group_release_glow_alpha[] SDATA(D_L19_001B1EDC);
extern int g_group_release_particle_type_a[] SDATA(D_L19_001B1EE0);
extern int g_group_release_particle_type_b[] SDATA(D_L19_001B1EE4);
extern float g_group_release_particle_scale_a[] SDATA(D_L19_001B1EE8);
extern float g_group_release_particle_scale_b[] SDATA(D_L19_001B1EEC);
extern u32 g_group_release_color_start[] SDATA(D_L19_001B1EF0);
extern u32 g_group_release_color_end[] SDATA(D_L19_001B1EF4);
extern int g_group_release_fade_param_a[] SDATA(D_L19_001B1EFC);
extern int g_group_release_fade_param_b[] SDATA(D_L19_001B1F00);

/* Arms the rig object once its data arrives, then, when the level word matches the rig's tag, applies the stored rotations to the object and to every joint record. */
void rotated_rig_update_pal(Moby *moby)
{
    RotatedRigVars *rig = moby->pvars;
    float turn[4] __attribute__((aligned(16)));
    char mat[0x30] __attribute__((aligned(16)));
    char *joint;
    int tag;

    switch (moby->state) {
    case 0:
        if (*(long *)rig != -1) {
            { u8 opacity = 0xFF; moby->update_dist = opacity; }
            BuildObjectAttachmentTransforms(moby, (char *)rig + 0x30, 0x32, rig->moby_group, *(s32 *)rig, rig->shrub_group, 7, 0);
            if (rig->unk_7A == 0) {
                DeleteMoby((u8 *)moby);
            } else {
                rig->unk_7D = 1;
                moby->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
                euler_rotation_basis(moby->rot_rows, moby->rot);
                moby->state = 1;
            }
        }
        return;
    case 1:
        if (g_mover_var_index[0] == rig->unk_0C) {
            turn[0] = rig->unk_10 * 0.0003490659f;
            turn[1] = rig->unk_14 * 0.0003490659f;
            turn[2] = rig->unk_18 * 0.0003490659f;
            euler_rotation_basis(mat, turn);
            multiply_matrix3x3(moby->rot_rows, moby->rot_rows, mat);
            joint = (char *)rig + 0x30;
            do {
                turn[0] = rig->unk_1C * 0.0003490659f;
                turn[1] = rig->unk_20 * 0.0003490659f;
                turn[2] = rig->unk_24 * 0.0003490659f;
                euler_rotation_basis(mat, turn);
                multiply_matrix3x3(joint, joint, mat);
                tag = *(u8 *)(joint + 0x4A);
                joint += 0x50;
            } while (tag != 1);
            moby_update_attached_transforms(moby, (char *)rig + 0x30);
        }
        break;
    }
}
