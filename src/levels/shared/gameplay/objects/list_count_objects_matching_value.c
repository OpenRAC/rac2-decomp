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
#include "common.h"
#include "structs/moby.h"

extern s32 ref_L05_0037CE08_00(s32);
extern s32 ref_L05_0037CE08_01(s32);
extern s32 g_listed_moby_table_base;
extern u16 *g_listed_moby_group_lists[];

/* Counts the listed objects that match a value and are also marked as set. */
s32 list_count_objects_matching_value(Moby *object, s32 value) {
    s32 count;
    s32 offset;
    s32 entry_word;
    s32 next;
    s32 flag;
    u16 *list;
    u16 *entry;

    count = 0;
    list = g_listed_moby_group_lists[object->group];
    if (list == 0) {
        return 0;
    }
    entry = list;
    do {
        offset = (*entry & 0x7FFF) << 8;
        if (ref_L05_0037CE08_00(g_listed_moby_table_base + offset) == value) {
            flag = ref_L05_0037CE08_01(g_listed_moby_table_base + offset);
            next = count + 1;
            count = (flag != 0) ? next : count;
        }
        entry_word = (s16)*entry;
        entry += 1;
    } while (entry_word >= 0);
    return count;
}
