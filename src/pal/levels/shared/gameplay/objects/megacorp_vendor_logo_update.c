#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/megacorp_vendor.h"
#include "structs/moby.h"

extern float g_vendor_logo_spin_speed __attribute__((sda));

/* grows a moby out of the ground the first time, then spins it down */
void megacorp_vendor_logo_update_pal(Moby *moby)
{
    MegacorpVendorVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->metal_dist = 0x20;
        vars->angle = math_random_angle();
        AttachManipulator(moby, 1, vars);
        break;
    case 1: {
        float spin = g_vendor_logo_spin_speed * PAL_SPEED(DEG_PER_SEC(1));

        moby->rot[2] = FastAddRotations(moby->rot[2], spin);
        vars->angle = FastAddRotations(vars->angle, spin * -2.0f);
        build_axis_rotation_quaternion(vars->joint.quat.f, 2, vars->angle);
        break;
    }
    }
}
