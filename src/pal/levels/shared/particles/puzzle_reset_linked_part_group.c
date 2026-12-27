#include "common.h"

#include "pvars/challenge_controller.h"
#include "structs/moby.h"

typedef struct L02ListSub {
    char pad0[4];
    int f04;
    int f08;
    char pad1[8];
    int f14;
    int f18;
    Moby *f1C;
} L02ListSub;
typedef struct L02TurnSub {
    char pad0[0x0C];
    float f0C;
    float f10;
    int f14;
    void *f18;
} L02TurnSub;
typedef struct L02SpinSub {
    char pad0[4];
    float f04;
    int f08;
    float f0C;
    void *f10;
} L02SpinSub;

/* Measured pointer-list starts are accessed without guessing their capacities. */
void puzzle_reset_linked_part_group_pal(Moby *moby)
{
    ChallengeControllerVars *group = moby->pvars;
    Moby **lists;
    Moby **turning;
    Moby **spinning;
    int i;
    int j;

    group->wait_timer = 0x3C;
    i = 0;
    if (group->list_count > 0) {
        lists = (Moby **)(group->rotators);
        do {
            Moby *part = lists[i];
            L02ListSub *vars = part->pvars;

            vars->f04 = 0;
            vars->f14 = vars->f18;
            vars->f08 = 0;
            if (vars->f1C != 0)
                vars->f1C->flags |= 0x41;
            lists[i]->flags &= 0xFFBE;
        } while (++i < group->list_count);
    }
    j = 0;
    if (group->turning_count > 0) {
        turning = (Moby **)(group->gates);
        do {
            Moby *part = turning[j];
            L02TurnSub *vars = part->pvars;
            float turn;

            vars->f14 = 0;
            group->completed = 0;
            turn = (float)group->turn_speed * (0.020000001f);
            vars->f0C = -1.0f;
            vars->f10 = turn;
            qcopy(turning[j]->position, (char *)vars->f18 + 0x10);
        } while (++j < group->turning_count);
    }
    j = 0;
    if (group->spinning_count > 0) {
        spinning = (Moby **)(group->platforms);
        do {
            Moby *part = spinning[j];
            L02SpinSub *vars = part->pvars;

            vars->f08 = 0;
            vars->f04 = 0.040000003f;
            vars->f0C = -1.0f;
            qcopy(spinning[j]->position, (char *)vars->f10 + 0x10);
        } while (++j < group->spinning_count);
    }
}
