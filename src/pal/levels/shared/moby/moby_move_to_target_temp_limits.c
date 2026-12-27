#include "common.h"
#include "structs/moby_blocks.h"
#include "game/moby.h"

/* Set the record's fields for the call, then put the old ones back. */
int moby_move_to_target_temp_limits_pal(void *moby, void *target, int flag_mask, float step_amount, float max_speed, float accel) {
    MoveController *controller;
    int old_flags;
    float old_max_speed;
    float old_accel;
    int status;

    controller = (char *)moby_get_move_controller(moby);
    if ((char *)controller == 0)
        return 8;
    old_flags = controller->flags;
    old_max_speed = controller->max_speed;
    controller->flags = flag_mask;
    if (0.0f < max_speed)
        controller->max_speed = max_speed;
    old_accel = controller->accel;
    if (0.0f < accel)
        controller->accel = accel;
    status = moby_step_controller(moby, target, step_amount);
    controller->flags = old_flags;
    controller->max_speed = old_max_speed;
    controller->accel = old_accel;
    return status;
}
