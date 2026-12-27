#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
typedef struct { float dir[4]; float spin; float speed; int life; void *owner; float scale; char pad24[0xC]; } Debris;
extern Debris g_debris_pieces[];

/* Takes the first free debris slot for owner: a random spin and speed, a 37-frame life, and a
   direction pointing away from the hero's target. */
void part_claim_debris_piece_pal(void *owner)
{
    Debris *piece;
    int i;
    float facing[4];
    VecQuad ahead;
    VecQuad pos;

    for (i = 0; i < 12; i++) {
        piece = &g_debris_pieces[i];
        if (piece->owner == 0) {
            piece->owner = owner;
            piece->spin = math_random_angle();
            piece->speed = math_random_signed_float_range(1200.0f, 1400.0f) * PAL_SPEED(DEG_PER_SEC(1));
            piece->life = 0x1F;
            piece->scale = math_random_float_range(0.3f, 0.4f);
            moby_get_facing_direction(g_hero.moby->position, facing);
            qcopy(&pos, g_hero.moby->position);
            FastVecAdd(&ahead, &pos, facing);
            FastVecCross(&pos, &pos, &ahead);
            vec_scale_to_length(piece->dir, (float *)&pos, piece->scale);
            return;
        }
    }
}
