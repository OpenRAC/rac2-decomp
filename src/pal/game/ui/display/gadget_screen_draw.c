#include "common.h"
#include "structs/vector.h"
#include "structs/ui_pal.h"
#include "globals/menu_item_table_first.h"


/* Draws the large menu screen parts when the menu is active. (PAL) */
void gadget_screen_draw_pal(UiGadgetScreen *menu)
{
    if (menu->enabled == 0)
        return;
    sprite_draw(&menu->back);
    sprite_draw(&menu->inner);
    sprite_draw(&menu->frame);
    sprite_draw(&menu->border);
    label_draw(&menu->title);
    gadget_screen_draw_page(menu);
    item_grid_build_descriptor_fourth_mode(menu);
    item_grid_build_descriptor_second_mode(menu);
    sprite_draw(&menu->cursor);
    label_draw(menu->group_titles);
    label_draw(&menu->hint);
    label_draw(&menu->group_titles[1]);
    label_draw(&menu->group_titles[2]);
    label_draw(&menu->group_titles[3]);
}


/* Initializes the large menu screen parts and returns the menu. (PAL) */
void *weapon_screen_construct_pal(UiWeaponScreen *menu)
{
    sprite_construct(&menu->back);
    sprite_construct(&menu->inner);
    sprite_construct(&menu->frame);
    sprite_construct(&menu->cursor);
    sprite_construct(&menu->border);
    sprite_construct(&menu->panel);
    bar_construct(&menu->experience);
    label_construct(&menu->name_label);
    label_construct(&menu->ammo_label);
    label_construct(&menu->hint_label);
    label_construct(&menu->first_mark);
    label_construct(&menu->second_mark);
    icon_construct(&menu->icon);
    sprite_construct(menu->extra_sprites);
    sprite_construct(&menu->extra_sprites[1]);
    sprite_construct(&menu->extra_sprites[2]);

    return menu;
}

extern float *widget_get_position(char *);
extern void widget_set_position(char *, float, float, float, float);

extern MenuItemTableFirst g_menu_item_table_first[];
extern u8 g_item_owned_flags[] __attribute__((section(".sdata")));
extern u8 g_weapon_mods_owned[] __attribute__((section(".sdata")));
extern Vec2i g_menu_grid_movie_label_offset;
extern void widget_set_visible(void *, int);
extern void widget_set_visible(void *, int);

/* Updates the two small labels of the selected grid entry from its seen flags and positions them from the menu origin. (PAL) */
void weapon_screen_update_marks_pal(UiWeaponScreen *menu)
{
    Vec2i label_offset;
    UiLabel *first_label;
    UiLabel *second_label;
    float x, y, x2, y2;
    u8 *item_flags;
    int flag_4;
    int item_id = g_menu_item_table_first[menu->column + menu->row * 4].item;

    if (g_item_owned_flags[item_id] == 0)
        return;
    first_label = &menu->first_mark;
    label_offset = g_menu_grid_movie_label_offset;
    item_flags = &g_weapon_mods_owned[item_id];
    second_label = &menu->second_mark;
    flag_4 = item_flags[0] & 4;
    widget_set_visible(first_label, (item_flags[0] & 1) | (flag_4 != 0));
    {
        int flag_16 = item_flags[0] & 0x10;
        widget_set_visible(second_label, flag_16 != 0);
    }
    x = menu->position[0] + widget_get_position(first_label)[0] + (float)label_offset.x;
    y = menu->position[1] + widget_get_position(first_label)[1] + (float)label_offset.y;
    widget_set_position(first_label, x, y, 0.0f, 0.0f);
    x2 = menu->position[0] + widget_get_position(second_label)[0] + (float)label_offset.x;
    y2 = menu->position[1] + widget_get_position(second_label)[1] + (float)label_offset.y;
    widget_set_position(second_label, x2, y2, 0.0f, 0.0f);
}
