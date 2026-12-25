#include "structs/debris_piece.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef int Quadword __attribute__((mode(TI)));

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x2290];
    /* 0x2290 */ Moby *moby;
} HeroState;

extern HeroState g_hero_state;
extern void moby_get_facing_direction(void *position, void *out);
extern void FastVecCross(void *out, void *a, void *b);

/* Takes the first free debris piece for an owner and starts it beside the hero, with a random angle, turn and
   distance. */
void part_claim_debris_piece(void *owner)
{
    DebrisPiece *piece;
    int i;
    float facing[4];
    Quadword ahead;
    Quadword position;

    for (i = 0; i < DEBRIS_PIECE_COUNT; i++) {
        piece = &g_debris_pieces[i];
        if (piece->owner == 0) {
            piece->owner = owner;
            piece->angle = math_random_angle();
            piece->turn = math_random_signed_float_range(1200.0f, 1400.0f) * 0.00029088825f /* 1/60 of a degree */;
            piece->timer = DEBRIS_PIECE_LIFE;
            piece->distance = math_random_float_range(0.3f, 0.4f);
            moby_get_facing_direction(g_hero_state.moby->position, facing);
            /* The cross product of the hero's position and a point ahead of him points to his side. */
            qcopy(&position, g_hero_state.moby->position);
            FastVecAdd(&ahead, &position, facing);
            FastVecCross(&position, &position, &ahead);
            vec_scale_to_length(piece->offset, &position, piece->distance);
            return;
        }
    }
}
