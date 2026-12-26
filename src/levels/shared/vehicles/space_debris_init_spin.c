#include "common.h"
#include "structs/lightning_bolt.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


extern char g_effect_records[];

/* Claims the first free record of the twenty-four 0xB0-byte records at g_effect_records for the
   owner, starts it at the owner and fills it with eighteen drawn values. */
/* Takes a free debris slot and fills it with random spin and size values so a piece of debris
   tumbles away from the owner. */
void space_debris_init_spin(Moby *owner, char *vel, int life)
{
    char *base = g_effect_records;
    char *origin = owner->position;
    LightningBolt *slot;
    int i;

    for (i = 0; i < 24; i++) {
        slot = base + i * 0xB0;
        if (((int)slot->owner) != 0)
            continue;
        slot->owner = owner;
        *(VecQuad *)slot->start = *(VecQuad *)origin;
        *(VecQuad *)slot->target = *(VecQuad *)vel;
        slot->start[0] += math_random_float_range(-0.1f, 0.1f);
        slot->start[1] += math_random_float_range(-0.1f, 0.1f);
        slot->start[2] += math_random_float_range(-0.1f, 0.1f);
        slot->start_angles[0] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->start_angles[1] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->start_angles[2] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->tip_angles[0] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->tip_angles[1] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->tip_angles[2] = math_random_float_range(-3.14159274f, 3.14159274f);
        slot->start_turns[0] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_turns[1] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_turns[2] = math_random_signed_float_range(0.001f, 0.005f);
        slot->tip_turns[0] = math_random_signed_float_range(0.001f, 0.005f);
        slot->tip_turns[1] = math_random_signed_float_range(0.001f, 0.005f);
        slot->tip_turns[2] = math_random_signed_float_range(0.001f, 0.005f);
        slot->start_radii[0] = math_random_float_range(3.25f, 4.75f);
        slot->start_radii[1] = math_random_float_range(3.25f, 4.75f);
        slot->start_radii[2] = math_random_float_range(3.25f, 4.75f);
        slot->tip_radii[0] = math_random_float_range(3.25f, 4.75f);
        slot->tip_radii[1] = math_random_float_range(3.25f, 4.75f);
        slot->tip_radii[2] = math_random_float_range(3.25f, 4.75f);
        vec_clear_128(slot);
        vec_clear_128(slot->tip_bend);
        slot->hold_timer = 20;
        slot->has_arrived = 0;
        slot->travel_timer = life;
        slot->travel_time = life;
        break;
    }
}
