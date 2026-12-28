#include "common.h"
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
#include "structs/ui.h"
#include "game/text.h"

extern void text_box_draw_frame_jp(char *obj, unsigned int alpha, unsigned int color, float top, float bottom,
    float left, float right);

extern UiState *g_ui;

/* Draws a text box frame between the given screen edges with the HUD object of the level data,
   if level data is loaded. */
void hud_draw_box_frame_jp(s32 alpha, s32 color, float top, float bottom, float left, float right) {
    s32 alpha_value;
    s32 color_value;

    alpha_value = alpha;
    color_value = color;
    if (g_ui != 0) {
        text_box_draw_frame_jp(&g_ui->hud, alpha_value, color_value, top, bottom, left, right);
    }
}
