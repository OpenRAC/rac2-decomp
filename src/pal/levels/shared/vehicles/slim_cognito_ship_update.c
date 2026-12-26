#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"

#include "pvars/slim_cognito2.h"
#include "structs/moby.h"

extern f32 g_slim_ship_speed __attribute__((sda));
extern f32 g_slim_ship_turn_rate __attribute__((sda));
extern f32 g_slim_ship_accel __attribute__((sda));

/* Moves the Slim Cognito ship up and down: it rises to a set height, then slowly settles back down (PAL: 50 Hz rates). */
void slim_cognito_ship_update_pal(Moby *moby)
{
    SlimCognito2Vars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        qcopy(vars, moby->position);
        moby_set_state(moby, 1, -1);
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        break;
    case 2:
        math_step_value_toward_target(&moby->position[2], &vars->velocity, vars->goal_z, 0.0f,
                     g_slim_ship_turn_rate * PAL_ACCEL(PER_SEC_SQ(1)),
                     g_slim_ship_accel * PAL_SPEED(PER_SEC(1)));
        if (moby->position[2] <= vars->goal_z) {
            vars->velocity = 0.0f;
            if (fast_dec_word_timer(&vars->timer) != 0)
                moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        ApproachValue(&vars->velocity,
                     g_slim_ship_accel * PAL_SPEED(PER_SEC(1)),
                     g_slim_ship_speed * PAL_ACCEL(PER_SEC_SQ(1)));
        moby->position[2] += vars->velocity;
        if (moby->in_view == 0) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
