#include "common.h"
#include "game/ui.h"
#include "structs/vendor.h"

/* SPDX-License-Identifier: MIT
 * MIT License
 * 
 * Copyright (c) 2026 Forja contributors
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
#include "structs/memcard.h"

extern s8 g_str_shop_message_a[];
extern s8 g_str_shop_message_b[];
extern s8 g_str_shop_message_c[];
extern s8 g_str_shop_message_d[];
extern void shop_mark_bought_special_items_owned(void);

extern VendorState g_vendor_menu_state;
extern s32 g_special_items_bought_flags;

/* Steps through the shop's buy and message states: shows the right line of text for the item
   and moves on to the next step. */
void shop_step_message_states(void) {
    switch (g_vendor_menu_state.special_step) {
    case 0:
    case 2:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_memcard_state.card[0].type == CARD_TYPE_PS2) {
            if (g_memcard_state.card[0].format != 0) {
                g_memcard_state.job = CARD_LOOK_FOR_RAC1;
                g_vendor_menu_state.special_step = 3;
                g_memcard_state.job_card = 0;
                return;
            }
        }
        if (g_vendor_menu_state.special_step != 0) {
            g_vendor_menu_state.special_step = 4;
        } else {
            g_vendor_menu_state.special_step = 6;
        }
        return;
    case 1:
    case 3:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_special_items_bought_flags & 0x80) {
                if (g_memcard_state.card[0].rac1_save == 1) {
                    shop_set_message_text(g_str_shop_message_a);
                } else if (g_memcard_state.card[0].rac1_save >= 3) {
                    shop_set_message_text(g_str_shop_message_b);
                } else {
                    shop_set_message_text(g_str_shop_message_c);
                }
            } else {
                shop_set_message_text(g_str_shop_message_d);
            }
            shop_mark_bought_special_items_owned();
            if (g_vendor_menu_state.special_step != 0) {
                g_vendor_menu_state.special_step = 4;
            } else {
                g_vendor_menu_state.special_step = 6;
            }
        }
        return;
    case 4:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_memcard_state.card[1].type == CARD_TYPE_PS2 && g_memcard_state.card[1].format != 0) {
            g_memcard_state.job = CARD_LOOK_FOR_RAC1;
            g_memcard_state.job_card = 1;
            g_vendor_menu_state.special_step = 5;
            return;
        }
        g_vendor_menu_state.special_step = 6;
        return;
    case 5:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_special_items_bought_flags & 0x80) {
                if (g_memcard_state.card[1].rac1_save == 1) {
                    shop_set_message_text(g_str_shop_message_a);
                } else if (g_memcard_state.card[1].rac1_save >= 3) {
                    shop_set_message_text(g_str_shop_message_b);
                } else {
                    shop_set_message_text(g_str_shop_message_c);
                }
            } else {
                shop_set_message_text(g_str_shop_message_d);
            }
            shop_mark_bought_special_items_owned();
            g_vendor_menu_state.special_step = 6;
        }
        return;
    case 6:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_memcard_state.card[0].rac1_save == 0) {
                s32 mode = g_memcard_state.card[0].type;
                if (mode == 2 && g_memcard_state.card[0].format != 0) {
                    g_vendor_menu_state.special_step = mode;
                    return;
                }
            }
            if (g_memcard_state.card[1].rac1_save == 0 && g_memcard_state.card[1].type == CARD_TYPE_PS2 && g_memcard_state.card[1].format != 0) {
                g_vendor_menu_state.special_step = 4;
            }
        }
        return;
    default:
        return;
    }
}
