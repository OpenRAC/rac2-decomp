#include "common.h"
#include "game/text.h"
#include "game/save.h"
#include "structs/vendor.h"

extern VendorState g_level_vendor_state;

extern int g_menu_title_x __attribute__((sda));

extern int g_menu_title_y;

/* Shows one of two messages depending on whether the player has reached the limit for the selected item. */
void DrawSelectedItemLimitStatus(void)
{
    VendorState *base = &g_level_vendor_state;
    int index;
    int limit;
    int currentAmount;

    if (base->buy_step == 0)
        return;
    index = base->selected;
    limit = base->rows.mods[index].price;
    currentAmount = save_count_items_above_baseline();
    if (currentAmount >= limit)
        text_draw_centered_medium(g_menu_title_x, g_menu_title_y, 0x80F0F0F0, GetLocalizedString(0x1129), -1);
    else
        text_draw_centered_medium(g_menu_title_x, g_menu_title_y, 0x80F0F0F0, GetLocalizedString(0x1128), -1);
}
