#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MaktarEnemyFollowVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 margin;
    /* 0x54 */ u8 pad_54[0x362];
    /* 0x3B6 */ s16 unk_3B6;
} MaktarEnemyFollowVars;

extern int ComputeRegionRouteHeading(char *, int, float *, char *, short, char *, char *, float, float);
extern int moby_step_controller(char *, int, float);

/* Walks the enemy along its path toward a point and turns it to face the way it is going. Returns the path result (PAL copy). */
int enemy_follow_path_toward_point_pal(Moby *self, int target_point) {
    float heading;
    MaktarEnemyFollowVars *vars = self->pvars;
    int result = ComputeRegionRouteHeading(self->position, target_point, &heading, (char *)vars + 0x290, vars->unk_3B6,
                              (char *)vars + 0x3B8, (char *)vars + 0x3BC, 0.0f, vars->margin);
    moby_step_controller(self, target_point, heading);
    return result;
}

