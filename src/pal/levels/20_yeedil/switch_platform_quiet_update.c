#include "include_asm.h"

#include "common.h"
#include "pvars/switch_platform_quiet.h"
#include "structs/moby.h"

extern void moby_set_state(int, int, int);
extern int flag_set_first_pending(char *);
extern int flag_is_third_pending_set(char *);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern unsigned char g_moby_group_flags[];
extern void *jtbl_002B5980[];
extern int flag_set_first_pending(char *);
extern int flag_is_third_pending_set(char *);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern unsigned char g_moby_group_flags[];

/* The five behaviours the object's state byte selects; the table in the level's data
   holds the address of each. */
/* Updates a platform that rises when a switch is pressed, like the one above but silent. (PAL) */
void switch_platform_quiet_update_pal(Moby *moby) {
    static void * volatile tab[] = { &&c0, &&c1, &&c2, &&c3, &&c4 };
    SwitchPlatformQuietVars *state;
    unsigned char sel;

    sel = moby->state;
    state = moby->pvars;
    if (sel >= 5) {
        goto end;
    }
    goto *jtbl_002B5980[sel];
c0:
    state->start_x = moby->position[0];
    moby_set_state(moby, 1, -1);
    goto out;
c1:
    if ((g_moby_group_flags[((unsigned char *)moby)[0xB0] + *(int *)0x1A7A78 * 16] & 0x80) == 0) {
        goto end;
    }
    moby_set_state(moby, 2, -1);
    goto out;
c2:
    if (flag_set_first_pending(moby) != 0) {
        state->velocity = 0;
    }
    math_step_value_toward_target(moby->position, &state->velocity,
                  state->start_x - state->distance,
                  state->acceleration, state->acceleration,
                  state->slide_acceleration);
    goto out;
c3:
    if (flag_is_third_pending_set(moby) == 0) {
        goto end;
    }
    moby_set_state(moby, 4, -1);
    goto out;
c4:
    if (flag_set_first_pending(moby) != 0) {
        state->velocity = 0;
    }
    math_step_value_toward_target(moby->position, &state->velocity, state->start_x,
                  state->acceleration, state->acceleration,
                  state->slide_acceleration);
    goto out;
end:
out:
    return;
}

