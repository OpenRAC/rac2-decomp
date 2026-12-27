#include "common.h"
#include "game/math.h"
#include "game/gameplay.h"
extern int g_current_game_mode_l01;
extern char g_hud_overlay_timer __attribute__((sda));
extern int g_hud_overlay_result_code __attribute__((sda));

/* Ticks the HUD overlay timer while the hero is in normal control, clears table entry 0 when it ends, and returns the overlay result code (PAL). */
int level_tick_timer_get_value_pal(void) {
    if (g_current_game_mode_l01 == 0) {
        if (fast_dec_word_timer(&g_hud_overlay_timer))
            level_clear_table_entry(0);
    }
    return g_hud_overlay_result_code;
}
