#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/particles.h"
#include "game/text.h"

extern void label_draw_jp(struct UiLabel *label);

/* Draws the grid menu: its parts, the four mode pages and the labels, when it is active. */
void item_screen_draw_jp(UiItemScreen *menu)
{
    if (menu->enabled != 0) {
        UiLabel *titleLabel = &menu->title;

        sprite_draw(&menu->back);
        sprite_draw(&menu->inner);
        sprite_draw(&menu->frame);
        sprite_draw(&menu->border);
        label_draw_jp(titleLabel);
        label_draw_jp(&menu->hint);
        label_draw_jp(titleLabel);
        widget_set_visible(&menu->name_label, 0);
        item_grid_draw_first_mode_jp(menu);
        item_grid_draw_second_mode_jp(menu);
        item_grid_draw_third_mode_jp(menu);
        item_grid_draw_fourth_mode_jp(menu);
        item_screen_update_labels_jp(menu);
        sprite_draw(&menu->cursor_frame);
    }
}

extern void widget_set_visible(void *, int);
