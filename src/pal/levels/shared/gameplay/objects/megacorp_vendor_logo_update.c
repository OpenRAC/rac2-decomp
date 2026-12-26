#include "include_asm.h"

#include "common.h"
#include "pvars/megacorp_vendor.h"
#include "structs/moby.h"

extern float g_vendor_logo_spin_speed __attribute__((sda));
extern float FastAddRotations(float, float);
extern void build_axis_rotation_quaternion(char *, int, float);
extern void AttachManipulator(char *, int, char *);
extern float math_random_angle(void);
extern float FastAddRotations(float, float);

/* grows a moby out of the ground the first time, then spins it down */
void megacorp_vendor_logo_update_pal(Moby *moby)
{
    MegacorpVendorVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->metal_dist = 0x20;
        vars->unk_40 = math_random_angle();
        AttachManipulator(moby, 1, vars);
        break;
    case 1: {
        float spin = g_vendor_logo_spin_speed * 0.0003490659f;

        moby->rot[2] = FastAddRotations(moby->rot[2], spin);
        vars->unk_40 = FastAddRotations(vars->unk_40, spin * -2.0f);
        build_axis_rotation_quaternion((char *)vars + 0x10, 2, vars->unk_40);
        break;
    }
    }
}
