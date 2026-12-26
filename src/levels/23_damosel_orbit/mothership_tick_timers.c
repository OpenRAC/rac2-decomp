#include "common.h"
#include "structs/moby.h"
#include "pvars/mothership.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselPartResetVars {
    /* 0x00 */ u8 pad_00[0x2FA];
    /* 0x2FA */ s16 unk_2FA;
    /* 0x2FC */ u8 pad_2FC[0x2];
    /* 0x2FE */ s16 unk_2FE;
} DamoselPartResetVars;

/* func_L23_00416388 is matched in L23_00416388-boss-g8.c. */

/* func_L23_004177F8 is matched in L23_004177F8-g8.c. */

extern int fast_dec_word_timer(char *);

extern int FastDecTimer(char *);

/* Refreshes two measured state pairs and advances the two counters under their limits. */
void mothership_tick_timers(Moby *moby) {
    MothershipVars *state = moby->pvars;

    fast_dec_word_timer(&state->timer_348);
    FastDecTimer(&state->timer_34C);
    if (moby->state_time <= 0xFFFE)
        moby->state_time = moby->state_time + 1;
    if (state->shots_fired <= 0xFFFE)
        state->shots_fired = state->shots_fired + 1;
}

/* func_L23_00418160 is matched in L23_00418160-g8.c. */

/* func_L23_004183F0 is matched in L23_004183F0-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_00418650 is matched in L23_00418650.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_004186D0 is matched in L23_004186D0-g8.c. */

/* func_L23_00418BC8 is matched in L23_00418BC8-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_00418DC0 is matched in L23_00418DC0.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

extern s32 mothership_is_value_not_in_slots(s32 arg0);

/* Collects the set bits of the mask whose index the shared predicate accepts. */
s32 mothership_collect_masked_path_indices(char *moby, u64 mask, s32 *outIndices, s32 checkPredicate) {
    s32 count = 0;
    s32 *out = outIndices;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if ((mask & 1) != 0 && (checkPredicate == 0 || mothership_is_value_not_in_slots(i) != 0)) {
            *out = i;
            count++;
            out++;
        }
        mask >>= 1;
    }
    return count;
}

extern s32 math_get_mask_bit(u64, s32);

extern int *g_path_lists[];

extern char g_path_end_masks[];

/* Returns 0 when bit arg of the slot's first mask is set; otherwise tests the second mask and
   returns the slot's count minus one. */
s32 mothership_test_path_end_mask(Moby *moby, s32 index, s32 arg) {
    s32 *slots = (s32 *)(moby->pvars + 0x230);
    s32 *slot = &slots[index];
    s32 slotId;
    s32 lastIndex;

    if (math_get_mask_bit(*(u64 *)(g_path_end_masks + (*slot << 4)), arg) != 0)
        return 0;
    slotId = *slot;
    lastIndex = *g_path_lists[slotId] - 1;
    math_get_mask_bit(*(u64 *)(g_path_end_masks + (slotId << 4) + 8), arg);
    return lastIndex;
}

/* Shifts a 64-bit value right by a variable count and keeps its lowest bit. */
s32 math_get_mask_bit(u64 value, s32 shift) { return (s32)((value >> shift) & 1); }

/* Advances the three-slot ring at +0x398, storing the previous value of +0x394. */
void mothership_push_path_history(Moby *moby, s16 newValue) {
    MothershipVars *state = moby->pvars;
    s16 ringPos = state->ring_position;
    u16 oldValue = *(u16 *)&state->path_slot;
    int byteOffset;
    int nextPos;

    nextPos = (ringPos + 1) % 3;
    byteOffset = nextPos * 2;
    state->ring_position = nextPos;
    *(s16 *)((char *)state + byteOffset + 0x398) = oldValue;
    state->path_slot = newValue;
}

/* func_L23_004190C8 is defined in L23_004190C8-g8.c. */

/* func_L23_004196B8 is matched in L23_004196B8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_00419970 is matched in L23_00416388-scan.c. */

/* One when exactly one bit of the mask is set and the shared predicate rejects its index. */
s32 mothership_is_single_rejected_bit(u64 mask) {
    s32 count = 0;
    s32 found = 0;
    s32 i = 0;

    do {
        if (mask & 1) {
            count++;
            if (count >= 2)
                return 0;
            found = i;
        }
        i++;
        mask >>= 1;
    } while (i < 0x40);

    if (count == 0)
        return 0;
    if (count == 1) {
        if (mothership_is_value_not_in_slots(found) == 0)
            return 1;
    }
    return 0;
}

/* func_L23_00419D60 is defined in L23_00419D60-g8.c. */

/* func_L23_0041A038 is matched in L23_0041A038-g8.c. */

/* func_L23_0041A3B8 is defined in L23_0041A3B8-g8.c. */

/* func_L23_0041A7A0 is matched in L23_0041A7A0-g8.c. */

/* func_L23_0041AFE8 is matched in L23_0041AFE8-g8.c (built with -fno-sched-interblock). */

/* func_L23_0041B188 is matched in L23_0041B188-g8.c. */

extern void module_l00_call_handler(void);

/* Calls the measured shared helper and reports success. */
/* Does nothing but call a shared helper and report that it worked. */
s32 mothership_call_helper_return_true(void) {
    module_l00_call_handler();
    return 1;
}

extern float math_fabs(float);

/* Relatches the first measure when the incoming one has moved at least a tenth away. */
void mothership_relatch_first_measure(Moby *moby, float *newMeasure) {
    MothershipVars *state = moby->pvars;

    if (!(math_fabs(state->speed_goal - *newMeasure) < 0.1f)) {
        state->speed_goal = *newMeasure;
        state->speed_change = 0;
        state->unk_5DC = 0;
    }
}

/* Clears three words of the state at +0x68. */
void mothership_clear_measure_flags(Moby *moby) {
    MothershipVars *state = moby->pvars;

    state->speed_change = 0;
    *(s32 *)&state->speed_now = 0;
    state->unk_5DC = 0;
}

/* Returns the new value in $f0. Declared void, the call leaves $f0 free and the measure
 * reloaded right after it takes $f0 where retail has $f1. */
extern float math_step_value_toward_target(float *, float *, float, float, float, float);

/* Springs the second measure toward its target, doubles the word at +0x74, and latches the
 * measure once it is within a tenth of the target. */
void mothership_spring_second_measure(Moby *moby) {
    MothershipVars *state = moby->pvars;

    if (state->is_rising != 0)
        return;
    math_step_value_toward_target(&state->height_offset, &state->height_speed, state->height_goal,
                  0.016666668f, 0.016666668f, 0.40833336f);
    state->move.braking *= 2.0f;
    if (math_fabs(state->height_offset - state->height_goal) < 0.1f) {
        state->is_rising = 1;
        state->height_speed = 0;
    }
}

/* The same relatch as the first measure, for the second one and its own flags. */
void mothership_relatch_second_measure(Moby *moby, float *newMeasure) {
    MothershipVars *state = moby->pvars;

    if (!(math_fabs(state->height_goal - *newMeasure) < 0.1f)) {
        state->height_goal = *newMeasure;
        state->height_speed = 0;
        state->is_rising = 0;
    }
}

/* func_L23_0041B6D8 is matched in L23_0041B6D8-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_0041B9F0 is defined in L23_0041B9F0-g8.c. */

/* func_L23_0041C0E8 is defined in L23_00416388-g8.c (it reads $gp data). */

/* func_L23_0041C578 is defined in L23_00416388-g8.c (it reads $gp data). */

/* func_L23_0041C6B0 is matched in L23_0041C6B0-g8.c (built with -frac2-qcopy). */

/* func_L23_0041C7D8 is matched in L23_00416388-g8.c */

/* The same table and counters func_L23_0041CCC0 clears below, declared the same way. */
extern s32 g_effect_pool_total __attribute__((sda));

extern s32 g_effect_pool_counts[3] __attribute__((sda));

extern s32 g_effect_pools[3][60];

extern char *SpawnLinkedScaledObject(char *, VecQuad *, s32, float);

extern char *linked_scaled_object_spawn_spin_shrink(char *, VecQuad *, s32, float);

extern char *linked_scaled_object_spawn_spinning_effect(char *, VecQuad *, s32, float);

/* Spawns an object of kind TYPE at POS in the first free slot of its row, counts it, and gives
 * it the position as it was on entry. Returns the slot index, or -1 when the row is full.
 * The do-while (0) around the first copy leaves loop notes after it, which the schedulers treat
 * as a barrier (the lever of func_00124818): the argument copies and the 16-byte copy stay
 * ahead of the search, so $a0 is free for the 0xF0 factor and the object goes to $t0. Wrapping
 * the search instead doubles its reference weights, and local-alloc then gives the first word
 * $v0 ahead of the table address. The vector is kept in memory (a TI128 local is kept in a
 * register pair across the calls), and the table pointer is read back by D[type][i]. */
s32 part_spawn_effect_in_free_slot(char *obj, VecQuad *pos, s32 type, s32 effectArg) {
    float saved[4] __attribute__((aligned(16)));
    char *slot;
    s32 i;

    do {
        *(VecQuad *)saved = *pos;
    } while (0);
    for (i = 0; i < 50; i++) {
        if (g_effect_pools[type][i] == 0)
            break;
        if (i == 49) {
            i = -1;
            break;
        }
    }
    if (i != -1) {
        switch (type) {
        case 0:
            g_effect_pools[type][i] = (s32)SpawnLinkedScaledObject(obj, pos, effectArg, 4.0f);
            break;
        case 1:
            g_effect_pools[type][i] = (s32)linked_scaled_object_spawn_spin_shrink(obj, pos, effectArg, 3.65f);
            break;
        case 2:
            g_effect_pools[type][i] = (s32)linked_scaled_object_spawn_spinning_effect(obj, pos, effectArg, 3.65f);
            break;
        }
        slot = (char *)g_effect_pools[type][i];
        if (slot != 0) {
            g_effect_pool_total++;
            g_effect_pool_counts[type]++;
            *(VecQuad *)(slot + 0x10) = *(VecQuad *)saved;
        }
    }
    return i;
}

/* func_L23_0041CA58 is defined in L23_0041CA58.c. */

/* The two sda declarations give retail's bare-symbol forms in this -G0 unit: the store through
 * $at and the unsplit address pair of the small array. */
extern s32 g_effect_pool_total __attribute__((sda));

extern s32 g_effect_pool_counts[3] __attribute__((sda));

extern s32 g_effect_pool_limits[4];

extern s32 g_effect_pools[3][60];

/* Clears the three collected rows and their counts, then latches the two state counters.
 * The row pointer is taken after the count store: taken first, it trades the registers of
 * the 0xF0 factor and the count array; and an explicit row (rather than D[i][j] in the inner
 * loop) keeps the multiply ahead of the counter increment, so the counter stays in place. */
void part_reset_effect_pools(Moby *moby) {
    DamoselPartResetVars *state = moby->pvars;
    s32 i, j;

    g_effect_pool_total = 0;
    for (i = 0; i < 3; i++) {
        s32 *row;

        g_effect_pool_counts[i] = 0;
        row = g_effect_pools[i];
        for (j = 0x31; j >= 0; j--)
            row[j] = 0;
    }
    g_effect_pool_limits[3] = state->unk_2FE;
    g_effect_pool_limits[2] = state->unk_2FA;
    g_effect_pool_limits[0] = 0;
    g_effect_pool_limits[1] = 0;
}

/* func_L23_0041CD58 is matched in L23_0041CD58-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_0041D0A0 is matched in L23_0041D0A0-g8.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_L23_0041D1F0 is matched in L23_0041D1F0-g8.c (built with -fno-gcse). */

/* func_L23_0041D398 is matched in L23_0041D398-g8.c. */

/* func_L23_0041DA48 is matched in L23_00416388-hud-g16.c (built with -G16 -g). */

/* A three-label switch, the third one sharing the default's body (the recipe of
 * func_L22_003A65E0): with only two cases cc1 emits a comparison chain, and the third label is
 * what makes it build the decision tree rooted on 0xE3B. */
/* Returns a size value from the moby private data, picked by its object class. */
float moby_get_scale_by_class(Moby *moby) {
    switch (moby->oclass) {
    case 0xE3A: /* moby class 3642 */
        return *(float *)(moby->pvars + 0x2C);
    case 0xE3B: /* moby class 3643 */
        return *(float *)(moby->pvars + 0x44);
    case 0xE3C: /* moby class 3644 */
    default:
        return *(float *)(moby->pvars + 0x44);
    }
}
