#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern f32 g_item_menu_first_offset_x __attribute__((sda));
extern f32 g_item_menu_second_offset_x __attribute__((sda));
extern f32 g_item_menu_third_offset_x __attribute__((sda));
extern f32 g_item_menu_fourth_offset_x __attribute__((sda));
extern f32 g_item_menu_list_offset_x __attribute__((sda));
extern f32 g_item_menu_first_offset_y;
extern f32 g_item_menu_second_offset_y;
extern f32 g_item_menu_third_offset_y;
extern f32 g_item_menu_fourth_offset_y;
extern f32 g_item_menu_list_offset_y;
extern void item_list_set_position(void *a0, f32 a1, f32 a2);
extern void item_list_screen_update_title_jp(void *a0);
extern void item_list_screen_update_empty_label_jp(void *a0);

/* Positions the menu's widgets and list, refreshes the title and empty label, and updates the list selection. */
int item_list_screen_update_jp(UiItemListScreen *self, int buttons)
{
    f32 *position;
    UiItemList *list = &self->list;

    position = self->position;
    widget_set_position(&self->back, g_item_menu_first_offset_x + position[0], g_item_menu_first_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    widget_set_position(&self->inner, g_item_menu_second_offset_x + position[0], g_item_menu_second_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    widget_set_position(&self->frame, g_item_menu_third_offset_x + position[0], g_item_menu_third_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    widget_set_position(&self->hint, g_item_menu_fourth_offset_x + position[0], g_item_menu_fourth_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    item_list_set_position(list, g_item_menu_list_offset_x + position[0], g_item_menu_list_offset_y + position[1]);
    item_list_screen_update_title_jp(self);
    item_list_screen_update_empty_label_jp(self);
    return self->unk_1A0 = item_list_update(list, buttons);
}
