#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "pvars/bot.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern float g_moby_push_scale_l03 __attribute__((sda));
extern float g_moby_push_clamp __attribute__((sda));

/* Pushes the object toward a target point by adding a scaled offset to its drift velocity. */
void moby_push_toward_target(Moby *object, void *target)
{
    float delta[4];
    BotVars *state;
    MobyRide *attachment;
    if (object->state != BOT_WAITS && object->state != BOT_STANDS)
        return;
    state = object->pvars;
    if ((void *)state->move.ground_moby != 0) {
        attachment = (u8 *)moby_get_ride(state->move.ground_moby);
        if ((unsigned char *)attachment != 0 && 0.0016666668f < math_fabs(attachment->step[2]))
            return;
    }
    FastVecSub(delta, object->position, target);
    delta[2] = 0.0f;
    vec_scale_to_length(delta, delta, (g_moby_push_scale_l03 + g_moby_push_scale_l03) * PER_SEC_SQ(1));
    FastVecAdd(state->move.velocity, state->move.velocity, delta);
    vec_clamp_length(state->move.velocity, g_moby_push_clamp * PER_SEC(1));
}
