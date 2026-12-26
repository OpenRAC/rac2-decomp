#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"

extern float g_tether_glow_angle_degrees __attribute__((sda));
extern void AttachManipulator(int, int, char *);
extern void build_axis_rotation_quaternion(char *, int, float);
extern float fast_subtract_rotations(float, float);

/* Attaches the glow manipulator on the first frame and spins it a little each frame. (PAL) */
void tether_update_glow_pal(Moby *moby) {
    DamoselEnemy2Vars *vars = moby->pvars;

    if (vars->joint2_part.attached == 0)
        AttachManipulator((s32)vars->target_moby, 2, &vars->joint2_part);
    build_axis_rotation_quaternion(vars->joint2_part.quat, 2, vars->spin);
    vars->spin = fast_subtract_rotations(vars->spin,
                                            g_tether_glow_angle_degrees * 0.0003490659f);
}
