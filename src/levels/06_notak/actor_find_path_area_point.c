#include "common.h"
#include "structs/path.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"

extern LevelPath *g_paths_l06[];

/* Finds a spot near the actor that lies inside its current path area; returns 1 if it found one. */
int actor_find_path_area_point(Moby *moby, char *stateArg)
{
    char *position = moby->position;
    PatrolShooterVars *vars = stateArg;
    int found = 0;

    if (point_in_path_xy((float *)position,
                      g_paths_l06[vars->path_230]->points,
                      g_paths_l06[vars->path_230]->count) == 0) {
        vec_copy(vars->goal, vars->home);
        vars->goal[3] = 1.0f;
        return 1;
    }
    {
        char *probePoint = vars->goal;

        math_random_planar_offset(probePoint, 7.0f);
        FastVecAdd(probePoint, probePoint, position);
        *(int *)((char *)vars + 0x5BC) = 0;
        if (point_in_path_xy((float *)probePoint,
                          g_paths_l06[vars->path_230]->points,
                          g_paths_l06[vars->path_230]->count) != 0) {
            vars->goal[3] = 1.0f;
            found = 1;
        } else {
            vec_copy(probePoint, position);
        }
    }
    return found;
}
