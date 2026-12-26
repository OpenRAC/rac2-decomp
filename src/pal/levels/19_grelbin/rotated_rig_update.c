#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "pvars/rotated_rig.h"


extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern int g_mover_var_index[];
extern u16 *g_group_ptr_table[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern s32 g_max_l19_group_index[] __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern float g_group_release_speed_min_a[] SDATA(g_group_release_speed_min_a);
extern float g_group_release_speed_max_a[] SDATA(g_group_release_speed_max_a);
extern float g_group_release_speed_min_b[] SDATA(g_group_release_speed_min_b);
extern float g_group_release_speed_max_b[] SDATA(g_group_release_speed_max_b);
extern u8 g_group_release_glow_alpha[] SDATA(g_group_release_glow_alpha);
extern int g_group_release_particle_type_a[] SDATA(g_group_release_particle_type_a);
extern int g_group_release_particle_type_b[] SDATA(g_group_release_particle_type_b);
extern float g_group_release_particle_scale_a[] SDATA(g_group_release_particle_scale_a);
extern float g_group_release_particle_scale_b[] SDATA(g_group_release_particle_scale_b);
extern u32 g_group_release_color_start[] SDATA(g_group_release_color_start);
extern u32 g_group_release_color_end[] SDATA(g_group_release_color_end);
extern int g_group_release_fade_param_a[] SDATA(g_group_release_fade_param_a);
extern int g_group_release_fade_param_b[] SDATA(g_group_release_fade_param_b);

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
            if (rig->unk_07A == 0) {
                DeleteMoby((u8 *)moby);
            } else {
                rig->unk_07D = 1;
                moby->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
                euler_rotation_basis(moby->rot_rows, moby->rot);
                moby->state = 1;
            }
        }
        return;
    case 1:
        if (g_mover_var_index[0] == rig->unk_00C) {
            turn[0] = rig->unk_010 * PAL_SPEED(DEG_PER_SEC(1));
            turn[1] = rig->unk_014 * PAL_SPEED(DEG_PER_SEC(1));
            turn[2] = rig->unk_018 * PAL_SPEED(DEG_PER_SEC(1));
            euler_rotation_basis(mat, turn);
            multiply_matrix3x3(moby->rot_rows, moby->rot_rows, mat);
            joint = (char *)rig + 0x30;
            do {
                turn[0] = rig->unk_01C * PAL_SPEED(DEG_PER_SEC(1));
                turn[1] = rig->unk_020 * PAL_SPEED(DEG_PER_SEC(1));
                turn[2] = rig->unk_024 * PAL_SPEED(DEG_PER_SEC(1));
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
