#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "pvars/space_ship.h"

/* The private data of the object, as far as this file uses it. */

/* The private data of the object, as far as this file uses it. */

extern u8 g_music_stream_state[];

/* shared native body of family cbc1388ebe801e68 */
/* Starts the animation in the given slot on an object, unless another one is already running, and sets its timer. (PAL: 50 Hz timings) */
void anim_start_slot_pal(Moby *moby, int slot) {
    Moby *animState = g_music_stream_state;
    SpaceShipVars *vars = moby->pvars;
    int bit;
    if ((int)animState->pvars != 0) return;
    if ((int)animState->pclass != -1) return;
    if (slot == vars->anim_slot) return;
    bit = 1 << slot;
    { u8 *entry = (u8 *)vars + slot * 4; *(int *)&animState->pclass = (*(int *)(entry + 0x480) & 0x3fff) + 2000; }
    animState->next = 0;
    vars->anim_slot = slot;
    vars->anim_slot_timer = 1500;
    vars->anim_slots_used |= bit;
}

/* Arm one animation slot in the range [a1, a2]: a random slot of the range is
 * tried first and the next one after it, wrapping around, until a free slot
 * is found; when every slot of the range is taken, the range is cleared and
 * the last slot tried is armed.
 *
 * The mask lives in the controller at +0x4E0 of the object at +0x68.
 */
void anim_start_free_slot_in_range_pal(Moby *moby, int first, int last) {
    SpaceShipVars *ctl = moby->pvars;
    int count;
    int offset;
    int i;

    if (last < first)
        return;
    count = last - first + 1;
    offset = math_random_int_below(count);
    for (i = 0; i < count; i++) {
        int slot = first + offset;
        if (((ctl->anim_slots_used >> slot) ^ 1) & 1) {
            anim_start_slot(moby, slot);
            return;
        }
        offset = (offset + 1) % count;
    }
    i = 0;
    if (count > 0) {
        int mask = ctl->anim_slots_used;
        for (; i < count; i++) {
            mask &= ~(1 << (first + i));
        }
        ctl->anim_slots_used = mask;
    }
    anim_start_slot(moby, first + offset);
}
