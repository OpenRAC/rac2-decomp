#include "common.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"

extern int *g_path_list[];

extern int moby_find_nearest_target(char *, void *, float);
extern int weapon_select_aim_target(char *, int, float, float, int, int);

/* Chooses where the actor should walk next and returns 0 if it has arrived, 1 if it must walk, or 2 if it is close. */
int actor_choose_path_goal(Moby *moby)
{
    NotakPathGunnerVars *vars = moby->pvars;
    int *pathData;

    if (moby->state == 0 || math_random_int_below(7) == 0) {
        if (vars->patrol_path != -1) {
            char *goalPoint;

            if (moby->state < 3)
                pathData = g_path_list[vars->patrol_path];
            else
                pathData = g_path_list[vars->chase_path];
            goalPoint = ((char *)vars->point);
            if (FindHeroOrMobyTarget(moby, goalPoint, 0, 0, (char *)pathData + 0x10, *pathData, vars->speed) != 2) {
                if (vec_distance_xy(moby->position, goalPoint) < 8.0f)
                    vars->start_behavior = 2;
                else
                    vars->start_behavior = 1;
            } else {
                *(VecQuad *)goalPoint = *(VecQuad *)&g_hero.motion;
                vars->start_behavior = 0;
            }
        } else {
            char *goalPoint = (char *)vars->point;

            if (moby_find_nearest_target(moby, goalPoint, vars->speed) == 2) {
                *(VecQuad *)goalPoint = *(VecQuad *)&g_hero.motion;
                vars->start_behavior = 0;
            } else if (vec_distance_xy(moby->position, goalPoint) < 8.0f) {
                vars->start_behavior = 2;
            } else {
                vars->start_behavior = 1;
            }
        }
    } else if (vars->attacker == g_hero.moby) {
        *(VecQuad *)vars->point = *(VecQuad *)&g_hero.motion;
    }
    weapon_select_aim_target(moby, -1, vars->blast_scale * 20.0f, 10.0f, 0, 0);
    return vars->start_behavior;
}
