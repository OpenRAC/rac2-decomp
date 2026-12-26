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
    Debris *debris;
    int i;
    float out[4];
    VecQuad delta;
    VecQuad pos;

    for (i = 0; i < 12; i++) {
        debris = &g_debris_pieces[i];
        if (debris->owner == 0) {
            debris->owner = owner;
            debris->spin = math_random_angle();
            debris->speed = math_random_signed_float_range(1200.0f, 1400.0f) * PAL_SPEED(DEG_PER_SEC(1));
            debris->life = 0x1F;
            debris->scale = math_random_float_range(0.3f, 0.4f);
            moby_get_facing_direction(g_hero.moby->position, out);
            qcopy(&pos, g_hero.moby->position);
            FastVecAdd(&delta, &pos, out);
            FastVecCross(&pos, &pos, &delta);
            vec_scale_to_length(debris->dir, (float *)&pos, debris->scale);
            return;
        }
    }
}
