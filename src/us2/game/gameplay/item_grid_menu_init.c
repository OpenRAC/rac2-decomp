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
/* func_US2_00347680, the USA v2.00 copy of func_00346710: the same C for a smaller object. */
#include "common.h"
#include "structs/ui_us2.h"

extern char *GetLocalizedString();
extern int *widget_get_colors();
extern void widget_set_scale(s32, f32, f32, f32, f32);
extern void sprite_init();
extern void sprite_set_image();
extern void bar_init();
extern void bar_set_fill_colors();
extern void bar_set_other_colors();
extern void icon_init();
extern void label_init_us2();
extern void label_set_alignment();
extern void label_set_text();
extern void menu_set_word_40_us2();
extern void bar_set_value();
extern void bar_set_unk_38();
extern void bar_set_height();
extern void bar_set_back_color();
extern void *ui_use_cell();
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
void weapon_screen_init_us2(UiWeaponScreen *menu, UiPool *parent) {
    UiSprite *part_4c;
    UiSprite *part_130;
    UiSprite *part_98;
    UiSprite *part_3a0;
    UiSprite *part_3ec;
    UiSprite *part_e4;
    UiSprite *part_17c;
    UiLabel *label_2c0;
    s32 *color_ptr;
    s32 *color_ptr_2;
    UiBar *bar;
    UiSprite *backdrop;
    s32 position;

    ((s32)menu->pool) = parent;
    if (parent != 0) {
        position = ui_use_cell(0x10, pool_alloc_cell(parent));
        ((s32)menu->position) = position;
        (*(s32 *)((s8 *)(position) + (4))) = 0;
        (*(s32 *)((s8 *)(position) + (8))) = 0;
        (*(s32 *)((s8 *)(position) + (0xC))) = 0;
        (*(s32 *)((s8 *)(position) + (0))) = 0;
    }
    (menu->enabled) = 1;
    (*(f32 *)((s8 *)(((s32)menu->position)) + (0))) = 250.0f;
    part_4c = &menu->inner;
    bar = &menu->experience;
    part_130 = &menu->border;
    part_98 = &menu->frame;
    (*(f32 *)((s8 *)(((s32)menu->position)) + (4))) = 207.0f;
    part_3a0 = &menu->extra_sprites[1];
    sprite_init(&menu->back, g_menu_widget_desc_first, parent);
    part_3ec = &menu->extra_sprites[2];
    sprite_init(part_4c, g_menu_widget_desc_second, parent);
    sprite_init(part_130, g_menu_panel_desc, parent);
    part_e4 = &menu->cursor;
    sprite_init(part_98, g_menu_widget_desc_fourth, parent);
    part_17c = &menu->panel;
    sprite_init(part_3a0, g_menu_extra_widget_desc, parent);
    sprite_init(part_3ec, g_item_grid_array_init_a, parent);
    bar_init(bar, 0x20, 0, g_menu_bar_desc, parent);
    bar_set_height(bar, 5);
    menu_set_word_40_us2(bar, 0x64);
    bar_set_value(bar, 0);
    bar_set_fill_colors(bar, 0x6049C1FF, 0x60001EFF);
    bar_set_other_colors(bar, 0x50F0C070, 0x50F0C070);
    bar_set_back_color(bar, 0x80000000);
    bar_set_unk_38(bar, 0);
    backdrop = menu->extra_sprites;
    sprite_init(part_e4, g_menu_frame_desc, parent);
    sprite_init(part_17c, g_item_grid_array_init_b, parent);
    color_ptr = widget_get_colors(&menu->back);
    label_2c0 = &menu->description_label;
    *color_ptr = 0x60442D00;
    color_ptr_2 = widget_get_colors(part_4c);
    *color_ptr_2 = 0x55F0C070;
    *(s32 *)widget_get_colors(part_130) = 0x80FFDE8D;
    *(s32 *)widget_get_colors(part_98) = 0x55F0C070;
    *(s32 *)widget_get_colors(part_e4) = 0x80FFDE8D;
    *(s32 *)widget_get_colors(part_17c) = 0x60241700;
    *(s32 *)widget_get_colors(part_3a0) = 0x60442D00;
    *(s32 *)widget_get_colors(part_3ec) = 0x55F0C070;
    sprite_set_image(&menu->back, g_ui->images, 0x21);
    sprite_set_image(part_4c, g_ui->images, 0x22);
    sprite_set_image(part_130, g_ui->images, 0x28);
    sprite_set_image(part_98, g_ui->images, 0x23);
    sprite_set_image(part_e4, g_ui->images, 0x27);
    sprite_set_image(part_17c, g_ui->images, 0x2A);
    sprite_set_image(part_3a0, g_ui->images, 0x2C);
    sprite_set_image(part_3ec, g_ui->images, 0x2B);
    (menu->column) = 0;
    (menu->row) = 0;
    icon_init(&menu->icon, g_menu_icon_desc, parent);
    *(s32 *)widget_get_colors(&menu->icon) = 0x60F0F0B0;
    widget_set_scale(&menu->icon, 32.0f, 32.0f, 0.0f, 0.0f);
    sprite_init(backdrop, g_menu_backdrop_desc, parent);
    *(s32 *)widget_get_colors(backdrop) = 0x60241700;
    sprite_set_image(backdrop, g_ui->images, 0x29);
    widget_set_scale(backdrop, 1.0f, 1.0f, 0.0f, 0.0f);
    label_init_us2(&menu->name_label, g_menu_hud_label_desc, parent);
    label_init_us2(&menu->ammo_label, g_menu_hud_label_desc, parent);
    label_set_alignment(&menu->ammo_label, 1);
    label_init_us2(label_2c0, g_menu_hud_label_desc, parent);
    label_set_alignment(label_2c0, 1);
    (label_2c0->fits) = 1;
    (label_2c0->max_width) = 200;
    *(s32 *)widget_get_colors(&menu->name_label) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(&menu->ammo_label) = 0x80F0F0F0;
    *(s32 *)widget_get_colors(label_2c0) = 0x80F0F0F0;
    label_set_text(&menu->name_label, GetLocalizedString(0x2BE7));
    label_set_text(&menu->ammo_label, menu->ammo_text);
    label_set_text(label_2c0, menu->description);
    weapon_screen_update_us2(menu, 0);
}
