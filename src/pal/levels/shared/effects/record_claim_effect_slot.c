#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

#include "structs/vector.h"
#include "globals/effect_entry.h"
extern char g_effect_records[];

/* Claims the first free record of the twenty-four 0xB0-byte records at g_effect_records for the
   owner, starts it at the owner and fills it with eighteen drawn values. */
void record_claim_effect_slot_pal(Moby *owner, char *vel, int life)
{
    char *base = g_effect_records;
    char *origin = (char *)owner->position;
    EffectEntry *slot;
    int i;

    for (i = 0; i < 24; i++) {
        slot = base + i * 0xB0;
        if (*(int *)&slot->owner != 0)
            continue;
        slot->owner = (char *)owner;
        vec_copy(slot->start, origin);
        vec_copy(slot->end, vel);
        slot->start[0] += math_random_float_range(-0.1f, 0.1f);
        slot->start[1] += math_random_float_range(-0.1f, 0.1f);
        slot->start[2] += math_random_float_range(-0.1f, 0.1f);
        slot->start_angle[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        slot->start_angle[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        slot->start_angle[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        slot->end_angle[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        slot->end_angle[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        slot->end_angle[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        slot->start_turn[0] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_turn[1] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_turn[2] = math_random_signed_float_range(0.001f, 0.005f);
        slot->end_turn[0] = math_random_signed_float_range(0.001f, 0.005f);
        slot->end_turn[1] = math_random_signed_float_range(0.001f, 0.005f);
        slot->end_turn[2] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_size[0] = math_random_float_range(3.25f, 4.75f);
        slot->start_size[1] = math_random_float_range(3.25f, 4.75f);
        slot->start_size[2] = math_random_float_range(3.25f, 4.75f);
        slot->end_size[0] = math_random_float_range(3.25f, 4.75f);
        slot->end_size[1] = math_random_float_range(3.25f, 4.75f);
        slot->end_size[2] = math_random_float_range(3.25f, 4.75f);
        vec_clear_128(slot);
        vec_clear_128(slot->end_bend);
        slot->timer = 17;
        slot->dying = 0;
        slot->active = life;
        *(int *)((u8 *)slot + 0xA4) = life;
        break;
    }
}
