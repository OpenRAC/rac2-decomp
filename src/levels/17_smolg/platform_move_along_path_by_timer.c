#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "pvars/two_trigger_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"

extern Cuboid *g_cuboids_l17;
extern float g_platform_path_reach_dist __attribute__((sda));
/* Puts a platform on its path at the spot that matches its travel timer, easing in and out. If
   the player is blocking it, the timer winds back by one frame instead. */
void platform_move_along_path_by_timer(Moby *moby, int *path, float duration) {
    TwoTriggerPlatformVars *vars = moby->pvars;
    float eased, fraction, phase;
    int index;
    float delta[4];
    if (vars->cuboid != -1 && vars->needs_hero == 1 &&
        IsPointInCuboid(g_hero.motion.pos, vars->cuboid) &&
        g_hero.motion.pos[2] <= moby->position[2] + 0.05f &&
        vec_distance_xy(moby->position, g_cuboids_l17[vars->cuboid].position) <= g_platform_path_reach_dist) {
        vars->phase -= 1.0f;
        return;
    }
    phase = (vars->phase * DEG(180)) / (duration * 60.0f);
    eased = (1.0f - FastCos(phase)) * 0.5f;
    index = FloatToInt(IntToFloat(path[0] - 1) * eased);
    fraction = IntToFloat(path[0] - 1) * eased - IntToFloat(index);
    if (index == path[0] - 1) {
        qcopy(moby->position, (char *)path + index * 16 + 0x10);
    } else {
        FastVecSub(delta, (char *)path + (index * 16 + 0x20), (char *)path + (index * 16 + 0x10));
        FastVecScale(delta, delta, fraction);
        FastVecAdd(moby->position, delta, (char *)path + (index * 16 + 0x10));
    }
}
