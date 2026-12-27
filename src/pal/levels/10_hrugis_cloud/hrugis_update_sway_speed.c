#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "pvars/hrugis_cloud_boss.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* Raises the boss sway speeds in state 1 and lowers them in state 2, within limits (PAL copy of hrugis_update_sway_speed). */
void hrugis_update_sway_speed_pal(Moby *moby) {
    HrugisCloudBossVars *vars = moby->pvars;

    switch (moby->state) {
    case 1:
        vars->unk_2CC = vars->unk_2CC + PAL_ACCEL(DEG_PER_SEC_SQ(8));
        vars->unk_2D0 = vars->unk_2D0 + PAL_ACCEL(DEG_PER_SEC_SQ(8));
        if (vars->unk_2CC > 0.027925273f)
            vars->unk_2CC = 0.027925273f;
        if (vars->unk_2D0 > 0.013962637f)
            vars->unk_2D0 = 0.013962637f;
        break;
    case 2:
        vars->unk_2CC = vars->unk_2CC - 8.377582e-05f;
        vars->unk_2D0 = vars->unk_2D0 - 8.377582e-05f;
        if (vars->unk_2CC < 0.0f)
            vars->unk_2CC = 0.0f;
        if (vars->unk_2D0 < 0.0f)
            vars->unk_2D0 = 0.0f;
        break;
    }
}
