#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/memcard.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern int g_menu_panel_active;
extern UiState *g_ui __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
} SaveSlotListEnterObject;

/* Prepares a menu page when it opens and clears its two image slots. */
int save_slot_list_enter_us2(SaveSlotListEnterObject *object)
{
    menu_stream_chunk_table_init(1);
    object->unk_48 = menu_stream_chunk_claim_free(0);
    object->unk_4C = 0;
    menu_clear_block_fields();
    menu_clear_counter();
    if (g_menu_panel_active != 0 && g_ui != 0)
        popup_set_flag_on(&g_ui->popup);
    return 0;
}

extern MenuSystem g_menu_system;
extern int g_menu_text_id_table[];
extern int g_save_location_line_height __attribute__((sda));
extern void SetupGifPaging(long);

/* Menu line for the current slot: prints its name (and the follow-up line)
   while the menu is in its listing state. */
int save_slot_location_text_draw_us2(int *box)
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
