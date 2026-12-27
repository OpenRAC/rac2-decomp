#include "common.h"
#include "enums/text_id.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/render.h"

typedef struct { short reserved00, key; int value; } MenuMessage;
extern UiState *g_ui[] __attribute__((sda));
extern int g_popup_text_offset_x __attribute__((sda));
extern int g_popup_text_offset_y;
extern int g_popup_box_x __attribute__((sda));
extern int g_popup_box_y;
extern int g_popup_right_text_offset_x __attribute__((sda));
extern int g_popup_right_text_offset_y;
extern float g_menu_alpha_scale;
extern void SetupGifPaging(long);

/* Draws a small pop-up menu box with three layered title images and two lines of text with button hints. */
int moves_page_draw(void)
{
    SetupGifPaging(0);
    if (g_ui[0] != 0) {
        gfx_draw_scaled_object(image_table_find(g_ui[0]->images, 0x96), (float)g_popup_box_x, (float)g_popup_box_y, 0x60442D00, g_menu_alpha_scale, 0.0f);
        gfx_draw_scaled_object(image_table_find(g_ui[0]->images, 0x97), (float)g_popup_box_x, (float)g_popup_box_y, 0x60241700, g_menu_alpha_scale, 0.0f);
        gfx_draw_scaled_object(image_table_find(g_ui[0]->images, 0x98), (float)g_popup_box_x, (float)g_popup_box_y, 0x55F0C070, g_menu_alpha_scale, 0.0f);
        text_draw_centered_small(g_popup_box_x + g_popup_text_offset_x, g_popup_box_y + g_popup_text_offset_y, 0x80F0F0F0,
                      GetLocalizedString(TEXT_MOVES), -1);
        text_draw_right_aligned_small(g_popup_box_x + g_popup_right_text_offset_x, g_popup_box_y + g_popup_right_text_offset_y, 0x80F0F0F0,
                      GetLocalizedString(TEXT_EXIT), -1);
    }
    DoGifPaging();
    return 0;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} OptionsPageUpdateData;

/* Handles input for a pop-up menu: leaves at once if the game is in a special state, otherwise reports cancel or accept and sends the preview message. */
int options_page_update(void)
{
    MenuMessage message;
    int result = 0;
    PadState *state;
    int flags;
    if (menu_get_counter() == 2 && menu_get_mode() == 9) {
        menu_clear_counter();
        level_leave_for(-1, 0);
        return 1;
    }
    menu_clear_counter();
    state = &g_pad_state;
    flags = state->pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else {
        ui_update_tab_screen_2(flags);
        if (((int)state->pressed_unmasked & 0x40) && g_ui[0] != 0) {
            OptionsPageUpdateData *data = tab_screen_get_selected_entry(&g_ui[0]->tab_screen);
            message.key = data->unk_08;
            message.value = data->unk_0C;
            menu_start_action(&message);
        }
    }
    return result;
}
