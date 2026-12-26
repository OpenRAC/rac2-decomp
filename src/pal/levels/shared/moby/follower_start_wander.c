#include "include_asm.h"

#include "common.h"
extern char *moby_get_motion_data(char *);
extern void follower_set_state(char *, int);
extern int math_random_int_range(int, int);
extern int func_001163B0(void);
extern int g_feltzin_challenge_state[];
extern int g_feltzin_challenge_state[];

/* looks up an object, then sets flags, arms a stored value and calls one of two helper pairs before building a timer */
void follower_start_wander_pal(char *obj)
{
    char *vars;

    vars = (char *)moby_get_motion_data(obj);
    if (vars == 0)
        return;
    if (*(int *)(vars + 0x120) == 0)
        return;
    if (*(int *)(vars + 0x11C) != 0) {
        int *p = g_feltzin_challenge_state;
        int one = 1;

        *(int *)(vars + 0x118) = one;
        p[3] += one;
        if (moby_get_state_value(obj) != 5) {
            follower_set_state(obj, 4);
            *(float *)(vars + 0x78) = (func_001163B0() & 1) ? -1.0f : 1.0f;
            if (func_001163B0() & 1)
                *(float *)(vars + 0x74) = -1.0f;
            else
                *(float *)(vars + 0x74) = 1.0f;
            *(int *)(vars + 0xFC) = one;
            *(int *)(vars + 0x70) = 0;
            *(int *)(vars + 0x7C) = 0;
        } else {
            follower_set_state(obj, 7);
        }
        *(int *)(vars + 0x130) = ((s32)(math_random_int_range(120, 500)) * 5 + 2) / 6;
    } else {
        int *p = g_feltzin_challenge_state;

        *(int *)(vars + 0x118) = 1;
        p[3] += 1;
        if (moby_get_state_value(obj) != 5)
            follower_set_state(obj, 4);
        else
            follower_set_state(obj, 7);
        *(int *)(vars + 0x130) = ((s32)(math_random_int_range(120, 500)) * 5 + 2) / 6;
        *(int *)(vars + 0xFC) = 0;
    }
}

