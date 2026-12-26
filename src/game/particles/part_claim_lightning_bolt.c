#include "structs/lightning_bolt.h"
#include "names.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

#define HALF_TURN 3.14159274f

extern char g_hero_target_point[];

/* Takes the first free lightning bolt for an owner. It goes from the hero's target point to a target in travel_time
   frames, and its two ends bend in random ways. */
void part_claim_lightning_bolt(char *owner, void *target, int travel_time)
{
    LightningBolt *pieces = g_lightning_bolts;
    LightningBolt *piece;
    int i;

    for (i = 0; i < LIGHTNING_BOLT_COUNT; i++) {
        piece = pieces + i;
        if (piece->owner != 0) {
            continue;
        }
        piece->owner = owner;
        *(Quad *)piece->start = *(Quad *)g_hero_target_point;
        *(Quad *)piece->target = *(Quad *)target;
        piece->start_angles[0] = math_random_float_range(-HALF_TURN, HALF_TURN);
        piece->start_angles[1] = math_random_float_range(-HALF_TURN, HALF_TURN);
        piece->start_angles[2] = math_random_float_range(-HALF_TURN, HALF_TURN);
        piece->tip_angles[0] = math_random_float_range(-HALF_TURN, HALF_TURN);
        piece->tip_angles[1] = math_random_float_range(-HALF_TURN, HALF_TURN);
        piece->tip_angles[2] = math_random_float_range(-HALF_TURN, HALF_TURN);
        piece->start_turns[0] = math_random_signed_float_range(0.001f, 0.005f);
        piece->start_turns[1] = math_random_signed_float_range(0.001f, 0.005f);
        piece->start_turns[2] = math_random_signed_float_range(0.001f, 0.005f);
        piece->tip_turns[0] = math_random_signed_float_range(0.001f, 0.005f);
        piece->tip_turns[1] = math_random_signed_float_range(0.001f, 0.005f);
        piece->tip_turns[2] = math_random_signed_float_range(0.001f, 0.005f);
        piece->start_radii[0] = math_random_float_range(3.25f, 4.75f);
        piece->start_radii[1] = math_random_float_range(3.25f, 4.75f);
        piece->start_radii[2] = math_random_float_range(3.25f, 4.75f);
        piece->tip_radii[0] = math_random_float_range(3.25f, 4.75f);
        piece->tip_radii[1] = math_random_float_range(3.25f, 4.75f);
        piece->tip_radii[2] = math_random_float_range(3.25f, 4.75f);
        vec_clear_128(piece->start_bend);
        vec_clear_128(piece->tip_bend);
        piece->has_arrived = 0;
        piece->travel_timer = travel_time;
        piece->hold_timer = 20;
        piece->travel_time = travel_time;
        break;
    }
}
