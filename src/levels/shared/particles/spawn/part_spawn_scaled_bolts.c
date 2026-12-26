#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/particles.h"

#define LAST_BOLT_LEVEL 25 /* later levels give as much as this one */
#define CLOSE_DISTANCE 7.0f

extern u32 g_current_map_index MACRO_ADDR;
extern s32 g_bolt_amount_by_level[];

/* Spawns bolts from a moby; the amount grows with the level. Near the hero they get another flag, which has them picked
   up by themselves (assumed). */
void part_spawn_scaled_bolts(Moby *moby, s32 multiplier, f32 height)
{
    s32 flags = 1;
    u32 level;
    s32 amount;

    if (fast_vec_dist(moby->position, (g_hero.motion.pos)) < CLOSE_DISTANCE) {
        flags = 3;
    }
    level = g_current_map_index;
    if (level > LAST_BOLT_LEVEL) {
        level = LAST_BOLT_LEVEL;
    }
    amount = g_bolt_amount_by_level[level] * multiplier - 1;
    part_spawn_bolt_pickups(moby, amount, amount, flags, -1, 0, height);
}
