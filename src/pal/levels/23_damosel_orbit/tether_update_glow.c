#include "common.h"
#include "pal_units.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

extern float g_tether_glow_angle_degrees __attribute__((sda));

/* Attaches the glow manipulator on the first frame and spins it a little each frame. (PAL) */
void tether_update_glow_pal(Moby *moby) {
    DamoselEnemy2Vars *state = moby->pvars;

    if (state->joint2_part.attached == 0)
        AttachManipulator((s32)state->target_moby, 2, &state->joint2_part);
    build_axis_rotation_quaternion(state->joint2_part.quat.f, 2, state->spin);
    state->spin = fast_subtract_rotations(state->spin,
                                            g_tether_glow_angle_degrees * PAL_SPEED(DEG_PER_SEC(1)));
}
