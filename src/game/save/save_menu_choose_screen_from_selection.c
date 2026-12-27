#include "common.h"
#include "enums/save_screen.h"
#include "structs/memcard.h"

extern MemoryCardState g_memcard_state_selection_step;

extern int g_save_menu_flags_selection_step;

extern int g_save_menu_screen_selection_step;

extern MemoryCardState g_memcard_state_flag_step;

extern int g_save_menu_flags_flag_step;

extern int g_save_menu_screen_flag_step;

extern int g_menu_panel_flag;

extern MemoryCardState g_memcard_state_button_step;

extern unsigned int g_save_menu_flags_button_step;

extern int g_save_menu_screen_button_step;

extern int g_menu_panel_active;

extern MemoryCardState g_memcard_state_reset_step;

extern int g_save_menu_screen_reset_step;

extern MemoryCardState g_memcard_state_card_error_step;

extern unsigned int g_save_menu_flags_card_error_step;

extern int g_save_menu_screen_card_error_step;

extern MemoryCardState g_memcard_state_selection_button_step;

extern unsigned int g_save_menu_flags_selection_button_step;

extern int g_save_menu_screen_selection_button_step;

/* Save menu screen step: waits for a memory card and sees whether it is formatted. */
void save_menu_choose_screen_from_selection(void)
{
    g_save_menu_flags_selection_step &= ~SAVE_FLAG_SAID_NO;
    if (g_memcard_state_selection_step.card[0].type != CARD_TYPE_PS2)
        return;
    if (g_memcard_state_selection_step.card[0].result == 0) {
        g_save_menu_screen_selection_step = SAVE_SCREEN_CARD_FOUND;
        return;
    }
    if (g_memcard_state_selection_step.card[0].result == MC_NEW_CARD) {
        g_memcard_state_selection_step.card[0].result = 0;
        g_save_menu_screen_selection_step = SAVE_SCREEN_CARD_FOUND;
        return;
    }
    if (g_memcard_state_selection_step.card[0].result == MC_NO_FORMAT)
        g_save_menu_screen_selection_step = SAVE_SCREEN_INSERT_GAME_CARD;
}

/* Save menu screen step: with a card that is not formatted it asks whether to format it, once a menu is open. */
void save_menu_choose_screen_on_flag(void)
{
    if (g_memcard_state_flag_step.card[0].result != MC_NO_FORMAT) {
        g_save_menu_screen_flag_step = SAVE_SCREEN_NO_CARD;
        return;
    }
    if (g_menu_panel_flag != 0 || (g_save_menu_flags_flag_step & SAVE_FLAG_SAVE_PAGE) != 0)
        g_save_menu_screen_flag_step = SAVE_SCREEN_ASK_FORMAT;
}

/* Save menu screen step: the answer to "format the card?". After a no the title menu asks once more. */
void save_menu_choose_screen_on_buttons(void)
{
    if (g_memcard_state_button_step.card[0].result != MC_NO_FORMAT) {
        g_save_menu_screen_button_step = SAVE_SCREEN_NO_CARD;
        return;
    }
    if ((g_save_menu_flags_button_step & SAVE_FLAG_SAID_NO) != 0) {
        g_save_menu_flags_button_step ^= SAVE_FLAG_SAID_NO;
        if (g_menu_panel_active != 0)
            g_save_menu_screen_button_step = SAVE_SCREEN_ASK_NO_FORMAT;
        else
            g_save_menu_screen_button_step = SAVE_SCREEN_INSERT_GAME_CARD;
        return;
    }
    if ((g_save_menu_flags_button_step & SAVE_FLAG_SAID_FORMAT) != 0) {
        g_save_menu_flags_button_step ^= SAVE_FLAG_SAID_FORMAT;
        g_save_menu_screen_button_step = SAVE_SCREEN_START_FORMAT;
    }
}

/* Save menu screen step: starts to format the card. */
void save_menu_reset_selection(void)
{
    g_memcard_state_reset_step.card[0].result = 0;
    if (g_memcard_state_reset_step.job < 0) {
        g_memcard_state_reset_step.job_card = 0;
        g_memcard_state_reset_step.job = CARD_FORMAT;
    }
    g_save_menu_screen_reset_step = SAVE_SCREEN_FORMATS;
}

/* Save menu screen step: when the card is formatted, starts to create the save file, or says that it failed. */
void save_menu_choose_screen_on_card_error(void)
{
    if (g_memcard_state_card_error_step.state != CARD_IDLE || g_memcard_state_card_error_step.job >= 0)
        return;
    if (g_memcard_state_card_error_step.error != 0) {
        g_save_menu_screen_card_error_step = SAVE_SCREEN_FORMAT_FAILED;
        g_save_menu_flags_card_error_step |= SAVE_FLAG_ERROR_SHOWN;
        return;
    }
    g_save_menu_screen_card_error_step = SAVE_SCREEN_START_CREATE;
}

/* Save menu screen step: a card is there: looks for its saves once a menu is open. */
void save_menu_choose_screen_on_selection_buttons(void)
{
    if (g_memcard_state_selection_button_step.card[0].result != 0) {
        g_save_menu_screen_selection_button_step = SAVE_SCREEN_NO_CARD;
        return;
    }
    if ((g_save_menu_flags_selection_button_step & (SAVE_FLAG_SAVE_PAGE | SAVE_FLAG_LOAD_PAGE)) != 0) {
        g_save_menu_screen_selection_button_step = SAVE_SCREEN_START_CHECK;
        return;
    }
    if ((g_save_menu_flags_selection_button_step & SAVE_FLAG_SAVED) != 0)
        g_save_menu_screen_selection_button_step = SAVE_SCREEN_SAVES;
}
