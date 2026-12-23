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
#include "common.h"

/* The resident table already holds the retail label addresses. The unused
 * label list keeps each C branch available; it is not read by the program. */
extern void *g_level_l01_pointer_table[];

extern s32 g_teleporter_notice_ids_map1 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map8 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map9 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map12 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map17 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map20 __attribute__((sda));
extern void ref_L08_00398A90_06(s32, s32, s32);

extern s32 g_current_map_index;
/* Picks a per-level table from the level number and uses the moby's setting to choose the entry to apply. */
void level_apply_table_entry(s8 *moby) {
    s8 *vars;
    s32 *tab;
    s32 idx;
    s32 k;

    vars = *(s8 **)(0x68 + moby);
    idx = g_current_map_index;
    idx -= 1;
    {
    static void *volatile rc2_labels[] = {&&rc2_case_0, &&rc2_default, &&rc2_default, &&rc2_default, &&rc2_default, &&rc2_default, &&rc2_default, &&rc2_case_7, &&rc2_case_8, &&rc2_default, &&rc2_default, &&rc2_case_11, &&rc2_default, &&rc2_default, &&rc2_default, &&rc2_default, &&rc2_case_16, &&rc2_default, &&rc2_default, &&rc2_case_19};
    u32 rc2_selector = (u32)(idx);
    if (rc2_selector > 19U) goto rc2_default;
goto *g_level_l01_pointer_table[rc2_selector];

    rc2_case_0:
        ref_L08_00398A90_06(4, (&g_teleporter_notice_ids_map1)[*(s32 *)(vars + 0x10)], 1);
        return;
    rc2_case_7:
        ref_L08_00398A90_06(4, (&g_teleporter_notice_ids_map8)[*(s32 *)(vars + 0x10)], 1);
        return;
    rc2_case_8:
        ref_L08_00398A90_06(4, (&g_teleporter_notice_ids_map9)[*(s32 *)(vars + 0x10)], 1);
        return;
    rc2_case_11:
        ref_L08_00398A90_06(4, (&g_teleporter_notice_ids_map12)[*(s32 *)(vars + 0x10)], 1);
        return;
    rc2_case_16:
        ref_L08_00398A90_06(4, (&g_teleporter_notice_ids_map17)[*(s32 *)(vars + 0x10)], 1);
        return;
    rc2_case_19:
        ref_L08_00398A90_06(4, (&g_teleporter_notice_ids_map20)[*(s32 *)(vars + 0x10)], 1);
        return;
    rc2_default:
        return;
    
rc2_switch_end: ;
}
}
