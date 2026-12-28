#include "common.h"
#include "enums/text_id_pal.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/text.h"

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
#include "structs/ui_pal.h"

extern s32 *widget_get_colors(s8 *);
extern void widget_set_scale(s8 *, f32, f32, f32, f32);
extern void icon_set(s8 *, s32, s32);
extern void label_init_jp(s8 *, s8 *, s8 *);
extern void label_set_text(s8 *, s32);
extern s8 *ui_use_cell(s32, s32);
extern void option_list_init_jp(s8 *, s8 *);
extern UiState *g_ui;
extern s8 g_menu_widget_desc_first[];
extern s8 g_menu_widget_desc_second[];
extern s8 g_menu_widget_desc_third[];
extern s8 g_menu_widget_desc_fourth[];
extern s8 g_menu_hud_label_desc[];
extern s8 g_menu_frame_desc[];
extern s8 g_menu_small_icon_desc[];

/* Sets up the parts of a tabbed menu: panels, frame, cursor, label and icon. */
void tab_screen_init_jp(UiTabScreen *self, UiPool *parent) {
    s8 *allocation;
    UiSprite *cursor;
    UiSprite *panel_one;
    UiSprite *panel_two;
    UiSprite *frame;
    UiIcon *icon;
    UiLabel *label;

    self->pool = parent;
    if (parent != 0) {
        allocation = ui_use_cell(0x10, pool_alloc_cell(parent));
        self->position = allocation;
        (*(s32 *)((s8 *)allocation + 4)) = 0;
        (*(s32 *)((s8 *)allocation + 8)) = 0;
        (*(s32 *)((s8 *)allocation + 0xC)) = 0;
        (*(s32 *)((s8 *)allocation + 0)) = 0;
    }
    self->enabled = 1;
    (*(f32 *)((s8 *)self->position + 0)) = 251.0f;
    cursor = &self->inner;
    panel_one = &self->frame;
    panel_two = &self->border;
    (*(f32 *)((s8 *)self->position + 4)) = 170.0f;
    frame = &self->cursor;
    sprite_init(&self->back, g_menu_widget_desc_first, parent);
    icon = &self->icon;
    label = &self->title;
    sprite_init(cursor, g_menu_widget_desc_second, parent);
    sprite_init(panel_one, g_menu_widget_desc_third, parent);
    sprite_init(panel_two, g_menu_widget_desc_fourth, parent);
    sprite_init(frame, g_menu_frame_desc, parent);
    label_init_jp(label, g_menu_hud_label_desc, parent);
    icon_init(icon, g_menu_small_icon_desc, parent);
    option_list_init_jp(&self->list, parent);
    *widget_get_colors(&self->back) = 0x60442D00;
    *widget_get_colors(cursor) = 0x80FFDE8D;
    *widget_get_colors(panel_one) = 0x55F0C070;
    *widget_get_colors(panel_two) = 0x55F0C070;
    *widget_get_colors(frame) = 0x70FFFEED;
    *widget_get_colors(label) = 0x80F0F0F0;
    *widget_get_colors(icon) = 0x60F0F0B0;
    sprite_set_frame(&self->back, 1.0f);
    sprite_set_frame(panel_one, 1.0f);
    sprite_set_frame(panel_two, 1.0f);
    sprite_set_image(&self->back, g_ui->images, 0x91);
    sprite_set_image(cursor, g_ui->images, 0x94);
    sprite_set_image(panel_one, g_ui->images, 0x92);
    sprite_set_image(panel_two, g_ui->images, 0x93);
    sprite_set_image(frame, g_ui->images, 0x95);
    widget_set_scale(frame, 1.0f, 1.05f, 0.0f, 0.0f);
    label_set_text(label, GetLocalizedString(TEXT_HELP));
    icon_set(icon, 0xEA9D, 0);
    memset(self->selected, 0, 12);
    widget_set_scale(icon, 32.0f, 32.0f, 0.0f, 0.0f);
}
