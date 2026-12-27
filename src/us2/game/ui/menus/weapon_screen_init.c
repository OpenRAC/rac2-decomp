#include "common.h"
#include "enums/text_id_us2.h"
#include "game/ui.h"
#include "game/particles.h"

/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
/* weapon_screen_init_us2, the USA v2.00 copy of weapon_screen_init: the same C for a smaller object. */
#include "structs/ui_us2.h"

extern char *GetLocalizedString();
extern void label_init_us2();
extern void menu_set_word_40_us2();
extern void bar_set_value();
extern void bar_set_unk_38();
extern void bar_set_height();
extern void bar_set_back_color();
extern void *pool_alloc_cell();
extern s32 weapon_screen_update_us2();
extern UiState *g_ui;
extern s8 g_item_grid_array_init_b[];
extern s8 g_menu_frame_desc[];
extern s8 g_menu_backdrop_desc[];
extern s8 g_menu_icon_desc[];
extern s8 g_menu_widget_desc_second[];
extern s8 g_menu_widget_desc_first[];
extern s8 g_menu_panel_desc[];
extern s8 g_menu_widget_desc_fourth[];
extern s8 g_menu_extra_widget_desc[];
extern s8 g_item_grid_array_init_a[];
extern s8 g_menu_bar_desc[];
extern s8 g_menu_hud_label_desc[];

/* Builds the item grid menu: allocates its position, creates its widgets, the ammo bar and the icon, and
   places the first cell (USA v2.00 copy, a smaller object). */
void weapon_screen_init_us2(UiWeaponScreen *menu, UiPool *context) {
    UiSprite *widget4C;
    UiSprite *widget130;
    UiSprite *widget98;
    UiSprite *widget400;
    UiSprite *widget44C;
    UiSprite *widget_e4;
    UiSprite *widget17C;
    UiLabel *label_2c0;
    s32 *color_slot;
    s32 *color_slot2;
    UiBar *bar_widget;
    UiSprite *backdrop_widget;
    UiPool *position_data;

    ((s32)menu->pool) = context;
    if (context != 0) {
        position_data = ui_use_cell(0x10, pool_alloc_cell(context));
        ((s32)menu->position) = position_data;
        (*(s32 *)((s8 *)&position_data->capacity)) = 0;
        (*(s32 *)((s8 *)&position_data->cell_size)) = 0;
        (*(s32 *)((s8 *)&position_data->used)) = 0;
        (*(s32 *)((s8 *)&position_data->memory)) = 0;
    }
    menu->enabled = 1;
    (*(f32 *)((s8 *)(((s32)menu->position)) + 0)) = 250.0f;
    widget4C = &menu->inner;
    bar_widget = &menu->experience;
    widget130 = &menu->border;
    widget98 = &menu->frame;
    (*(f32 *)((s8 *)(((s32)menu->position)) + 4)) = 207.0f;
    widget400 = &menu->extra_sprites[1];
    sprite_init(&menu->back, g_menu_widget_desc_first, context);
    widget44C = &menu->extra_sprites[2];
    sprite_init(widget4C, g_menu_widget_desc_second, context);
    sprite_init(widget130, g_menu_panel_desc, context);
    widget_e4 = &menu->cursor;
    sprite_init(widget98, g_menu_widget_desc_fourth, context);
    widget17C = &menu->panel;
    sprite_init(widget400, g_menu_extra_widget_desc, context);
    sprite_init(widget44C, g_item_grid_array_init_a, context);
    bar_init(bar_widget, 0x20, 0, g_menu_bar_desc, context);
    bar_set_height(bar_widget, 5);
    menu_set_word_40_us2(bar_widget, 0x64);
    bar_set_value(bar_widget, 0);
    bar_set_fill_colors(bar_widget, 0x6049C1FF, 0x60001EFF);
    bar_set_other_colors(bar_widget, 0x50F0C070, 0x50F0C070);
    bar_set_back_color(bar_widget, 0x80000000);
    bar_set_unk_38(bar_widget, 0);
    backdrop_widget = menu->extra_sprites;
    sprite_init(widget_e4, g_menu_frame_desc, context);
    sprite_init(widget17C, g_item_grid_array_init_b, context);
    color_slot = widget_get_colors(&menu->back);
    label_2c0 = &menu->description_label;
    *color_slot = 0x60442D00;
    color_slot2 = widget_get_colors(widget4C);
    *color_slot2 = 0x55F0C070;
    *(s32 *)widget_get_colors(widget130) = 0x80FFDE8D;
    *(s32 *)widget_get_colors(widget98) = 0x55F0C070;
    *(s32 *)widget_get_colors(widget_e4) = 0x80FFDE8D;
    *(s32 *)widget_get_colors(widget17C) = 0x60241700;
    *(s32 *)widget_get_colors(widget400) = 0x60442D00;
    *(s32 *)widget_get_colors(widget44C) = 0x55F0C070;
    sprite_set_image(&menu->back, g_ui->images, 0x21);
    sprite_set_image(widget4C, g_ui->images, 0x22);
    sprite_set_image(widget130, g_ui->images, 0x28);
    sprite_set_image(widget98, g_ui->images, 0x23);
    sprite_set_image(widget_e4, g_ui->images, 0x27);
    sprite_set_image(widget17C, g_ui->images, 0x2A);
    sprite_set_image(widget400, g_ui->images, 0x2C);
    sprite_set_image(widget44C, g_ui->images, 0x2B);
    menu->column = 0;
    menu->row = 0;
    icon_init(&menu->icon, g_menu_icon_desc, context);
    *(s32 *)widget_get_colors(&menu->icon) = 0x60F0F0B0;
    widget_set_scale(&menu->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    sprite_init(backdrop_widget, g_menu_backdrop_desc, context);
    *(s32 *)widget_get_colors(backdrop_widget) = 0x60241700;
    sprite_set_image(backdrop_widget, g_ui->images, 0x29);
    widget_set_scale(backdrop_widget, 1.0f, 1.0f, 0.0f, 0.0f);
    label_init_us2(&menu->name_label, g_menu_hud_label_desc, context);
    label_init_us2(&menu->ammo_label, g_menu_hud_label_desc, context);
    label_set_alignment(&menu->ammo_label, 1);
    label_init_us2(label_2c0, g_menu_hud_label_desc, context);
    label_set_alignment(label_2c0, 1);
    label_2c0->fits = 1;
    label_2c0->max_width = 200;
    *(s32 *)widget_get_colors(&menu->name_label) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(&menu->ammo_label) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(label_2c0) = 0x80F0F0F0;
    label_set_text(&menu->name_label, GetLocalizedString(TEXT_WEAPONS));
    label_set_text(&menu->ammo_label, menu->ammo_text);
    label_set_text(label_2c0, menu->description);
    weapon_screen_update_us2(menu, 0);
}
