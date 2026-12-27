#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "pal_units.h"
#include "pvars/mothership.h"

extern char *g_mothership_boss_moby __attribute__((sda));
extern float g_joint_turn_speed_a __attribute__((sda));
extern float g_joint_turn_speed_b __attribute__((sda));

/* Relatches the two measured pairs at +0x580 and +0x584 from the two float arguments. */
void mothership_turn_joints_pal(char *moby, float deltaA, float deltaB) {
    MothershipVars *vars = ((Moby *)(u8 *)g_mothership_boss_moby)->pvars;

    if (vars->unk_4F1 == 0)
        AttachManipulator(moby, 0x28, (u8 *)vars + 0x4F0);
    build_axis_rotation_quaternion((u8 *)vars + 0x500, 0, vars->unk_580);
    vars->unk_580 = fast_subtract_rotations(vars->unk_580, deltaA * g_joint_turn_speed_a * PAL_SPEED(DEG_PER_SEC(1)));
    if (vars->unk_531 == 0)
        AttachManipulator(moby, 0x29, (u8 *)vars + 0x530);
    build_axis_rotation_quaternion((u8 *)vars + 0x540, 0, vars->unk_584);
    vars->unk_584 = fast_subtract_rotations(vars->unk_584, deltaB * g_joint_turn_speed_b * PAL_SPEED(DEG_PER_SEC(1)));
}
