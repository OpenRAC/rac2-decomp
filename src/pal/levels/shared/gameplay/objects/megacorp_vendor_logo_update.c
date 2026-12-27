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
    MegacorpVendorVars *moby_vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->metal_dist = 0x20;
        moby_vars->angle = math_random_angle();
        AttachManipulator(moby, 1, moby_vars);
        break;
    case 1: {
        float spin_step = g_vendor_logo_spin_speed * PAL_SPEED(DEG_PER_SEC(1));

        moby->rot[2] = FastAddRotations(moby->rot[2], spin_step);
        moby_vars->angle = FastAddRotations(moby_vars->angle, spin_step * -2.0f);
        build_axis_rotation_quaternion(moby_vars->joint.quat.f, 2, moby_vars->angle);
        break;
    }
    }
}
