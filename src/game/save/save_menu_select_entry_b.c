#include "common.h"
#include "enums/save_screen.h"
#include "structs/memcard.h"

extern MemoryCardState g_memcard_state_entry_select;
extern int g_save_menu_screen_entry_select;

/* When mode at data offset 0x15C equals 2 and the signed selection at offset 0x164 is negative, write selection 9, clear the word at offset 0x168 and write absolute state value 15. */
/* Save menu screen step: when the card is idle, creates the save file. */
void save_menu_select_entry_b(void)
{
    if (g_memcard_state_entry_select.state == CARD_IDLE &&
        g_memcard_state_entry_select.job < 0) {
        g_memcard_state_entry_select.job = CARD_CREATE_SAVE;
        g_memcard_state_entry_select.job_card = 0;
        g_save_menu_screen_entry_select = SAVE_SCREEN_CREATES;
    }
}

extern int g_save_menu_flags __attribute__((sda));
extern int g_save_menu_flags_word[] __attribute__((sda));

/* Save menu screen step: when the save file is made, chooses its first save and reads the saves again, or says that it failed. */
void save_menu_choose_screen_on_pending_error(void)
{
    if (g_memcard_state_entry_select.state == CARD_IDLE && g_memcard_state_entry_select.job < 0) {
        if ((&g_memcard_state_entry_select)->error != 0) {
            g_save_menu_screen_entry_select = SAVE_SCREEN_CREATE_FAILED;
            g_save_menu_flags = g_save_menu_flags_word[0] | SAVE_FLAG_ERROR_SHOWN;
        } else {
            g_memcard_state_entry_select.job = CARD_LOOK_FOR_SAVES;
            (&g_memcard_state_entry_select)->chosen_card = 0;
            (&g_memcard_state_entry_select)->card[0].save_index = 0;
            g_memcard_state_entry_select.job_card = 0;
            g_save_menu_screen_entry_select = SAVE_SCREEN_CREATED;
        }
    }
}
