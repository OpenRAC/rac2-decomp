#include "common.h"
#include "structs/ui_us2.h"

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
extern void widget_set_position(void *a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern void item_list_set_position(void *a0, f32 a1, f32 a2);
extern void item_list_screen_update_title_us2(void *a0);
extern void item_list_screen_update_empty_label_us2(void *a0);
extern int item_list_update(void *a0, int a1);

/* Positions the menu's widgets and list, refreshes the title and empty label, and updates the list selection (USA v2.00 item_list_screen_update). */
void item_list_screen_update_us2(UiItemListScreen *self, int buttons)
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
    item_list_screen_update_title_us2(self);
    item_list_screen_update_empty_label_us2(self);
    self->unk_1A0 = item_list_update(list, buttons);
}
