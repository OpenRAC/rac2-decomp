#include "common.h"
#include "structs/moby.h"
#include "pvars/mothership.h"

extern float g_ease_angle_start_degrees __attribute__((sda));
extern float g_ease_angle_end_degrees __attribute__((sda));
extern float g_ease_time_scale __attribute__((sda));
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern float math_fabs(float);

/* Springs the first measure toward its target at the three scaled global rates, and latches
 * it once it is within a tenth of the target. */
void mothership_ease_value_to_target_pal(Moby *boss) {
    MothershipVars *state = boss->pvars;

    if (state->unk_5DC != 0)
        return;
    math_step_value_toward_target((float *)&state->unk_5C8, (float *)&state->unk_5CC, state->unk_5D0,
                  g_ease_angle_start_degrees * 0.00040000002f, g_ease_angle_end_degrees * 0.00040000002f,
                  g_ease_time_scale * 0.020000001f);
    if (math_fabs(state->unk_5C8 - state->unk_5D0) < 0.1f) {
        state->unk_5DC = 1;
        state->unk_5CC = 0;
    }
}
