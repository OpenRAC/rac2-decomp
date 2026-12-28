#include "common.h"
#include "enums/save_screen.h"
#include "structs/memcard.h"

extern MemoryCardState g_memcard_state_size_step;

extern int g_save_menu_screen_size_step;

/* Save menu screen step: when the search for saves is over, shows that there is no card, no save file or no space for one, or goes on when the saves are there. */
void save_menu_choose_screen_by_size_jp(void)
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
        if (g_memcard_state_size_step.card[0].free + g_memcard_state_size_step.card[0].used_blocks < 0x1DC)
            g_save_menu_screen_size_step = SAVE_SCREEN_NO_SPACE;
        else
            g_save_menu_screen_size_step = SAVE_SCREEN_NO_SAVE_FILE;
        return;
    }
    if (save >= CARD_SLOT_NONE)
        g_save_menu_screen_size_step = SAVE_SCREEN_READY;
}
