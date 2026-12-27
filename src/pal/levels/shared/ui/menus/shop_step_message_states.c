#include "common.h"
#include "enums/text_id_pal.h"
#include "game/text.h"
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
/* shop_step_message_states_l00_pal, the PAL copy of shop_step_message_states: the same C, where each string pointer passed to
 * shop_set_message_text becomes a GetLocalizedString(id) lookup (ids 0x1B72, 0x1B70, 0x1B71, 0x1B6F). The level twin
 * of shop_step_message_states_pal in src/pal/game/ui/menus/shop_step_message_states.c. */
#include "structs/memcard.h"

extern VendorState g_vendor_menu_state;
extern s32 g_special_items_bought_flags;

/* Steps the shop message states: shows the memory card result message and moves on. */
void shop_step_message_states_l00_pal(void) {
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
                    shop_set_message_text(GetLocalizedString(TEXT_RAC1_SAVE_NO_WEAPONS));
                } else if (g_memcard_state.card[0].rac1_save >= 3) {
                    shop_set_message_text(GetLocalizedString(TEXT_RAC1_SAVE_FREE_WEAPONS));
                } else {
                    shop_set_message_text(GetLocalizedString(TEXT_RAC1_SAVE_FREE_WEAPON));
                }
            } else {
                shop_set_message_text(GetLocalizedString(TEXT_NO_RAC1_SAVE));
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
                    shop_set_message_text(GetLocalizedString(TEXT_RAC1_SAVE_NO_WEAPONS));
                } else if (g_memcard_state.card[1].rac1_save >= 3) {
                    shop_set_message_text(GetLocalizedString(TEXT_RAC1_SAVE_FREE_WEAPONS));
                } else {
                    shop_set_message_text(GetLocalizedString(TEXT_RAC1_SAVE_FREE_WEAPON));
                }
            } else {
                shop_set_message_text(GetLocalizedString(TEXT_NO_RAC1_SAVE));
            }
            shop_mark_bought_special_items_owned();
            g_vendor_menu_state.special_step = 6;
        }
        return;
    case 6:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_memcard_state.card[0].rac1_save == 0) {
                s32 state = g_memcard_state.card[0].type;
                if (state == 2 && g_memcard_state.card[0].format != 0) {
                    g_vendor_menu_state.special_step = state;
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
