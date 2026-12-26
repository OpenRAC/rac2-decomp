#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "pvars/hrugis_cloud_boss.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern u8 g_view_origin_vec[];
extern f32 func_00335320(void);
extern u8 *func_0037B670();
extern f32 func_00309138(f32 f12);
extern f32 func_00309120(f32 f12);
extern u8 *g_unused_pointer_table[];
extern u8 *g_moby_pool_base;
extern u8 g_group_state_buffer[];
extern u8 g_effect_l10_record_table[];
extern u8 g_mission_state[];
extern u8 *g_spot_record_table __attribute__((sda));
extern f32 func_00309B38(f32 f12, f32 f13);
extern u8 func_L10_00423780(void);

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
