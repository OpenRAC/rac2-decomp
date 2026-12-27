#include "common.h"
/* moves_page_text_update_us2, the USA v2.00 copy of moves_page_text_update: the same C, without the store of -0x2BC
 * at 0x3C. */

extern s32 g_choice_slide_choice __attribute__((sda));
extern s32 g_choice_slide_values __attribute__((sda));
extern s8 g_menu_choice_number_source[];
extern s8 g_menu_choice_counter[];

/* Starts a choice slide: remembers the current choice, copies its value into the menu and advances the counter. (USA v2.00) */
s32 moves_page_text_update_us2(s32 display) {
    s32 choice_number;
    s32 byte_offset;

    choice_number = *(s32 *)g_menu_choice_number_source;
    if (g_choice_slide_choice != choice_number) {
        g_choice_slide_choice = choice_number;
    }
    byte_offset = choice_number * 4;
    (*(s32 *)((s8 *)display + 0x34)) = *(s32 *)((s8 *)&g_choice_slide_values + byte_offset);
    *(s32 *)g_menu_choice_counter = choice_number + 1;
    return 0;
}
