#include "common.h"
#include "structs/ui_pal.h"

extern int item_list_get_count(u8 *);
extern void widget_set_visible(u8 *, int);
extern void widget_set_position(void *, float, float, float, float);
extern float g_menu_empty_label_y_offset;
extern float g_menu_empty_label_x_offset __attribute__((sda));

/* Hides the menu's label when its list is empty, otherwise places it next to the menu. */
void item_list_screen_update_empty_label_pal(UiItemListScreen *menu) {
    if (item_list_get_count(&menu->list) == 0) {
        widget_set_visible(&menu->text_label, 0);
    } else {
        int *position = (int *)menu->position;
        widget_set_position(&menu->text_label, g_menu_empty_label_x_offset + *(float *)position,
                      g_menu_empty_label_y_offset + *(float *)((u8 *)position + 4), 0.0f, 0.0f);
    }
}
