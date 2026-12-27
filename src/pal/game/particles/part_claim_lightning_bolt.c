#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/lightning_bolt.h"
#include "pal_units.h"

#define HALF_TURN PI

typedef struct RecordView {
    unsigned char prefix_00[0x50];
    float f_50;
    float f_54;
    float f_58;
    float f_5C;
    float f_60;
    float f_64;
    float f_68;
    float f_6C;
    float f_70;
    float f_74;
    float f_78;
    float f_7C;
    float f_80;
    float f_84;
    float f_88;
    float f_8C;
    float f_90;
    float f_94;
    int w_98;
    int w_9C;
    int w_A0;
    int w_A4;
    int w_A8;
    unsigned char tail_AC[4];
} RecordView;

/* Claims the first free record of the twelve 0xB0-byte records at g_lightning_bolts, keeps the owner's
   pointer in it, copies two quadwords in and fills the drawn values. */
void part_claim_lightning_bolt_pal(char *owner, void *target, int travel_time)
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
        vec_copy(piece->start, g_hero.motion.body_center);
        vec_copy(piece->target, target);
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
        piece->hold_timer = 17;
        piece->travel_time = travel_time;
        break;
    }
}
