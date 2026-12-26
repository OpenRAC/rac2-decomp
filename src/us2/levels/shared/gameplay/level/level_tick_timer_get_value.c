#include "include_asm.h"
#include "names.h"
extern int g_hero_l01_control_mode;
extern char g_hud_overlay_timer __attribute__((sda));
extern int g_hud_overlay_result_code __attribute__((sda));
extern int fast_dec_word_timer(char *);
extern void level_clear_table_entry(int);

/* Clears the first level table entry when the HUD timer test fires and returns the overlay result code. */
int level_tick_timer_get_value_us2(void) {
    if (g_hero_l01_control_mode == 0) {
        if (fast_dec_word_timer(&g_hud_overlay_timer))
            level_clear_table_entry(0);
    }
    return g_hud_overlay_result_code;
}
