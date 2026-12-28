#include "common.h"
#include "enums/text_id_pal.h"
#include "game/render.h"
#include "game/gameplay.h"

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
/* controls_help_page_draw_jp, the Japanese copy of controls_help_page_draw: the same C, where gfx_draw_scaled_object becomes the
   five-float gfx_draw_scaled_object_two_axes (with 1.0f, reloaded per call under -fno-expensive-optimizations) and
   the text ids become 0xB72 and 0xB60. */
#include "structs/ui_pal.h"

extern void SetupGifPaging(s32);
extern void text_draw_centered_small(s32, s32, u64, s32, s32);
extern char *GetLocalizedString(s32);
extern void *image_table_find(s32, s32);
extern UiState *g_ui;
extern s32 g_popup_simple_offset_a;
extern s32 g_popup_simple_y;
extern s32 g_popup_simple_offset_b;
extern f32 g_menu_alpha_scale;
extern s32 g_001ABAB0 __attribute__((sda));
extern s32 g_001ABAA8 __attribute__((sda));
extern s32 g_001ABAB8 __attribute__((sda));
extern f32 g_001ABAC0 __attribute__((sda));

s32 controls_help_page_draw_jp(void) {
    s32 y_pos;
    s32 x_pos;

    SetupGifPaging(0);
    if (g_ui != 0) {
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x8B), 0x60442D00, (f32)g_001ABAB0, (f32)g_popup_simple_y, 1.0f, g_menu_alpha_scale, g_001ABAC0);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x8C), 0x55F0C070, (f32)g_001ABAB0, (f32)g_popup_simple_y, 1.0f, g_menu_alpha_scale, g_001ABAC0);
        gfx_draw_scaled_object_two_axes(image_table_find(g_ui->images, 0x8D), 0x80FFDE8D, (f32)g_001ABAB0, (f32)g_popup_simple_y, 1.0f, g_menu_alpha_scale, 0.0f);
        x_pos = g_001ABAB0;
        x_pos = x_pos + g_001ABAA8;
        y_pos = g_popup_simple_y;
        y_pos = y_pos + g_popup_simple_offset_a;
        text_draw_centered_small(x_pos, y_pos, (u64)0x80F0F0F0, GetLocalizedString(TEXT_CONTROLS), -1);
        x_pos = g_001ABAB0;
        x_pos = x_pos + g_001ABAB8;
        y_pos = g_popup_simple_y;
        y_pos = y_pos + g_popup_simple_offset_b;
        text_draw_centered_small(x_pos, y_pos, (u64)0x80F0F0F0, GetLocalizedString(TEXT_EXIT), -1);
    }
    DoGifPaging();
    return 0;
}
