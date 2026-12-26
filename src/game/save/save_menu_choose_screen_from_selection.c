#include "common.h"
#include "structs/memcard.h"

extern MemoryCardState g_memcard_state_selection_step;

extern int g_save_menu_flags_selection_step;

extern int g_save_menu_screen_selection_step;

extern MemoryCardState g_memcard_state_flag_step;

extern int g_save_menu_flags_flag_step;

extern int g_save_menu_screen_flag_step;

extern int ref_L00_00309638_01;

extern MemoryCardState g_memcard_state_button_step;

extern unsigned int g_save_menu_flags_button_step;

extern int g_save_menu_screen_button_step;

extern int ref_L00_00309688_01;

extern MemoryCardState g_memcard_state_reset_step;

extern int g_save_menu_screen_reset_step;

extern MemoryCardState g_memcard_state_card_error_step;

extern unsigned int g_save_menu_flags_card_error_step;

extern int g_save_menu_screen_card_error_step;

extern MemoryCardState g_memcard_state_selection_button_step;

extern unsigned int g_save_menu_flags_selection_button_step;

extern int g_save_menu_screen_selection_button_step;

/* Save menu screen step: clears a flag and, when the list is in mode 2, jumps to another menu screen depending on the selection. */
void save_menu_choose_screen_from_selection(void)
{
    g_save_menu_flags_selection_step &= ~0x20;
    if (g_memcard_state_selection_step.card[0].type != 2)
        return;
    if (g_memcard_state_selection_step.card[0].result == 0) {
        g_save_menu_screen_selection_step = 9;
        return;
    }
    if (g_memcard_state_selection_step.card[0].result == -1) {
        g_memcard_state_selection_step.card[0].result = 0;
        g_save_menu_screen_selection_step = 9;
        return;
    }
    if (g_memcard_state_selection_step.card[0].result == -2)
        g_save_menu_screen_selection_step = 5;
}

/* Save menu screen step: goes to screen 3 unless the selection is -2, in which case a flag can send it to screen 6. */
void save_menu_choose_screen_on_flag(void)
{
    if (g_memcard_state_flag_step.card[0].result != -2) {
        g_save_menu_screen_flag_step = 3;
        return;
    }
    if (ref_L00_00309638_01 != 0 || (g_save_menu_flags_flag_step & 2) != 0)
        g_save_menu_screen_flag_step = 6;
}

/* Save menu screen step: reacts to two button flags (screen 23 or 5, and screen 7), or goes to screen 3 when the selection is not -2. */
void save_menu_choose_screen_on_buttons(void)
{
    if (g_memcard_state_button_step.card[0].result != -2) {
        g_save_menu_screen_button_step = 3;
        return;
    }
    if ((g_save_menu_flags_button_step & 0x20u) != 0) {
        g_save_menu_flags_button_step ^= 0x20u;
        if (ref_L00_00309688_01 != 0)
            g_save_menu_screen_button_step = 23;
        else
            g_save_menu_screen_button_step = 5;
        return;
    }
    if ((g_save_menu_flags_button_step & 0x8u) != 0) {
        g_save_menu_flags_button_step ^= 0x8u;
        g_save_menu_screen_button_step = 7;
    }
}

/* Save menu screen step: clears the selection, picks entry 3 if nothing is chosen, then moves to screen 8. */
void save_menu_reset_selection(void)
{
    g_memcard_state_reset_step.card[0].result = 0;
    if (g_memcard_state_reset_step.job < 0) {
        g_memcard_state_reset_step.job_card = 0;
        g_memcard_state_reset_step.job = 3;
    }
    g_save_menu_screen_reset_step = 8;
}

/* Save menu screen step: when the memory card is idle and no request is waiting, moves to screen 17 or 14 depending on an error word. */
void save_menu_choose_screen_on_card_error(void)
{
    if (g_memcard_state_card_error_step.state != 2 || g_memcard_state_card_error_step.job >= 0)
        return;
    if (g_memcard_state_card_error_step.error != 0) {
        g_save_menu_screen_card_error_step = 17;
        g_save_menu_flags_card_error_step |= 0x40u;
        return;
    }
    g_save_menu_screen_card_error_step = 14;
}

/* Save menu screen step: goes to screen 3, 10 or 25 depending on the selection and which button flags are set. */
void save_menu_choose_screen_on_selection_buttons(void)
{
    if (g_memcard_state_selection_button_step.card[0].result != 0) {
        g_save_menu_screen_selection_button_step = 3;
        return;
    }
    if ((g_save_menu_flags_selection_button_step & 6u) != 0) {
        g_save_menu_screen_selection_button_step = 10;
        return;
    }
    if ((g_save_menu_flags_selection_button_step & 0x200u) != 0)
        g_save_menu_screen_selection_button_step = 25;
}
