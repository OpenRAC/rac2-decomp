#include "common.h"
#include "game/text.h"
#include "game/save.h"
#include "structs/vendor.h"

extern VendorState g_level_vendor_state;
extern int g_menu_title_x __attribute__((sda));
extern int g_menu_title_y;

/* Shows one of two messages depending on whether the player has reached the limit for the selected item. */
void shop_draw_selected_item_limit_status_us2(void)
{
    VendorState *base = &g_level_vendor_state;
    int index;
    int limit;
    int r;

    if (base->buy_step == 0)
        return;
    index = base->selected;
    limit = base->rows.mods[index].price;
    r = save_count_items_above_baseline();
    if (r >= limit)
        text_draw_centered_medium(g_menu_title_x, g_menu_title_y, 0x80F0F0F0, GetLocalizedString(0x31B5), -1);
    else
        text_draw_centered_medium(g_menu_title_x, g_menu_title_y, 0x80F0F0F0, GetLocalizedString(0x31B4), -1);
}
