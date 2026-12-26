#include "common.h"
#include "structs/moby.h"

extern char *moby_get_motion_data(char *object, int flag);
extern void func_00282C88_2(char *target);
extern void moby_clear_links(char *object);
extern void follower_set_state(char *object, int value);
extern void moby_l05_set_state_value(char *object, int value);
extern void follower_start_random_push(char *object);
extern void moby_reset_action_state(char *object);
extern int g_feltzin_challenge_state[];

/* Initialises a spawned sub-object from the owner'vars fields and increments a shared counter, then runs three follow-up calls and conditionally two more. */
void moby_init_spawned_sub_object_pal(Moby *object, int flag)
{
    char *vars;
    int **slot;

    vars = moby_get_motion_data(object, flag);
    if (vars == 0)
        return;

    object->draw_dist = 511;
    object->update_dist = 255;
    object->flags = object->flags & ~(MOBY_HIDDEN | MOBY_NO_UPDATE);
    object->collision = *(int *)((int)((u8 *)object->pclass) + 16);
    *(int *)(vars + 0x110) = 1;
    *(int *)(vars + 0xF8) = 0;
    func_00282C88_2(vars + 112);
    *(int *)(vars + 0x10C) = 0;
    *(int *)(vars + 0x118) = 0;
    *(int *)(vars + 0xFC) = 0;
    *(int *)(vars + 0x134) = 0;
    *(int *)(vars + 0x14C) = 1;
    *(int *)(vars + 0x15C) = 0;
    slot = object->pvars;
    *(float *)*slot = (float)*(int *)(vars + 0x148);
    g_feltzin_challenge_state[4] = g_feltzin_challenge_state[4] + 1;
    moby_clear_links(object);
    follower_set_state(object, 1);
    moby_l05_set_state_value(object, 1);
    if (flag)
        follower_start_random_push(object);
    if (g_feltzin_challenge_state[13] == 1)
        moby_reset_action_state(object);
}

