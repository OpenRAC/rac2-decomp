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

    if (vars->unk_371 == 0)
        AttachManipulator((s32)vars->unk_2A0, 2, (char *)vars + 0x370);
    build_axis_rotation_quaternion((char *)vars + 0x380, 2, vars->unk_3B0);
    vars->unk_3B0 = fast_subtract_rotations(vars->unk_3B0,
                                            g_tether_glow_angle_degrees * 0.0003490659f);
}
