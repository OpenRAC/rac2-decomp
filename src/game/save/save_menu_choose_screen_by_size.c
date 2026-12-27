#include "common.h"
#include "enums/save_screen.h"
#include "structs/memcard.h"

extern MemoryCardState g_memcard_state_size_step;

extern int g_save_menu_screen_size_step;

extern MemoryCardState g_memcard_state_confirm_step;

extern int g_save_menu_flags_confirm_step;

extern int g_save_menu_screen_confirm_step;

extern MemoryCardState g_memcard_state_confirm_flag_step;

extern unsigned int g_save_menu_flags_confirm_flag_step;

extern int g_save_menu_screen_confirm_flag_step;

extern int g_menu_panel_active;

/* Save menu screen step: when the search for saves is over, shows that there is no card, no save file or no space for one, or goes on when the saves are there. */
void save_menu_choose_screen_by_size(void)
{
    short save;
    if (g_memcard_state_size_step.state != CARD_IDLE || g_memcard_state_size_step.job >= 0)
        return;
    if (g_memcard_state_size_step.error != 0) {
        g_save_menu_screen_size_step = SAVE_SCREEN_NO_SAVE_FILE;
        return;
    }
    if (g_memcard_state_size_step.card[0].result < MC_NEW_CARD) {
        g_save_menu_screen_size_step = SAVE_SCREEN_NO_CARD;
        return;
    }
    save = g_memcard_state_size_step.card[0].save_index;
    if (save == CARD_NO_SAVES) {
        if (g_memcard_state_size_step.card[0].free + g_memcard_state_size_step.card[0].used_blocks < CARD_SAVE_KB)
            g_save_menu_screen_size_step = SAVE_SCREEN_NO_SPACE;
        else
            g_save_menu_screen_size_step = SAVE_SCREEN_NO_SAVE_FILE;
        return;
    }
    if (save >= CARD_SLOT_NONE)
        g_save_menu_screen_size_step = SAVE_SCREEN_READY;
}

/* Save menu screen step: without a save file it asks whether to create one, once a menu is open. */
void save_menu_choose_screen_on_confirm(void)
{
    if (g_memcard_state_confirm_step.card[0].result != 0) {
        g_save_menu_screen_confirm_step = SAVE_SCREEN_NO_CARD;
        return;
    }
    if ((g_save_menu_flags_confirm_step & SAVE_FLAG_SAVE_PAGE) != 0)
        g_save_menu_screen_confirm_step = SAVE_SCREEN_ASK_CREATE;
}

/* Save menu screen step: the answer to "create a save file?". After a no the title menu asks once more. */
void save_menu_choose_screen_on_confirm_flags(void)
{
    if (g_memcard_state_confirm_flag_step.card[0].result != 0) {
        g_save_menu_screen_confirm_flag_step = SAVE_SCREEN_NO_CARD;
        return;
    }
    if ((g_save_menu_flags_confirm_flag_step & SAVE_FLAG_SAID_NO) != 0) {
        g_save_menu_flags_confirm_flag_step ^= SAVE_FLAG_SAID_NO;
        if (g_menu_panel_active != 0)
            g_save_menu_screen_confirm_flag_step = SAVE_SCREEN_ASK_NO_CREATE;
        else
            g_save_menu_screen_confirm_flag_step = SAVE_SCREEN_NO_SAVE_FILE;
        return;
    }
    if ((g_save_menu_flags_confirm_flag_step & SAVE_FLAG_SAID_CREATE) != 0) {
        g_save_menu_flags_confirm_flag_step ^= SAVE_FLAG_SAID_CREATE;
        g_save_menu_screen_confirm_flag_step = SAVE_SCREEN_START_CREATE;
    }
}
