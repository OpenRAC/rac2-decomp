#include "common.h"
#include "enums/text_id_kr.h"
#include "game/text.h"
#include "game/save.h"
#include "structs/vendor.h"

extern int text_draw_centered_small_l00_kr(int, int y, u64 style, void *text, int length);

extern VendorState g_vendor_menu_state_l00;
extern int g_menu_title_x __attribute__((sda));
extern int g_menu_title_y;

/* Shows one of two messages depending on whether the player has reached the limit for the selected item. */
void shop_draw_selected_item_limit_status_kr(void)
{
    int index;
    int limit;
    int currentAmount;

    if (g_vendor_menu_state_l00.buy_step == 0)
        return;
    index = g_vendor_menu_state_l00.selected;
    limit = g_vendor_menu_state_l00.rows.mods[index].price;
    currentAmount = count_free_platinum_bolts();
    if (currentAmount >= limit)
        text_draw_centered_small_l00_kr(g_menu_title_x, g_menu_title_y, 0x80F0F0F0, GetLocalizedString(TEXT_PURCHASE), -1);
    else
        text_draw_centered_small_l00_kr(g_menu_title_x, g_menu_title_y, 0x80F0F0F0, GetLocalizedString(TEXT_YOU_CANT_AFFORD_IT), -1);
}
