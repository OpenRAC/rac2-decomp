#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TrooperRearmSpawnTimersVars {
    /* 0x00 */ u8 pad_00[0x2E0];
    /* 0x2E0 */ s16 timer_2E0;
    /* 0x2E2 */ u8 pad_2E2[0x6];
    /* 0x2E8 */ u16 timer_2E8;
    /* 0x2EA */ u8 unk_2EA;
    /* 0x2EB */ u8 pad_2EB[0xD];
    /* 0x2F8 */ s32 unk_2F8;
} TrooperRearmSpawnTimersVars;

/* func_PAL_L09_003FD248, the PAL copy of func_L09_003F8898: the same C, where the spawn counters
   are scaled to 50 Hz. */
extern int g_trooper_rearm_threshold __attribute__((sda));
extern int g_trooper_spawn_delay_min __attribute__((sda));
extern int g_trooper_spawn_delay_max __attribute__((sda));
extern int g_trooper_rearm_timer_init __attribute__((sda));

extern int math_random_int_range(int a0, int a1);
extern int FastDecTimer(char *a0);
extern void value_set_and_smooth(int a0, void *a1, int a2, int a3, f32 f12);

/* Re-arms the frame's four spawn slots, bumps the object's counter and re-runs the stage. */
void trooper_rearm_spawn_timers_pal(Moby *object) {
    TrooperRearmSpawnTimersVars *frame = object->pvars;

    if (frame->unk_2EA != 0) {
        frame->unk_2EA = 0;
        if (frame->timer_2E0 < ((s32)(g_trooper_rearm_threshold) * 5 + 2) / 6)
            frame->timer_2E0 =
                ((s32)(math_random_int_range(g_trooper_spawn_delay_min, g_trooper_spawn_delay_max)) * 5 + 2) / 6;
    }
    if (FastDecTimer(&frame->timer_2E0) == 0)
        frame->timer_2E8 = ((s32)(g_trooper_rearm_timer_init) * 5 + 2) / 6;
    FastDecTimer((char *)frame + 0x2E2);
    FastDecTimer((char *)frame + 0x2E6);
    FastDecTimer(&frame->timer_2E8);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    value_set_and_smooth(frame->unk_2F8, (char *)frame + 0x430, 4, 1, 1.9f);
}
