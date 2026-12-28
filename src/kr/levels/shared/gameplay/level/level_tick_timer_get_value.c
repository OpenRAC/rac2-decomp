#include "common.h"
#include "structs/moby.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern void ui_clear_late_hook_kr(int index);

extern int g_current_game_mode_l01;
extern char g_hud_overlay_timer __attribute__((sda));
extern int g_hud_overlay_result_code __attribute__((sda));

/* Counts down a timer while the level flag is clear, then returns a stored value. */
int level_tick_timer_get_value_kr(void) {
    if (g_current_game_mode_l01 == 0) {
        if (fast_dec_word_timer(&g_hud_overlay_timer))
            ui_clear_late_hook_kr(0);
    }
    return g_hud_overlay_result_code;
}
