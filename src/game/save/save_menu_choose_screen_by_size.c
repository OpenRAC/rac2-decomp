#include "common.h"
#include "structs/memcard.h"

extern MemoryCardState g_memcard_state_size_step;

extern int g_save_menu_screen_size_step;

extern MemoryCardState g_memcard_state_confirm_step;

extern int g_save_menu_flags_confirm_step;

extern int g_save_menu_screen_confirm_step;

extern MemoryCardState g_memcard_state_confirm_flag_step;

extern unsigned int g_save_menu_flags_confirm_flag_step;

extern int g_save_menu_screen_confirm_flag_step;

extern int ref_L00_00309900_01;

/* Save menu screen step: when the memory card is idle, picks screen 12, 3, 19 or 16 depending on the error word, the selection and the saved size. */
void save_menu_choose_screen_by_size(void)
{
    short phase;
    if (g_memcard_state_size_step.state != 2 || g_memcard_state_size_step.job >= 0)
        return;
    if (g_memcard_state_size_step.error != 0) {
        g_save_menu_screen_size_step = 12;
        return;
    }
    if (g_memcard_state_size_step.card[0].result < -1) {
        g_save_menu_screen_size_step = 3;
        return;
    }
    phase = g_memcard_state_size_step.card[0].save_index;
    if (phase == -2) {
        if (g_memcard_state_size_step.card[0].free + g_memcard_state_size_step.card[0].used_blocks < 475)
            g_save_menu_screen_size_step = 19;
        else
            g_save_menu_screen_size_step = 12;
        return;
    }
    if (phase >= -1)
        g_save_menu_screen_size_step = 16;
}

/* Save menu screen step: goes to screen 3 when something is selected, or to screen 13 when a flag is set. */
void save_menu_choose_screen_on_confirm(void)
{
    if (g_memcard_state_confirm_step.card[0].result != 0) {
        g_save_menu_screen_confirm_step = 3;
        return;
    }
    if ((g_save_menu_flags_confirm_step & 2) != 0)
        g_save_menu_screen_confirm_step = 13;
}

/* Save menu screen step: goes to screen 3, or reacts to two flags by moving to screen 24, 12 or 14. */
void save_menu_choose_screen_on_confirm_flags(void)
{
    if (g_memcard_state_confirm_flag_step.card[0].result != 0) {
        g_save_menu_screen_confirm_flag_step = 3;
        return;
    }
    if ((g_save_menu_flags_confirm_flag_step & 0x20u) != 0) {
        g_save_menu_flags_confirm_flag_step ^= 0x20u;
        if (ref_L00_00309900_01 != 0)
            g_save_menu_screen_confirm_flag_step = 24;
        else
            g_save_menu_screen_confirm_flag_step = 12;
        return;
    }
    if ((g_save_menu_flags_confirm_flag_step & 0x10u) != 0) {
        g_save_menu_flags_confirm_flag_step ^= 0x10u;
        g_save_menu_screen_confirm_flag_step = 14;
    }
}
