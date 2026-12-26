#include "common.h"
#include "structs/memcard.h"


extern MemoryCardState g_memcard_state;
extern int g_save_menu_screen;

/* When mode at data offset 0x15C equals 2 and the signed selection at offset 0x164 is negative, write selection 7, clear the word at offset 0x168 and write absolute state value 11. */
/* When the memory card is idle with no request waiting, chooses entry 7 and moves the save menu to screen 11. */
void save_menu_select_entry_a(void)
{
    if (g_memcard_state.state == CARD_IDLE &&
        g_memcard_state.job < 0) {
        g_memcard_state.job = CARD_LOOK_FOR_SAVES;
        g_memcard_state.job_card = 0;
        g_save_menu_screen = 11;
    }
}
