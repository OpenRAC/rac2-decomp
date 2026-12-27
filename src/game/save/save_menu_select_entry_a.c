#include "common.h"
#include "enums/save_screen.h"
#include "structs/memcard.h"


extern int g_save_menu_screen;

/* Asks the memory card code to look for saves, when it has nothing to do. */
void save_menu_look_for_saves(void)
{
    if (g_memcard_state.state == CARD_IDLE &&
        g_memcard_state.job < 0) {
        g_memcard_state.job = CARD_LOOK_FOR_SAVES;
        g_memcard_state.job_card = 0;
        g_save_menu_screen = SAVE_SCREEN_CHECKS;
    }
}
