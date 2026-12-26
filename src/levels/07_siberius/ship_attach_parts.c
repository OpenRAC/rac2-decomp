#include "common.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
/* The third argument to moby_transform_joint_point is a full 64-byte affine matrix. */
/* Keeps the two parts attached to the object in place: copies position and rotation to the first and places the second using the object transform. */
void ship_attach_parts(Moby *moby)
{
    SiberiusBossVars *vars = moby->pvars;
    Moby *main_part = vars->main_part;
    struct { u8 basis[48]; u8 translation[16]; } __attribute__((aligned(16))) transform;
    if (main_part != 0) {
        qcopy(main_part->position, moby->position);
        qcopy(main_part->rot, moby->rot);
        moby_update_ground_check(main_part);
    }
    refresh_moby_spatial_bounds(vars->main_part);
    if ((void *)vars->child != 0) {
        moby_transform_joint_point((char *)moby, 0, (char *)&transform);
        copy_matrix3x4(vars->child->rot_rows, transform.basis);
        qcopy(vars->child->position, transform.translation);
    }
    refresh_moby_spatial_bounds((void *)vars->child);
}
