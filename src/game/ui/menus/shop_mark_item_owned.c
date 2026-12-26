#include "common.h"
#include "structs/vendor.h"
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

extern VendorState g_vendor_menu_state;

/* Marks every entry for the given item in the shop list as owned. */
void shop_mark_item_owned(s32 item_id) {
    s32 i;
    s32 count;
    s32 owned_value;
    VendorState *shop;
    VendorState *shop_base;
    s32 *is_free;

    shop = &g_vendor_menu_state;
    if (shop->row_count > 0) {
        i = 0;
        shop_base = shop;
        owned_value = 1;
        is_free = &shop_base->rows.items[0].is_free;
        do {
            if (is_free[-4] == item_id) { /* .item of the same row */
                *is_free = owned_value;
            }
            is_free += sizeof(VendorItemRow) / 4;
            count = shop_base->row_count;
            i++;
        } while (i < count);
    }
}
