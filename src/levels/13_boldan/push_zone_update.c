#include "common.h"
#include "structs/cuboid.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"

extern Cuboid *g_cuboids_l13 __attribute__((sda));

/* Checks up to eight trigger boxes. When the player is inside one, it pushes the player along a set direction and sets a speed value. */
void push_zone_update(Moby *moby) {
    s32 *box_ids = moby->pvars;
    s32 i;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        moby->state = 1;
    }
    for (i = 0; i < 8; i++) {
        if (box_ids[i] != -1 && IsPointInCuboid(g_hero.motion.pos, box_ids[i]) != 0) {
            vec_scale_to_length(g_hero.gravity_override, &g_cuboids_l13[box_ids[i]], -1.0f);
            g_hero.gravity_override[3] = 10.0f;
        }
    }
}
