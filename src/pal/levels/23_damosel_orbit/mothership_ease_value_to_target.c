#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "pvars/mothership.h"
#include "game/math.h"
#include "vector_math.h"

extern float g_ease_angle_start_degrees __attribute__((sda));
extern float g_ease_angle_end_degrees __attribute__((sda));
extern float g_ease_time_scale __attribute__((sda));

/* Springs the first measure toward its target at the three scaled global rates, and latches
 * it once it is within a tenth of the target. */
void mothership_ease_value_to_target_pal(Moby *moby) {
    MothershipVars *vars = moby->pvars;

    if (vars->unk_5DC != 0)
        return;
    math_step_value_toward_target(&vars->speed_now, &vars->speed_change, vars->speed_goal,
                  g_ease_angle_start_degrees * PAL_ACCEL(PER_SEC_SQ(1)), g_ease_angle_end_degrees * PAL_ACCEL(PER_SEC_SQ(1)),
                  g_ease_time_scale * PAL_SPEED(PER_SEC(1)));
    if (math_fabs(vars->speed_now - vars->speed_goal) < 0.1f) {
        vars->unk_5DC = 1;
        vars->speed_change = 0;
    }
}
