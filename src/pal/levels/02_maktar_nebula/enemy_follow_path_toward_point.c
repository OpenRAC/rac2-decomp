#include "common.h"
#include "game/math.h"
#include "game/moby.h"

#include "pvars/path_follower_ai.h"
#include "structs/moby.h"

/* Walks the enemy along its path toward a point and turns it to face the way it is going. Returns the path result (PAL copy). */
int enemy_follow_path_toward_point_pal(Moby *self, int target_point) {
    float turn_angle;
    PathFollowerAiVars *state = self->pvars;
    int result = ComputeRegionRouteHeading(self->position, target_point, &turn_angle, state->route_nodes, state->route_length,
                              &state->route_node, &state->route_next, 0.0f, state->move.radius);
    moby_step_controller(self, target_point, turn_angle);
    return result;
}
