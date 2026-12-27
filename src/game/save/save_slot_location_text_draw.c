#include "common.h"
#include "enums/text_id.h"
#include "structs/menu.h"
#include "structs/memcard.h"
#include "game/text.h"
#include "game/gameplay.h"

/* The save-info slots at g_memcard_state, as in FillSaveSlotInfo (memcard_get_data_size.c): the entries start at 0x30.
 * The other fields' roles are unknown. g_menu_text_id_table holds two ints per entry. */


extern MenuSystem g_menu_system;
extern int g_menu_text_id_table[];
extern int g_save_location_line_height __attribute__((sda));
extern void SetupGifPaging(long);

/* Menu line for the current slot: prints its name (and the follow-up line)
   while the menu is in its listing state. */
int save_slot_location_text_draw(int *box)
{
    char buf[64];
    int locationIndex;
    int extraText;
    int lineOffset;

    locationIndex = g_memcard_state.card[0].slots[((MenuList *)g_menu_system.current->focus)->selected].level % 0x1C;
    SetupGifPaging(0);
    if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_menu_system.card_idle_frames >= 11 && g_memcard_state.card[0].type == CARD_TYPE_PS2) {
        if (locationIndex == -1) {
            text_draw_centered_small(box[6], box[7] + g_save_location_line_height / 2, 0x80F0F0F0, GetLocalizedString(TEXT_EMPTY), -1);
        } else {
            extraText = g_menu_text_id_table[locationIndex * 2 + 1];
            lineOffset = 0;
            if (extraText < 0) lineOffset = g_save_location_line_height >> 1;
            text_draw_centered_small(box[6], box[7] + lineOffset, 0x80F0F0F0, text_format_location_name(buf, locationIndex), -1);
            if (extraText >= 0) {
                text_draw_centered_small(box[6], box[7] + g_save_location_line_height, 0x80F0F0F0, GetLocalizedString(g_menu_text_id_table[locationIndex * 2 + 1]), -1);
            }
        }
    }
    DoGifPaging();
    return 2;
}
