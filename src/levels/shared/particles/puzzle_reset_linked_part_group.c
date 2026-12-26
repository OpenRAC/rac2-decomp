#include "structs/moby.h"
#include "pvars/challenge_controller.h"

/* What the group knows of its three kinds of parts: mobys, up to 20 of each. */
typedef struct {
    /* 0x000 */ u8 unk_000[8];
    /* 0x008 */ s32 turn_speed; /* per second (assumed) */
    /* 0x00C */ u8 unk_00C[0x14];
    /* 0x020 */ Moby *turning[20];
    /* 0x070 */ Moby *spinning[20];
    /* 0x0C0 */ Moby *lists[20];
    /* 0x110 */ s32 turning_count;
    /* 0x114 */ s32 spinning_count;
    /* 0x118 */ s32 list_count;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 unk_120[0x10];
    /* 0x130 */ s32 timer;
} PuzzleGroup;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ s32 value;
    /* 0x18 */ s32 start_value;
    /* 0x1C */ Moby *linked; /* may be 0 */
} ListPart;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 turn; /* each frame */
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ Moby *start; /* it goes back to this moby's position */
} TurningPart;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 step; /* each frame */
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ Moby *start;
} SpinningPart;


/* Sets a puzzle back to its start: its three kinds of parts, and a timer of one second. */
void puzzle_reset_linked_part_group(Moby *moby)
{
    ChallengeControllerVars *group = moby->pvars;
    Moby **lists;
    Moby **turning;
    Moby **spinning;
    int i;
    int j;

    group->wait_timer = 60;
    i = 0;
    if (group->list_count > 0) {
        lists = group->rotators;
        do {
            Moby *part = lists[i];
            ListPart *vars = part->pvars;

            vars->unk_04 = 0;
            vars->value = vars->start_value;
            vars->unk_08 = 0;
            if (vars->linked != 0) {
                vars->linked->flags |= (MOBY_HIDDEN | MOBY_NO_ANIM);
            }
            lists[i]->flags &= 0xFFFF ^ (MOBY_HIDDEN | MOBY_NO_ANIM);
        } while (++i < group->list_count);
    }
    j = 0;
    if (group->turning_count > 0) {
        turning = group->gates;
        do {
            Moby *part = turning[j];
            TurningPart *vars = part->pvars;
            float turn;

            vars->unk_14 = 0;
            group->completed = 0;
            turn = (float)group->turn_speed * (1.0f / 60.0f);
            vars->unk_0C = -1.0f;
            vars->turn = turn;
            qcopy(turning[j]->position, vars->start->position);
        } while (++j < group->turning_count);
    }
    j = 0;
    if (group->spinning_count > 0) {
        spinning = group->platforms;
        do {
            Moby *part = spinning[j];
            SpinningPart *vars = part->pvars;

            vars->unk_08 = 0;
            vars->step = 1.0f / 30.0f;
            vars->unk_0C = -1.0f;
            qcopy(spinning[j]->position, vars->start->position);
        } while (++j < group->spinning_count);
    }
}
