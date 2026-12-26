#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselOrbitTetherVars {
    /* 0x00 */ u8 pad_00[0x2A0];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0xCD];
    /* 0x371 */ u8 unk_371;
    /* 0x372 */ u8 pad_372[0x3E];
    /* 0x3B0 */ f32 unk_3B0;
} DamoselOrbitTetherVars;

extern float g_tether_glow_angle_degrees __attribute__((sda));
extern void AttachManipulator(int, int, char *);
extern void build_axis_rotation_quaternion(char *, int, float);
extern float fast_subtract_rotations(float, float);

/* Attaches the glow manipulator on the first frame and spins it a little each frame. (PAL) */
void tether_update_glow_pal(Moby *moby) {
    DamoselOrbitTetherVars *vars = moby->pvars;

    if (vars->unk_371 == 0)
        AttachManipulator(vars->unk_2A0, 2, (char *)vars + 0x370);
    build_axis_rotation_quaternion((char *)vars + 0x380, 2, vars->unk_3B0);
    vars->unk_3B0 = fast_subtract_rotations(vars->unk_3B0,
                                            g_tether_glow_angle_degrees * 0.0003490659f);
}
