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

extern s32 Help_FindIndex(s32 a);
extern s32 g_misc_return_word;
extern s32 g_misc_data_block __attribute__((sda));
extern s32 g_subtitle_entries;

/* Returns the text for `string_id` from the subtitle entry table. An id that is not there gives
   g_misc_return_word when it is 0x9C40, and otherwise the address of g_misc_data_block. */
char *GetLocalizedString(s32 string_id) {
    s32 index;

    index = Help_FindIndex(string_id);
    if (index >= 0) {
        return *(s32 *)(g_subtitle_entries + index * 0x10);
    }
    if (string_id == 0x9C40) {
        return g_misc_return_word;
    }
    return (s32)&g_misc_data_block;
}
