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

    if (vars->joint_a.attached == 0)
        AttachManipulator(moby, 0x28, &vars->joint_a);
    build_axis_rotation_quaternion(&vars->joint_a.quat, 0, vars->joint_angle_a);
    vars->joint_angle_a = fast_subtract_rotations(vars->joint_angle_a, deltaA * g_joint_turn_speed_a * PAL_SPEED(DEG_PER_SEC(1)));
    if (vars->joint_b.attached == 0)
        AttachManipulator(moby, 0x29, &vars->joint_b);
    build_axis_rotation_quaternion(&vars->joint_b.quat, 0, vars->joint_angle_b);
    vars->joint_angle_b = fast_subtract_rotations(vars->joint_angle_b, deltaB * g_joint_turn_speed_b * PAL_SPEED(DEG_PER_SEC(1)));
}
