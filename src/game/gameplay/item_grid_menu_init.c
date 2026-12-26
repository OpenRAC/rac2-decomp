#include "names.h"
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
#include "common.h"
#include "structs/ui.h"

extern char *GetLocalizedString();
extern int *widget_get_colors();
extern void widget_set_scale(s32, f32, f32, f32, f32);
extern void sprite_init();
extern void sprite_set_image();
extern void bar_init();
extern void bar_set_fill_colors();
extern void bar_set_other_colors();
extern void icon_init();
extern void label_init();
extern void label_set_alignment();
extern void label_set_text();
extern void bar_set_max();
extern void bar_set_value();
extern void bar_set_unk_38();
extern void bar_set_height();
extern void bar_set_back_color();
extern void *ui_use_cell();
extern void *pool_alloc_cell();
extern s32 weapon_screen_update();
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
extern s8 g_item_grid_widget_defaults_a[];
extern s8 g_item_grid_widget_defaults_b[];

/* Sets up the item grid menu: creates all its texts, icons and bars, gives them colors and places them in the grid. */
void weapon_screen_init(UiWeaponScreen *menu, UiPool *context) {
    UiSprite *widget4C;
    UiSprite *widget130;
    UiSprite *widget98;
    UiSprite *widget400;
    UiSprite *widget44C;
    UiSprite *widget_e4;
    UiSprite *widget17C;
    UiIcon *icon_widget;
    UiLabel *text210;
    UiLabel *text258;
    UiLabel *text2A0;
    UiLabel *text2E8;
    UiLabel *text330;
    s32 *color_slot;
    s32 *color_slot2;
    UiBar *bar_widget;
    UiSprite *backdrop_widget;
    s32 position_data;

    ((s32)menu->pool) = context;
    if (context != 0) {
        position_data = ui_use_cell(0x10, pool_alloc_cell(context));
        ((s32)menu->position) = position_data;
        (*(s32 *)((s8 *)(position_data) + (4))) = 0;
        (*(s32 *)((s8 *)(position_data) + (8))) = 0;
        (*(s32 *)((s8 *)(position_data) + (0xC))) = 0;
        (*(s32 *)((s8 *)(position_data) + (0))) = 0;
    }
    (menu->enabled) = 1;
    (*(f32 *)((s8 *)(((s32)menu->position)) + (0))) = 250.0f;
    widget4C = &menu->inner;
    bar_widget = &menu->experience;
    widget130 = &menu->border;
    widget98 = &menu->frame;
    (*(f32 *)((s8 *)(((s32)menu->position)) + (4))) = 207.0f;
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
    bar_set_max(bar_widget, 0x64);
    bar_set_value(bar_widget, 0);
    bar_set_fill_colors(bar_widget, 0x6049C1FF, 0x60001EFF);
    bar_set_other_colors(bar_widget, 0x50F0C070, 0x50F0C070);
    icon_widget = &menu->icon;
    bar_set_back_color(bar_widget, 0x80000000);
    bar_set_unk_38(bar_widget, 0);
    backdrop_widget = menu->extra_sprites;
    sprite_init(widget_e4, g_menu_frame_desc, context);
    text210 = &menu->name_label;
    sprite_init(widget17C, g_item_grid_array_init_b, context);
    text2A0 = &menu->hint_label;
    text258 = &menu->ammo_label;
    color_slot = widget_get_colors(&menu->back);
    text2E8 = &menu->first_mark;
    *color_slot = 0x60442D00;
    color_slot2 = widget_get_colors(widget4C);
    text330 = &menu->second_mark;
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
    (menu->column) = 0;
    (menu->row) = 0;
    icon_init(icon_widget, g_menu_icon_desc, context);
    *(s32 *)widget_get_colors(icon_widget) = 0x60F0F0B0;
    widget_set_scale(icon_widget, 32.0f, 32.0f, 0.0f, 0.0f);
    sprite_init(backdrop_widget, g_menu_backdrop_desc, context);
    *(s32 *)widget_get_colors(backdrop_widget) = 0x60241700;
    sprite_set_image(backdrop_widget, g_ui->images, 0x29);
    widget_set_scale(backdrop_widget, 1.0f, 1.0f, 0.0f, 0.0f);
    label_init(text210, g_menu_hud_label_desc, context);
    label_init(text258, g_menu_hud_label_desc, context);
    label_set_alignment(text258, 1);
    label_init(text2A0, g_menu_hud_label_desc, context);
    label_set_alignment(text2A0, 1);
    label_init(text2E8, g_item_grid_widget_defaults_a, context);
    label_set_alignment(text2E8, 1);
    label_init(text330, g_item_grid_widget_defaults_b, context);
    label_set_alignment(text330, 1);
    *(s32 *)widget_get_colors(text210) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(text258) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(text2A0) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(text2E8) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(text330) = 0x80F0F0F0;
    label_set_text(text210, GetLocalizedString(0x2D51));
    label_set_text(text258, menu->ammo_text);
    label_set_text(text2A0, menu->name);
    weapon_screen_update(menu, 0);
}
