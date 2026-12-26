/* KEPT: built with -frac2-qcopy, because retail keeps the addresses of the 16-byte copies in registers. */
#include "structs/effect_slot.h"
#include "names.h"

typedef int Quad __attribute__((mode(TI)));

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x348];
    /* 0x348 */ s16 attached; /* his moby says which way is up (assumed) */
    u8 unk_34A[0x1F46];
    /* 0x2290 */ Moby *moby;
} HeroState;

extern HeroState g_hero_state;
/* Which way is up at a position (assumed: it also gives the direction of gravity). */
extern void gravity_get_up_direction(void *position, void *out, int mode);

/* Takes the first free effect slot for an owner and keeps the up direction at a position in it, or at the owner's own
   when position is 0. Returns the slot's index, or -1 when all are used. */
int part_alloc_effect_slot(Moby *owner, Quad *position, float ground_weight, float hero_weight, float attached_weight)
{
    int i = 0;
    EffectSlot *slot = g_effect_slot_table;
    f32 *up;
    Quad source_position;
    HeroState *hero;
    Quad *owner_position = (Quad *)owner->position;

    do {
        if (slot->owner == 0) {
            if (position) {
                source_position = *position;
            } else {
                source_position = *owner_position;
            }
            slot->owner = owner;
            slot->ground_weight = ground_weight;
            slot->hero_weight = hero_weight;
            slot->attached_weight = attached_weight;
            up = slot->up;
            hero = &g_hero_state;
            if (hero->attached != 0) {
                qcopy(up, hero->moby->rot_rows[2]);
            } else {
                gravity_get_up_direction(&source_position, slot, 1);
            }
            return i;
        }
        i++;
        slot++;
    } while (i < EFFECT_SLOT_COUNT);
    return -1;
}
