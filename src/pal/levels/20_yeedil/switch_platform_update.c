#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilSwitchPlatformVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 acceleration;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
} YeedilSwitchPlatformVars;

extern void moby_set_state(int, int, int);
extern void *jtbl_002B5960[];
extern int flag_set_first_pending(char *);
extern int flag_is_third_pending_set(char *);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern int PlayMobySound(int, int, char *);
extern unsigned char g_moby_group_flags[];
extern int flag_set_first_pending(char *);
extern int flag_is_third_pending_set(char *);
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern unsigned char g_moby_group_flags[];
extern int PlayMobySound(int, int, char *);

/* The five behaviours the object's state byte selects; the table in the level's data
   holds the address of each. */
/* Updates a platform that rises when a switch is pressed and plays a sound as it starts moving. (PAL) */
void switch_platform_update_pal(Moby *moby) {
    static void * volatile tab[] = { &&c0, &&c1, &&c2, &&c3, &&c4 };
    YeedilSwitchPlatformVars *state;
    unsigned char sel;

    sel = moby->state;
    state = moby->pvars;
    if (sel >= 5) {
        goto end;
    }
    goto *jtbl_002B5960[sel];
c0:
    state->unk_10 = moby->position[0];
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
        state->unk_14 = 0;
        PlayMobySound(0, 0, moby);
    }
    math_step_value_toward_target(moby->position, &state->unk_14,
                  state->unk_10 - state->unk_00,
                  state->acceleration, state->acceleration,
                  state->unk_0C);
    goto out;
c3:
    if (flag_is_third_pending_set(moby) == 0) {
        goto end;
    }
    moby_set_state(moby, 4, -1);
    goto out;
c4:
    if (flag_set_first_pending(moby) != 0) {
        PlayMobySound(0, 0, moby);
        state->unk_14 = 0;
    }
    math_step_value_toward_target(moby->position, &state->unk_14, state->unk_10,
                  state->acceleration, state->acceleration,
                  state->unk_0C);
    goto out;
end:
out:
    return;
}

