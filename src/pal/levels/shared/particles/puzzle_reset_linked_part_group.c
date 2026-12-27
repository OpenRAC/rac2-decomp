#include "common.h"

#include "pvars/challenge_controller.h"
#include "structs/moby.h"

typedef struct ListSub {
    char pad0[4];
    int f04;
    int f08;
    char pad1[8];
    int f14;
    int f18;
    Moby *f1C;
} ListSub;
typedef struct TurnSub {
    char pad0[0x0C];
    float f0C;
    float f10;
    int f14;
    void *f18;
} TurnSub;
typedef struct SpinSub {
    char pad0[4];
    float f04;
    int f08;
    float f0C;
    void *f10;
} SpinSub;

/* Measured pointer-list starts are accessed without guessing their capacities. */
void puzzle_reset_linked_part_group_pal(Moby *moby)
{
    ChallengeControllerVars *group = moby->pvars;
    Moby **lists;
    Moby **turning;
    Moby **spinning;
    int i;
    int j;

    group->wait_timer = 60;
    i = 0;
    if (group->rotator_count > 0) {
        lists = group->rotators;
        do {
            Moby *part = lists[i];
            ListSub *vars = part->pvars;

            vars->f04 = 0;
            vars->f14 = vars->f18;
            vars->f08 = 0;
            if (vars->f1C != 0)
                vars->f1C->flags |= 0x41;
            lists[i]->flags &= 0xFFBE;
        } while (++i < group->rotator_count);
    }
    j = 0;
    if (group->gate_count > 0) {
        turning = group->gates;
        do {
            Moby *part = turning[j];
            TurnSub *vars = part->pvars;
            float turn;

            vars->f14 = 0;
            group->completed = 0;
            turn = (float)group->turn_speed * (0.020000001f);
            vars->f0C = -1.0f;
            vars->f10 = turn;
            qcopy(turning[j]->position, (char *)vars->f18 + 0x10);
        } while (++j < group->gate_count);
    }
    j = 0;
    if (group->platform_count > 0) {
        spinning = group->platforms;
        do {
            Moby *part = spinning[j];
            SpinSub *vars = part->pvars;

            vars->f08 = 0;
            vars->f04 = 0.040000003f;
            vars->f0C = -1.0f;
            qcopy(spinning[j]->position, (char *)vars->f10 + 0x10);
        } while (++j < group->platform_count);
    }
}
