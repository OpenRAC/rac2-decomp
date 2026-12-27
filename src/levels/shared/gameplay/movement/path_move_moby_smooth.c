#include "common.h"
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

typedef struct {
    u8 pad000[0x314];
    s32 dest;
    s32 path;
    u8 pad31C[0x324 - 0x31C];
    s32 count;
    u8 pad328[2];
    s16 wrap;
    u8 pad32C[0x38C - 0x32C];
    f32 speed;
    u8 pad390[0x3B0 - 0x390];
    f32 scale;
    f32 vel[3];
    u8 pad3C0[0x3EC - 0x3C0];
    f32 extra;
} PathMoveMobyVars;


extern LevelPath *g_paths_l09[];


/* Moves the object smoothly toward a point on its path that depends on how far along it should be. */
void path_move_moby_smooth(Moby *self) {
    f32 out[4] __attribute__((aligned(16)));
    s32 index;
    f32 offset;
    PathMoveMobyVars *vars = self->pvars;
    LevelPath *path = g_paths_l09[vars->path];
    f32 total = 0.0f;
    s32 i;

    for (i = 0; i < vars->count; i++) {
        total += path->points[i].w;
    }
    total += vars->extra;
    index = 0;
    offset = 0.0f;
    Spline_AdvanceByDistance((PathMoveMobyPath *)g_paths_l09[vars->dest], out, &index, &offset, vars->wrap, total / vars->speed * vars->scale);
    math_spring_float_to_goal(self->position, vars->vel, out[0], 0.02f, 0.2f, 0.0f);
    math_spring_float_to_goal(&self->position[1], &vars->vel[1], out[1], 0.02f, 0.2f, 0.0f);
    math_spring_float_to_goal(&self->position[2], &vars->vel[2], out[2], 0.02f, 0.2f, 0.0f);
}
