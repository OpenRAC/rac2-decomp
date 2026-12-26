#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AnimStartSlotVars {
    /* 0x00 */ u8 pad_00[0x4E0];
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s32 unk_4E4;
    /* 0x4E8 */ s32 slot;
} AnimStartSlotVars;

/* The private data of the object, as far as this file uses it. */
typedef struct AnimStartVars {
    /* 0x00 */ u8 pad_00[0x4E0];
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s32 unk_4E4;
    /* 0x4E8 */ s32 slot;
} AnimStartVars;

extern u8 g_music_stream_state[];

/* shared native body of family cbc1388ebe801e68 */
/* Starts the animation in the given slot on an object, unless another one is already running, and sets its timer. (PAL: 50 Hz timings) */
void anim_start_slot_pal(Moby *moby, int slot) {
    Moby *state = g_music_stream_state;
    AnimStartSlotVars *vars = moby->pvars;
    int bit;
    if ((int)state->pvars != 0) return;
    if ((int)state->pclass != -1) return;
    if (slot == vars->slot) return;
    bit = 1 << slot;
    { u8 *entry = (u8 *)vars + slot * 4; *(int *)&state->pclass = (*(int *)(entry + 0x480) & 0x3fff) + 2000; }
    *(int *)&state->next = 0;
    vars->slot = slot;
    vars->unk_4E4 = 1500;
    vars->unk_4E0 |= bit;
}

extern int math_random_int_below(int a0);
extern void anim_start_free_slot_in_range(u8 *a0, int a1, int a2);
extern int math_random_int_below(int a0);

/* Arm one animation slot in the range [a1, a2]: a random slot of the range is
 * tried first and the next one after it, wrapping around, until a free slot
 * is found; when every slot of the range is taken, the range is cleared and
 * the last slot tried is armed.
 *
 * The mask lives in the controller at +0x4E0 of the object at +0x68.
 */
void anim_start_free_slot_in_range_pal(Moby *moby, int first, int last) {
    AnimStartVars *vars = moby->pvars;
    int count;
    int offset;
    int i;

    if (last < first)
        return;
    count = last - first + 1;
    offset = math_random_int_below(count);
    for (i = 0; i < count; i++) {
        int slot = first + offset;
        if (((vars->unk_4E0 >> slot) ^ 1) & 1) {
            anim_start_slot(moby, slot);
            return;
        }
        offset = (offset + 1) % count;
    }
    i = 0;
    if (count > 0) {
        int mask = vars->unk_4E0;
        for (; i < count; i++) {
            mask &= ~(1 << (first + i));
        }
        vars->unk_4E0 = mask;
    }
    anim_start_slot(moby, first + offset);
}

