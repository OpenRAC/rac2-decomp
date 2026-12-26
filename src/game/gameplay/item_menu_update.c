#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"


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

extern void func_00335E38_2(void *a0, f32 a1, f32 a2, f32 a3, f32 a4);

extern void stub_store_two_floats(void *a0, f32 a1, f32 a2);

extern void item_list_screen_update_title(void *a0);

extern void item_list_screen_update_empty_label(void *a0);

extern int item_list_update(void *a0, int a1);

/* Moves every part of the item menu to its place, refreshes the labels and updates the list. */
int item_list_screen_update(UiItemListScreen *self, int buttons)
{
    f32 *position;
    UiItemList *list = &self->list;

    position = self->position;
    func_00335E38_2(&self->back, g_item_menu_first_offset_x + position[0], g_item_menu_first_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    func_00335E38_2(&self->inner, g_item_menu_second_offset_x + position[0], g_item_menu_second_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    func_00335E38_2(&self->frame, g_item_menu_third_offset_x + position[0], g_item_menu_third_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    func_00335E38_2(&self->hint, g_item_menu_fourth_offset_x + position[0], g_item_menu_fourth_offset_y + position[1], 0.0f, 0.0f);
    position = self->position;
    stub_store_two_floats(list, g_item_menu_list_offset_x + position[0], g_item_menu_list_offset_y + position[1]);
    item_list_screen_update_title(self);
    item_list_screen_update_empty_label(self);
    return self->unk_1A0 = item_list_update(list, buttons);
}


extern void sprite_draw(void *a0);
extern void label_draw(void *a0);
extern void item_list_draw(void *a0);
extern int item_list_get_selected(void *a0);
extern char *GetLocalizedString(int);
extern void label_set_text(void *a0, int a1);
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];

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
