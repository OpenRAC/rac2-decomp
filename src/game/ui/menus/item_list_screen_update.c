#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/hero.h"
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

/* Moves every part of the item menu to its place, refreshes the labels and updates the list. */
int item_list_screen_update(UiItemListScreen *self, int buttons)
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
    item_list_set_position_l00(g_item_menu_list_offset_x + position[0], g_item_menu_list_offset_y + position[1], list);
    item_list_screen_update_title(self);
    item_list_screen_update_empty_label(self);
    return self->unk_1A0 = item_list_update(list, buttons);
}

/* Draws the item menu: its frame, list, and the description of the selected item. */
void item_list_screen_draw(UiItemListScreen *self)
{
    int itemId;
    char *itemRecord;

    if (self->enabled != 0) {
        sprite_draw(&self->back);
        sprite_draw(&self->inner);
        sprite_draw(&self->frame);
        label_draw(&self->title_label);
        item_list_draw(&self->list);
        itemId = item_list_get_selected(&self->list);
        itemRecord = (char *)&g_weapon_table[g_item_slot_to_record[itemId]].is_weapon;
        label_set_text(&self->text_label, GetLocalizedString(*(int *)(itemRecord + 8)));
        label_draw(&self->text_label);
        label_draw(&self->hint);
    }
}
