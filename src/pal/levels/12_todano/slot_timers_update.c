#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlotTimersVars {
    /* 0x00 */ u8 pad_00[0x2E0];
    /* 0x2E0 */ s16 unk_2E0;
    /* 0x2E2 */ u8 pad_2E2[0x6];
    /* 0x2E8 */ u16 unk_2E8;
    /* 0x2EA */ u8 unk_2EA;
    /* 0x2EB */ u8 pad_2EB[0xD];
    /* 0x2F8 */ void *unk_2F8;
} SlotTimersVars;

/* func_PAL_L12_00418E80, the PAL copy of func_L12_00413F68: the same C, with the three
   timer values scaled to 50 Hz. */

extern s32 g_slot_timer_threshold __attribute__((sda));

extern s32 g_guard_cooldown_min __attribute__((sda));

extern s32 g_guard_cooldown_max __attribute__((sda));

extern s32 g_slot_timer_reset_value __attribute__((sda));

extern f32 g_slot_timer_effect_param __attribute__((sda));

extern s32 func_2F15C8(void *arg0);

extern s32 func_31E2E0(s32 arg0, s32 arg1);

extern void func_3296A8(void *arg0, void *arg1, s32 arg2, f32 x, s32 arg3);

/* Steps the measured slot timer and restarts the tracked sub-object. */
void slot_timers_update_pal(Moby *moby) {
    SlotTimersVars *vars = moby->pvars;
    u16 counter;

    if (vars->unk_2EA != 0) {
        vars->unk_2EA = 0;
        if (vars->unk_2E0 < (g_slot_timer_threshold * 5 + 2) / 6)
            vars->unk_2E0 = ((s32)(func_31E2E0(g_guard_cooldown_min, g_guard_cooldown_max)) * 5 + 2) / 6;
    }
    if (func_2F15C8(&vars->unk_2E0) == 0)
        vars->unk_2E8 = (g_slot_timer_reset_value * 5 + 2) / 6;
    func_2F15C8((u8 *)vars + 0x2E2);
    func_2F15C8((u8 *)vars + 0x2E6);
    func_2F15C8(&vars->unk_2E8);
    counter = moby->state_time;
    if (counter <= 0xFFFE)
        moby->state_time = counter + 1;
    func_3296A8(vars->unk_2F8, (u8 *)vars + 0x420, 3, g_slot_timer_effect_param, 1);
}
