#include "common.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int *g_path_list[];

extern int func_35A620(int);
extern int func_361930(char *, void *, int, int, void *, int, float);
extern int func_361728(char *, void *, float);
extern float func_32D7C0(void *, void *);
extern void func_36A798(char *, int, int, int, float, float);

/* Chooses where the actor should walk next and returns 0 if it has arrived, 1 if it must walk, or 2 if it is close. */
int actor_choose_path_goal(Moby *moby)
{
    NotakPathGunnerVars *vars = moby->pvars;
    int *pathData;

    if (moby->state == 0 || func_35A620(7) == 0) {
        if (vars->patrol_path != -1) {
            char *goalPoint;

            if (moby->state < 3)
                pathData = g_path_list[vars->patrol_path];
            else
                pathData = g_path_list[vars->chase_path];
            goalPoint = ((char *)vars->point);
            if (func_361930(moby, goalPoint, 0, 0, (char *)pathData + 0x10, *pathData, vars->speed) != 2) {
                if (func_32D7C0(moby->position, goalPoint) < 8.0f)
                    vars->start_behavior = 2;
                else
                    vars->start_behavior = 1;
            } else {
                *(VecQuad *)goalPoint = *(VecQuad *)&g_hero.motion;
                vars->start_behavior = 0;
            }
        } else {
            char *goalPoint = (char *)vars->point;

            if (func_361728(moby, goalPoint, vars->speed) == 2) {
                *(VecQuad *)goalPoint = *(VecQuad *)&g_hero.motion;
                vars->start_behavior = 0;
            } else if (func_32D7C0(moby->position, goalPoint) < 8.0f) {
                vars->start_behavior = 2;
            } else {
                vars->start_behavior = 1;
            }
        }
    } else if (vars->attacker == g_hero.moby) {
        *(VecQuad *)vars->point = *(VecQuad *)&g_hero.motion;
    }
    func_36A798(moby, -1, 0, 0, vars->blast_scale * 20.0f, 10.0f);
    return vars->start_behavior;
}
