#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

/* hero_update_moby_from_hero in its own unit for the grouped lq/sq profile. Its first two
   callees differ by level (ref_ names). */


extern void hero_set_pair_flag_bit_any(void);
extern void hero_clear_pair_flag_bit_any(void);

/* Places the hero's moby at the hero and, when it is standing on something,
   updates its two foot contacts. */
void hero_update_moby_from_hero(void)
{
    float footPos[4] __attribute__((aligned(16)));
    float footHeight;
    Moby *mobyPtr;

    if (g_hero.hide_hero != 0)
        hero_set_pair_flag_bit_any();
    else
        hero_clear_pair_flag_bit_any();
    if (g_hero.vehicle_mode != HERO_AS_RECEIVER_BOT)
        hero_set_objects_flag_bit();
    g_hero.moby->hit_slot = 0xFF;
    mobyPtr = g_hero.moby;
    vec_copy(mobyPtr->position, &g_hero.motion);
    vec_copy(mobyPtr->rot, g_hero.motion.rot);
    mem_copy_aligned(mobyPtr->rot_rows, &g_hero, 0x30);
    refresh_moby_spatial_bounds(g_hero.moby);
    if (g_hero.collision_off_frames != 0 || g_hero.moby->collision == 0)
        return;
    vec_copy(footPos, &g_hero.motion);
    hero_apply_mode_transform_reversed(footPos, footPos, g_hero.capsule_bottom);
    vec_store_transformed_entry(g_hero.moby, 0, footPos, g_hero.capsule_radius, g_hero.capsule_top - g_hero.capsule_bottom);
    footHeight = g_hero.capsule_radius + 0.05f;
    vec_copy(footPos, &g_hero.motion);
    hero_apply_mode_transform_reversed(footPos, footPos, footHeight);
    vec_store_transformed_entry(g_hero.moby, 1, footPos, g_hero.capsule_radius, g_hero.capsule_top - footHeight);
}
