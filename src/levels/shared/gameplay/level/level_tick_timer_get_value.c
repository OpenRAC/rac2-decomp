#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern int g_hero_l01_control_mode;
extern char g_hud_overlay_timer __attribute__((sda));
extern int g_hud_overlay_result_code __attribute__((sda));

/* Counts down a timer while the level flag is clear, then returns a stored value. */
int level_tick_timer_get_value(void) {
    if (g_hero_l01_control_mode == 0) {
        if (fast_dec_word_timer(&g_hud_overlay_timer))
            level_clear_table_entry(0);
    }
    return g_hud_overlay_result_code;
}

extern int g_frame_counter_4;
extern int g_level_table_ptr;

/* Looks up a 16-bit value for an entry in a table, or gives -1 when the game is too early to have it. */
int level_get_table_entry_short(int index)
{
    int entryIndex = index;
    int table;

    if (g_frame_counter_4 < 5 || (table = g_level_table_ptr) == 0)
        return -1;
    return *(short *)(table + entryIndex * 0x28 + 0x24);
}


extern u8 g_hero_l01_state_block[];

/* The same object as plain g_hero_l01_control_mode above: that use stays absolute, this one is the
   $gp form the reach test reads. */
extern int g_hero_l01_control_mode_gp __asm__("D_L01_001A8F40") __attribute__((sda));


/* Reach test against the level's live record: rejects the two "gone" states, an empty
   pair, a closed door, a nonzero key field, the third mode and the $gp flag, then asks
   the helper whether the doubled radius fits, and finally whether the stored count
   covers the caller's index. */
int hero_is_reachable_for_count(u8 *target, int minCount, f32 radius) {
    Hero *hero = g_hero_l01_state_block;
    int limit = minCount;
    f32 radiusCopy = radius;
    int heroState = hero->state.current;
    f32 distance;

    if (heroState == HERO_STATE_VISIBOMB)
        return 0;
    if (heroState == HERO_STATE_RIDE)
        return 0;
    if (hero->health.hp == 0)
        return 0;
    if (hero->grounded_frames == 0)
        return 0;
    if (hero->air_frames != 0)
        return 0;
    if (hero->state.control_mode == HERO_MODE_LEDGE)
        return 0;
    if (g_hero_l01_control_mode_gp != 0)
        return 0;
    distance = fast_vec_dist(target + 0x10, (char *)hero + 0x80);
    if (radiusCopy + radiusCopy < distance)
        return 0;
    return g_frame_counter_4 >= limit;
}
