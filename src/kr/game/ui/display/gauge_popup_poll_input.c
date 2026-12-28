#include "common.h"
#include "enums/game_mode.h"
#include "game/math.h"
#include "game/gameplay.h"

extern void ui_clear_late_hook_kr(int index);
extern int g_current_game_mode_l00;
extern int g_gauge_popup_timer __attribute__((sda));
extern int g_gauge_popup_result __attribute__((sda));

/* Checks for a button press while the gauge pop-up is shown and, if so, asks the pop-up system to close it. */
int gauge_popup_poll_input_kr(void)
{
    if (g_current_game_mode_l00 == GAME_MODE_PLAY && fast_dec_word_timer(&g_gauge_popup_timer) != 0)
        ui_clear_late_hook_kr(1);
    return g_gauge_popup_result;
}
