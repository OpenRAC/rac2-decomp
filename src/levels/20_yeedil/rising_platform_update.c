#include "names.h"
/* func_L20_00449338: mode 0 records the start position, mode 1 waits for a trigger,
 * mode 2 moves z up by state[0x80] over state[0x84] updates, then mode 3.  An object
 * already triggered in mode 0 goes straight to the end position.  The trigger is flag
 * 0x80 of the object's entry (byte 0xB0) in the current level's row of D_0019B2E8, or
 * func_L00_00329520 on D_00189EA0 and index state[0x88].
 * Built -G8 (D_001A79F0 through $gp).  The entry byte is read at each use rather than
 * kept in a variable: that is what gives the row sum retail's register. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilRisingPlatformVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 rise;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u32 unk_8C;
    /* 0x90 */ f32 progress;
} YeedilRisingPlatformVars;

typedef int TI128 __attribute__((mode(TI)));

extern s32 g_current_map_index __attribute__((sda));

extern u8 g_moby_group_flags[][16] __attribute__((nosda));


extern int coll_point_inside_region(void *, int);

extern int flag_is_third_pending_set(void *);

extern void mat_combine_and_store(void *, void *, void *, void *);
extern void moby_set_state(char *, int, int);
extern void FastVecSub(void *, void *, void *);

/* Update handler for moby class 4739: lifts the object upward when it is triggered, then holds it at the top. */
void rising_l20_platform_update(Moby *moby) {
    YeedilRisingPlatformVars *state = moby->pvars;
    TI128 old_pos, old_rot, move_delta;

    qcopy(&old_pos, moby->position);
    qcopy(&old_rot, moby->rot);
    switch (moby->state) {
    case 0:
        state->progress = 0.0f;
        qcopy(state->unk_60, moby->position);
        qcopy(state->unk_70, moby->rot);
        if ((moby->mission != MISSION_NONE && state->unk_8C != 0
             && (g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
            || (state->unk_88 != -1
                && coll_point_inside_region(((u32 *)&g_hero.motion), state->unk_88) != 0)) {
            float base = state->unk_60[2];
            float rise = state->rise;

            moby->flags |= MOBY_NO_UPDATE;
            moby->position[2] = base + rise;
            moby_set_state(moby, 3, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby->unk_BC != 0 || flag_is_third_pending_set(moby) != 0
            || (moby->mission != MISSION_NONE && state->unk_8C != 0
                && (g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
            || (state->unk_88 != -1
                && coll_point_inside_region(((u32 *)&g_hero.motion), state->unk_88) != 0)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2: {
        float step, progress, amplitude, baseline;
        step = 1.0f / state->unk_84;
        state->progress += step;
        if (state->progress > 1.0f) state->progress = 1.0f;
        progress = state->progress;
        amplitude = state->rise;
        baseline = state->unk_60[2];
        progress *= amplitude;
        baseline += progress;
        moby->position[2] = baseline;
        if (state->progress >= 1.0f)
            moby_set_state(moby, 3, -1);
        break;
    }
    }
    if (moby->state < 3) {
        FastVecSub(&move_delta, moby->position, &old_pos);
        mat_combine_and_store((char *)state + 0x20, &move_delta, &old_rot, moby->rot);
    }
}
