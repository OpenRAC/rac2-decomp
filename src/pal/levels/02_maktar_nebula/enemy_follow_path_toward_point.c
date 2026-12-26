#include "include_asm.h"

#include "common.h"
#include "pvars/path_follower_ai.h"
#include "structs/moby.h"

extern int ComputeRegionRouteHeading(char *, int, float *, char *, short, char *, char *, float, float);
extern int moby_step_controller(char *, int, float);

/* Walks the enemy along its path toward a point and turns it to face the way it is going. Returns the path result (PAL copy). */
int enemy_follow_path_toward_point_pal(Moby *self, int target_point) {
    float heading;
    PathFollowerAiVars *vars = self->pvars;
    int result = ComputeRegionRouteHeading(self->position, target_point, &heading, (char *)vars + 0x290, vars->unk_3B6,
                              (char *)vars + 0x3B8, (char *)vars + 0x3BC, 0.0f, vars->move.radius);
    moby_step_controller(self, target_point, heading);
    return result;
}

