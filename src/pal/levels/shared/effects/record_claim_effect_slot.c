#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

#include "structs/vector.h"
extern char g_effect_records[];

/* Claims the first free record of the twenty-four 0xB0-byte records at g_effect_records for the
   owner, starts it at the owner and fills it with eighteen drawn values. */
void record_claim_effect_slot_pal(Moby *owner, char *vel, int life)
{
    char *base = g_effect_records;
    char *origin = (char *)owner->position;
    char *slot;
    int i;

    for (i = 0; i < 24; i++) {
        slot = base + i * 0xB0;
        if (*(int *)(slot + 0x9C) != 0)
            continue;
        *(char **)(slot + 0x9C) = (char *)owner;
        vec_copy(slot + 0x20, origin);
        vec_copy(slot + 0x40, vel);
        *(float *)(slot + 0x20) += math_random_float_range(-0.1f, 0.1f);
        *(float *)(slot + 0x24) += math_random_float_range(-0.1f, 0.1f);
        *(float *)(slot + 0x28) += math_random_float_range(-0.1f, 0.1f);
        *(float *)(slot + 0x50) = math_random_float_range(-3.1415927f, 3.1415927f);
        *(float *)(slot + 0x54) = math_random_float_range(-3.1415927f, 3.1415927f);
        *(float *)(slot + 0x58) = math_random_float_range(-3.1415927f, 3.1415927f);
        *(float *)(slot + 0x74) = math_random_float_range(-3.1415927f, 3.1415927f);
        *(float *)(slot + 0x78) = math_random_float_range(-3.1415927f, 3.1415927f);
        *(float *)(slot + 0x7C) = math_random_float_range(-3.1415927f, 3.1415927f);
        *(float *)(slot + 0x5C) = math_random_signed_float_range(0.001f, 0.005f);
        *(float *)(slot + 0x60) = math_random_signed_float_range(0.001f, 0.005f);
        *(float *)(slot + 0x64) = math_random_signed_float_range(0.001f, 0.005f);
        *(float *)(slot + 0x80) = math_random_signed_float_range(0.001f, 0.005f);
        *(float *)(slot + 0x84) = math_random_signed_float_range(0.001f, 0.005f);
        *(float *)(slot + 0x88) = math_random_signed_float_range(0.001f, 0.005f);
        *(float *)(slot + 0x68) = math_random_float_range(3.25f, 4.75f);
        *(float *)(slot + 0x6C) = math_random_float_range(3.25f, 4.75f);
        *(float *)(slot + 0x70) = math_random_float_range(3.25f, 4.75f);
        *(float *)(slot + 0x8C) = math_random_float_range(3.25f, 4.75f);
        *(float *)(slot + 0x90) = math_random_float_range(3.25f, 4.75f);
        *(float *)(slot + 0x94) = math_random_float_range(3.25f, 4.75f);
        vec_clear_128(slot);
        vec_clear_128(slot + 0x10);
        *(int *)(slot + 0x98) = 17;
        *(int *)(slot + 0xA8) = 0;
        *(int *)(slot + 0xA0) = life;
        *(int *)(slot + 0xA4) = life;
        break;
    }
}
