#include "common.h"
#include "structs/moby.h"
#include "pvars/mothership.h"

extern s32 mothership_is_value_not_in_slots(s32 boss);
extern s32 math_get_mask_bit(u64, s32);
extern float math_fabs(float);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern s32 g_effect_pool_total __attribute__((sda));
extern s32 g_effect_pool_counts[3] __attribute__((sda));
extern s32 g_effect_pools[3][60];
extern s32 g_effect_pool_total __attribute__((sda));
extern s32 g_effect_pool_counts[3] __attribute__((sda));
extern s32 g_effect_pool_limits[4];
extern s32 g_effect_pools[3][60];

/* Springs the second measure toward its target, doubles the word at +0x74, and latches the
 * measure once it is within a tenth of the target. */
void mothership_spring_second_measure_pal(Moby *boss) {
    MothershipVars *state = boss->pvars;

    if (state->is_rising != 0)
        return;
    math_step_value_toward_target((float *)&state->height_offset, (float *)&state->height_speed, state->height_goal,
                  0.024f, 0.024f, 0.49000004f);
    state->move.braking *= 2.0f;
    if (math_fabs(state->height_offset - state->height_goal) < 0.1f) {
        state->is_rising = 1;
        state->height_speed = 0;
    }
}

