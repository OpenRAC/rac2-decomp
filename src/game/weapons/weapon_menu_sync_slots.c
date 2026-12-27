#include "common.h"
#include "structs/hud.h"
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

extern s32 g_quick_select_items[];
extern HudRingSlot **g_radial_menu_pages;

/* Copies the eight weapon slot ids from the menu entries back into the weapon list. */
void weapon_menu_sync_slots(void) {
    s32 i;
    s32 *slot;
    s32 offset;
    s32 new_value;
    s32 old_value;

    offset = 0;
    slot = g_quick_select_items;
    for (i = 0; i < 8; i++) {
        new_value = ((HudRingSlot *)(offset + (s32)*g_radial_menu_pages))->choice;
        old_value = *slot;
        if (old_value != new_value) {
            *slot = new_value;
        }
        offset += sizeof(HudRingSlot);
        slot += 1;
    }
}
