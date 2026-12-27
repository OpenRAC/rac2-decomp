#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/particles.h"

/* Draws the large menu screen: its parts and three item grid pages, when it is active (USA v2.00 copy). */
void gadget_screen_draw_us2(UiGadgetScreen *menu)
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

/* Constructs the parts of the large menu screen (USA v2.00 copy). */
char *weapon_screen_construct_us2(UiWeaponScreen *menu)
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
    label_construct(&menu->description_label);
    icon_construct(&menu->icon);
    sprite_construct(menu->extra_sprites);
    sprite_construct(&menu->extra_sprites[1]);
    sprite_construct(&menu->extra_sprites[2]);
    return menu;
}
