#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern float g_menu_empty_label_y_offset;
extern float g_menu_empty_label_x_offset __attribute__((sda));

/* Hides the empty-list label when the list has entries, otherwise places it next to the menu. */
void item_list_screen_update_empty_label_jp(UiItemListScreen *menu) {
    if (item_list_get_count(&menu->list) == 0) {
        widget_set_visible(&menu->text_label, 0);
    } else {
        UiItemList *position = (UiItemList *)((int *)menu->position);
        widget_set_position(&menu->text_label, g_menu_empty_label_x_offset + *(float *)&position->position,
                      g_menu_empty_label_y_offset + position->icon_size, 0.0f, 0.0f);
    }
}
