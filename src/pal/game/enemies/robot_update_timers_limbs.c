#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "game/animation.h"
#include "game/math.h"

#include "structs/moby.h"
#include "pvars/robot.h"
extern void gfx_update_color_fade_pal(char *, char *);
extern void value_set_and_smooth_pal(char *, char *, int, int, float);

/* Does per-frame upkeep for the enemy: counts its timers down, moves its two limb chains and adds one to its age. */
void robot_update_timers_limbs_pal(Moby *object)
{
    HoveringRobotVars *data = object->pvars;
    JointTurn *first;
    gfx_update_color_fade_pal(object, &data->fade);
    first = &data->left_turn;
    FastDecTimer(&data->alert_timer);
    FastDecTimer(&data->action_delay);
    joint_turn_update(object, first, 5, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    joint_turn_update(object, &data->right_turn, 6, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f));
    if (object->state_time < 65535)
        object->state_time++;
    value_set_and_smooth_pal(object, first, 5, 1, 2.5f);
}
