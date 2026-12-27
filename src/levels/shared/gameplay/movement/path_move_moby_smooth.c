#include "common.h"
#include "pvars/patrol_drone.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "game/math.h"

typedef struct {
    f32 pos[3];
    f32 len;
} PathMoveMobySegment;

typedef struct {
    u8 pad00[0x10];
    PathMoveMobySegment seg[1];
} PathMoveMobyPath;



extern LevelPath *g_paths_l09[];


/* Moves the object smoothly toward a point on its path that depends on how far along it should be. */
void path_move_moby_smooth(Moby *self) {
    f32 out[4] __attribute__((aligned(16)));
    s32 index;
    f32 offset;
    PatrolDroneVars *vars = self->pvars;
    LevelPath *path = g_paths_l09[vars->path];
    f32 total = 0.0f;
    s32 i;

    for (i = 0; i < vars->save; i++) {
        total += path->points[i].w;
    }
    total += vars->keep;
    index = 0;
    offset = 0.0f;
    Spline_AdvanceByDistance((PathMoveMobyPath *)g_paths_l09[vars->start_path], out, &index, &offset, vars->wrap, total / vars->path_distance * vars->goal_distance);
    math_spring_float_to_goal(self->position, &vars->wobble_y, out[0], 0.02f, 0.2f, 0.0f);
    math_spring_float_to_goal(&self->position[1], &vars->wobble_z, out[1], 0.02f, 0.2f, 0.0f);
    math_spring_float_to_goal(&self->position[2], &vars->spring_speed, out[2], 0.02f, 0.2f, 0.0f);
}
