#include "common.h"
#include "pvars/yeedil_trooper.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern int weapon_select_aim_target(char *, int, float, float, int, int);
extern char *FindLastGroupMemberInRange(char *, char *);

/* Chooses what the trooper aims at: the nearest valid target, or its owner if there is none. */
void trooper_choose_target(char *mobyIn) {
    Moby *moby = mobyIn;
    YeedilTrooperVars *vars = moby->pvars;
    char *found;
    int targetPtr;

    if (vars->keeps_distance != 0) {
        vars->target = 0;
        weapon_select_aim_target(mobyIn, vars->aim_target, 0.0f, 0.0f, 0, 0);
    } else {
        found = FindLastGroupMemberInRange(moby->parent, moby);
        vars->target = (int)found;
        if (found == 0) {
            vars->target = (int)moby->parent;
        }
        targetPtr = vars->target;
        *(int *)&vars->aim.moby = targetPtr;
        *(VecQuad *)vars->aim.position = *(VecQuad *)((char *)targetPtr + 0x10);
    }
}
