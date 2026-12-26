#include "names.h"
/* func_L20_00447930 (UpdateMoby_4687): a platform that eases from its start
 * position to path point state[0x80] of D_L20_001B308C.  Mode 0 records the start
 * (or, when already triggered, jumps straight to the end and retires the moby),
 * mode 1 waits for a trigger, mode 2 eases along a half cosine, mode 3 waits for the
 * linked moby state[0x94] to release it.  Same family as func_L20_00449338.
 * Built -G8 (D_001A79F0 and D_L20_001B2F9C through $gp).
 * The end-of-path copies use qcopy_nc: the only accesses around them read the path
 * table pointer and state[0x80], never the moby's position/rotation being written,
 * and retail keeps the table base and the scaled index across the first copy. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EasedPlatformVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 pad_91[0x1];
    /* 0x92 */ u8 unk_92;
    /* 0x93 */ u8 unk_93;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
} EasedPlatformVars;

typedef int TI128 __attribute__((mode(TI)));

extern s32 g_current_map_index __attribute__((sda));
extern u8 *g_group_l20_member_table __attribute__((sda));
extern u8 g_moby_group_flags[][16] __attribute__((nosda));
extern struct { u8 header[0x464]; u8 collected[0]; } g_collected_l20_flags_2;
typedef struct { u8 pad[0x30]; TI128 pos; u8 pad2[0x30]; TI128 rot; } PathPoint;
extern PathPoint *g_linked_moby_table;

extern int coll_point_inside_region(void *, int);
extern int flag_is_third_pending_set(void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void moby_set_state(char *, int, int);
extern void moby_mark_table_entry_flagged(int);
extern void DeleteMoby(void *);
extern void hero_exit_vehicle_mode(s32);
extern float FastCos(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

/* Moves a platform (moby class 4687) smoothly from its start to the end of a path once it is triggered, then removes it. */
void eased_platform_update(Moby *moby) {
    EasedPlatformVars *state = moby->pvars;
    TI128 start_pos, start_rot, offset;

    qcopy(&start_pos, moby->position);
    qcopy(&start_rot, moby->rot);
    switch (moby->state) {
    case 0:
        if (state->unk_80 == -1) {
            moby->flags |= MOBY_NO_UPDATE;
            moby_set_state(moby, 4, -1);
            return;
        }
        state->unk_88 = 0.0f;
        state->unk_5C |= 1;
        qcopy(state->unk_60, moby->position);
        qcopy(state->unk_70, moby->rot);
        moby->flags |= MOBY_OWN_MATRIX;
        if (g_collected_l20_flags_2.collected[state->unk_8C] != 0
            || (moby->mission != MISSION_NONE && state->unk_92 != 0
                && (g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
            || (state->unk_98 != -1
                && coll_point_inside_region(((u32 *)&g_hero.motion), state->unk_98) != 0)) {
            /* Already triggered: snap to the end of the path. */
            qcopy_nc(moby->position, &g_linked_moby_table[state->unk_80].pos);
            qcopy_nc(moby->rot, &g_linked_moby_table[state->unk_80].rot);
            DeleteMoby(moby);
            return;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->unk_BC != 0 || flag_is_third_pending_set(moby) != 0
            || state->unk_8C == -1
            || g_group_l20_member_table[(state->unk_8C << 8) + 0x20] == 0xFE
            || g_group_l20_member_table[(state->unk_8C << 8) + 0x20] == 0xFD
            || (moby->mission != MISSION_NONE && state->unk_92 != 0
                && (g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
            || (state->unk_98 != -1
                && coll_point_inside_region(((u32 *)&g_hero.motion), state->unk_98) != 0)) {
            if (state->unk_94 != -1) {
                g_group_l20_member_table[(state->unk_94 << 8) + 0xBC] = 1;
            }
            if (state->unk_93 != 0) {
                moby_mark_table_entry_flagged(moby->mission);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2: {
        float t, ease;

        state->unk_88 += 1.0f / state->unk_84;
        if (state->unk_88 > 1.0f) {
            state->unk_88 = 1.0f;
        }
        t = state->unk_88;
        ease = (1.0f - FastCos(t * 3.1415927f)) * 0.5f;
        vec_scale_to_length(moby->rot_rows[2], moby->rot_rows[2], 1.0f - ease);
        FastVecSub(&offset, &g_linked_moby_table[state->unk_80].pos, state->unk_60);
        FastVecScale(&offset, &offset, ease);
        FastVecAdd(moby->position, state->unk_60, &offset);
        if (state->unk_88 >= 1.0f) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
        if (state->unk_94 == -1
            || g_group_l20_member_table[(state->unk_94 << 8) + 0xBC] == 0) {
            if (state->unk_90 != 0) {
                hero_exit_vehicle_mode(0);
            }
            DeleteMoby(moby);
            return;
        }
        break;
    }
    if (moby->state < 3) {
        FastVecSub(&offset, moby->position, &start_pos);
        mat_combine_and_store((char *)state + 0x20, &offset, &start_rot, moby->rot);
    }
}
