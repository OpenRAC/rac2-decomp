#include "common.h"
#include "structs/debris_piece.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern DebrisPiece g_debris_pieces[];

/* Takes the first free debris slot for owner: a random spin and speed, a 37-frame life, and a
   direction pointing away from the hero's target. */
void part_claim_debris_piece_pal(void *owner)
{
    DebrisPiece *piece;
    int i;
    float facing[4];
    VecQuad ahead;
    VecQuad pos;

    for (i = 0; i < DEBRIS_PIECE_COUNT; i++) {
        piece = &g_debris_pieces[i];
        if (piece->owner == 0) {
            piece->owner = owner;
            piece->angle = math_random_angle();
            piece->turn = math_random_signed_float_range(1200.0f, 1400.0f) * PAL_SPEED(DEG_PER_SEC(1));
            piece->timer = 0x1F;
            piece->distance = math_random_float_range(0.3f, 0.4f);
            moby_get_facing_direction(g_hero.moby->position, facing);
            qcopy(&pos, g_hero.moby->position);
            FastVecAdd(&ahead, &pos, facing);
            FastVecCross(&pos, &pos, &ahead);
            vec_scale_to_length(piece->offset, (float *)&pos, piece->distance);
            return;
        }
    }
}
