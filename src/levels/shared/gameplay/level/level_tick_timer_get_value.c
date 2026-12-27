#include "common.h"
#include "structs/moby.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern int g_current_game_mode_l01;
extern char g_hud_overlay_timer __attribute__((sda));
extern int g_hud_overlay_result_code __attribute__((sda));

/* Counts down a timer while the level flag is clear, then returns a stored value. */
int level_tick_timer_get_value(void) {
    if (g_current_game_mode_l01 == 0) {
        if (fast_dec_word_timer(&g_hud_overlay_timer))
            ui_clear_late_hook(0);
    }
    return g_hud_overlay_result_code;
}

extern int g_level_frame_count_alt2;
extern int g_menu_active_entries_alt;

/* Looks up a 16-bit value for an entry in a table, or gives -1 when the game is too early to have it. */
int level_get_table_entry_short(int index)
{
    int entryIndex = index;
    int table;

    if (g_level_frame_count_alt2 < 5 || (table = g_menu_active_entries_alt) == 0)
        return -1;
    return *(short *)(table + entryIndex * 0x28 + 0x24);
}



/* The same object as plain g_current_game_mode_l01 above: that use stays absolute, this one is the
   $gp form the reach test reads. */


/* Reach test against the level's live record: rejects the two "gone" states, an empty
   pair, a closed door, a nonzero key field, the third mode and the $gp flag, then asks
   the helper whether the doubled radius fits, and finally whether the stored count
   covers the caller's index. */
int hero_is_reachable_for_count(Moby *target, int minCount, f32 radius) {
    Hero *hero = &g_hero;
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
    if (g_current_game_mode_l01 != 0)
        return 0;
    distance = fast_vec_dist(target->position, &hero->motion);
    if (radiusCopy + radiusCopy < distance)
        return 0;
    return g_level_frame_count_alt2 >= limit;
}
