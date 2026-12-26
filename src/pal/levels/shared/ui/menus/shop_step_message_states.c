#include "names.h"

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
/* func_PAL_L00_0037BEC8, the PAL copy of func_002FAE68: the same C, where each string pointer passed to
 * func_002F88D8 becomes a func_00288FB8(id) lookup (ids 0x1B72, 0x1B70, 0x1B71, 0x1B6F). The level twin
 * of func_PAL_002FBEB4 in src/pal/game/ui/menus/shop_step_message_states.c. */
#include "common.h"
#include "structs/memcard.h"

/* The resident table already holds the retail label addresses. The unused
 * label list keeps each C branch available; it is not read by the program. */
extern void *g_shop_message_state_labels[];

extern char *GetLocalizedString(s32 id);
extern void shop_set_message_text(s8 *a);
extern void shop_mark_bought_special_items_owned(void);

typedef struct A { s8 pad[0x38]; s32 st; } A;

extern A g_vendor_menu_state;
extern MemoryCardState g_memcard_state;
extern s32 g_special_items_bought_flags;

/* Steps the shop message states: shows the memory card result message and moves on. */
void shop_l00_step_message_states_pal(void) {
    {
    static void *rc2_labels[] = {&&rc2_case_0, &&rc2_case_1, &&rc2_case_2, &&rc2_case_3, &&rc2_case_4, &&rc2_case_5, &&rc2_case_6};
    u32 rc2_selector = (u32)(g_vendor_menu_state.st);
    if (rc2_selector > 6U) goto rc2_default;
goto *g_shop_message_state_labels[rc2_selector];

    rc2_case_0:
    rc2_case_2:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_memcard_state.card[0].type == CARD_TYPE_PS2) {
            if (g_memcard_state.card[0].format != 0) {
                g_memcard_state.job = CARD_LOOK_FOR_RAC1;
                g_vendor_menu_state.st = 3;
                g_memcard_state.job_card = 0;
                goto rc2_switch_end;
            }
        }
        if (g_vendor_menu_state.st != 0) {
            g_vendor_menu_state.st = 4;
        } else {
            g_vendor_menu_state.st = 6;
        }
        goto rc2_switch_end;
    rc2_case_1:
    rc2_case_3:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_special_items_bought_flags & 0x80) {
                if (g_memcard_state.card[0].rac1_save == 1) {
                    shop_set_message_text(GetLocalizedString(0x1B72));
                } else if (g_memcard_state.card[0].rac1_save >= 3) {
                    shop_set_message_text(GetLocalizedString(0x1B70));
                } else {
                    shop_set_message_text(GetLocalizedString(0x1B71));
                }
            } else {
                shop_set_message_text(GetLocalizedString(0x1B6F));
            }
            shop_mark_bought_special_items_owned();
            if (g_vendor_menu_state.st != 0) {
                g_vendor_menu_state.st = 4;
            } else {
                g_vendor_menu_state.st = 6;
            }
        }
        goto rc2_switch_end;
    rc2_case_4:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0 && g_memcard_state.card[1].type == CARD_TYPE_PS2 && g_memcard_state.card[1].format != 0) {
            g_memcard_state.job = CARD_LOOK_FOR_RAC1;
            g_memcard_state.job_card = 1;
            g_vendor_menu_state.st = 5;
            goto rc2_switch_end;
        }
        g_vendor_menu_state.st = 6;
        goto rc2_switch_end;
    rc2_case_5:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_special_items_bought_flags & 0x80) {
                if (g_memcard_state.card[1].rac1_save == 1) {
                    shop_set_message_text(GetLocalizedString(0x1B72));
                } else if (g_memcard_state.card[1].rac1_save >= 3) {
                    shop_set_message_text(GetLocalizedString(0x1B70));
                } else {
                    shop_set_message_text(GetLocalizedString(0x1B71));
                }
            } else {
                shop_set_message_text(GetLocalizedString(0x1B6F));
            }
            shop_mark_bought_special_items_owned();
            g_vendor_menu_state.st = 6;
        }
        goto rc2_switch_end;
    rc2_case_6:
        if (g_memcard_state.state < CARD_FORMAT && g_memcard_state.job < 0) {
            if (g_memcard_state.card[0].rac1_save == 0) {
                s32 state = g_memcard_state.card[0].type;
                if (state == 2 && g_memcard_state.card[0].format != 0) {
                    g_vendor_menu_state.st = state;
                    goto rc2_switch_end;
                }
            }
            if (g_memcard_state.card[1].rac1_save == 0 && g_memcard_state.card[1].type == CARD_TYPE_PS2 && g_memcard_state.card[1].format != 0) {
                g_vendor_menu_state.st = 4;
            }
        }
        goto rc2_switch_end;
    rc2_default:
        goto rc2_switch_end;
    
rc2_switch_end: ;
}
}
