#include "names.h"
/* func_002FED90 in its own unit: it takes the first free slot of the 128-entry
   effect table at 0x002212E0 for obj, filling its position, its xyz and its owner,
   and answers the slot's index (or -1 when the table is full). Retail's two
   128-bit copies of the source vector keep their addresses in registers, which
   is the opt-in grouped copy, so config/cflags.txt gives this file
   "-O2 -G0 -ffunction-sections -frac2-qcopy". The resident's quad (when its
   +0x348 halfword is set) goes into the slot through qcopy() and a pointer to the
   slot's position, the copy retail makes in $a0. */

#include "include_asm.h"
#include "common.h"

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    Quad pos;
    float x, y, z;
    char *owner;
} EffectSlot;

extern EffectSlot g_effect_slot_table[];
extern char g_hero_state[];
extern void cam_compute_view_direction(void *, void *, int);

/* Claims the first free effect slot for `owner`, stores the three values in it and returns its
   index, or -1 if all 128 are used. The slot position comes from the hero when a hero flag is
   set, otherwise it is computed from `position` (or the owner's position when `position` is
   null). */
int part_alloc_effect_slot(char *owner, Quad *position, float x, float y, float z)
{
    int i = 0;
    EffectSlot *slot = g_effect_slot_table;
    Quad *slot_position;
    Quad source_position;
    char *hero;
    Quad *owner_position = (Quad *)(owner + 0x10);

    do {
        if (slot->owner == 0) {
            if (position)
                source_position = *position;
            else
                source_position = *owner_position;
            slot->owner = owner;
            slot->x = x;
            slot->y = y;
            slot->z = z;
            slot_position = &slot->pos;
            hero = g_hero_state;
            if (*(short *)(hero + 0x348) != 0)
                qcopy(slot_position, *(char **)(hero + 0x2290) + 0xE0);
            else
                cam_compute_view_direction(&source_position, slot, 1);
            return i;
        }
        i++;
        slot++;
    } while (i < 0x80);
    return -1;
}
