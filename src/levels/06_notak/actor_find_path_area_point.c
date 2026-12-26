#include "common.h"
#include "pvars/patrol_shooter.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern char *g_path_list[];
extern int point_in_path_xy(float *, float *, int);
extern void math_random_planar_offset(void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Finds a spot near the actor that lies inside its current path area; returns 1 if it found one. */
int actor_find_path_area_point(Moby *moby, char *stateArg)
{
    char *position = moby->position;
    PatrolShooterVars *vars = stateArg;
    int found = 0;

    if (point_in_path_xy((float *)position,
                      (float *)((char *)g_path_list[vars->path_230] + 0x10),
                      *(int *)g_path_list[vars->path_230]) == 0) {
        *(VecQuad *)vars->goal = *(VecQuad *)vars->home;
        vars->goal[3] = 1.0f;
        return 1;
    }
    {
        char *probePoint = vars->goal;

        math_random_planar_offset(probePoint, 7.0f);
        FastVecAdd(probePoint, probePoint, position);
        *(int *)((char *)vars + 0x5BC) = 0;
        if (point_in_path_xy((float *)probePoint,
                          (float *)((char *)g_path_list[vars->path_230] + 0x10),
                          *(int *)g_path_list[vars->path_230]) != 0) {
            vars->goal[3] = 1.0f;
            found = 1;
        } else {
            *(VecQuad *)probePoint = *(VecQuad *)position;
        }
    }
    return found;
}
