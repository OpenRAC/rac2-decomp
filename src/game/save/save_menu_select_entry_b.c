#include "include_asm.h"
#include "names.h"

/* Measured partial layout; original type and game roles are unknown. */
typedef struct LeafSelect9State15Layout {
    unsigned char unknown_00[0x15c];
    int mode_15c;
    int unknown_160;
    int selected_164;
    int value_168;
} LeafSelect9State15Layout;

extern LeafSelect9State15Layout g_memcard_state_entry_select;
extern int g_save_menu_screen_entry_select;

/* When mode at data offset 0x15C equals 2 and the signed selection at offset 0x164 is negative, write selection 9, clear the word at offset 0x168 and write absolute state value 15. */
/* When the memory card is idle with no request waiting, chooses entry 9 and moves the save menu to screen 15. */
void save_menu_select_entry_b(void)
{
    if (g_memcard_state_entry_select.mode_15c == 2 &&
        g_memcard_state_entry_select.selected_164 < 0) {
        g_memcard_state_entry_select.selected_164 = 9;
        g_memcard_state_entry_select.value_168 = 0;
        g_save_menu_screen_entry_select = 15;
    }
}

extern int g_save_menu_flags __attribute__((sda));
extern int g_save_menu_flags_word[] __attribute__((sda));

/* When the memory card is idle, moves the save menu to screen 18 if an error is waiting, or otherwise resets the choice and moves to screen 22. */
void save_menu_choose_screen_on_pending_error(void)
{
    if (g_memcard_state_entry_select.mode_15c == 2 && g_memcard_state_entry_select.selected_164 < 0) {
        if (*(int *)((char *)&g_memcard_state_entry_select + 0x16C) != 0) {
            g_save_menu_screen_entry_select = 18;
            g_save_menu_flags = g_save_menu_flags_word[0] | 0x40;
        } else {
            g_memcard_state_entry_select.selected_164 = 7;
            *(int *)((char *)&g_memcard_state_entry_select + 0x148) = 0;
            *(short *)((char *)&g_memcard_state_entry_select + 0x18) = 0;
            g_memcard_state_entry_select.value_168 = 0;
            g_save_menu_screen_entry_select = 22;
        }
    }
}
