#include "common.h"
#include "structs/memcard.h"

/* The save-info slots at D_001393E0, as in func_0029B0B0 (0029AE78.c): the entries start at 0x30.
 * The other fields' roles are unknown. D_00258D70 holds two ints per entry. */


extern MemoryCardState g_memcard_state;
extern char g_pause_menu_state[];
extern int g_menu_text_id_table[];
extern int g_save_location_line_height __attribute__((sda));
extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern char *GetLocalizedString(int);
extern char *text_format_location_name(char *, int);
extern int text_draw_centered_small(int, int, unsigned long, char *, int);

/* Menu line for the current slot: prints its name (and the follow-up line)
   while the menu is in its listing state. */
int save_slot_location_text_draw(int *box)
{
    char buf[64];
    char *menuRoot = g_pause_menu_state;
    MemoryCardState *saveInfo = &g_memcard_state;
    int locationIndex;
    int extraText;
    int lineOffset;

    locationIndex = saveInfo->card[0].slots[*(int *)(*(char **)(*(char **)(menuRoot + 0x14) + 0xE8) + 0x40)].level % 0x1C;
    SetupGifPaging(0);
    if (saveInfo->state < CARD_FORMAT && saveInfo->job < 0 && *(int *)(menuRoot + 0x164) >= 11 && saveInfo->card[0].type == CARD_TYPE_PS2) {
        if (locationIndex == -1) {
            text_draw_centered_small(box[6], box[7] + g_save_location_line_height / 2, 0x80F0F0F0, GetLocalizedString(0x2F14), -1);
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
