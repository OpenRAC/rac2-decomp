#include "common.h"
#include "game/gameplay.h"
#include "enums/level.h"
#include "structs/moby.h"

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

extern s32 g_teleporter_notice_ids_map1 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map8 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map9 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map12 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map17 __attribute__((sda));
extern s32 g_teleporter_notice_ids_map20 __attribute__((sda));

extern s32 g_current_map_index;
/* The part of the teleporter's pvars that is used here. */
typedef struct TeleporterNoticeVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 number; /* which teleporter of the level it is */
} TeleporterNoticeVars;

/* Picks a per-level table from the level number and uses the moby's setting to choose the entry to apply. */
void level_apply_table_entry(Moby *moby) {
    TeleporterNoticeVars *vars;

    vars = moby->pvars;
    switch (g_current_map_index) {
    case LEVEL_OOZLA:
        TryClaimNotice(4, (&g_teleporter_notice_ids_map1)[vars->number], 1);
        return;
    case LEVEL_TABORA:
        TryClaimNotice(4, (&g_teleporter_notice_ids_map8)[vars->number], 1);
        return;
    case LEVEL_DOBBO:
        TryClaimNotice(4, (&g_teleporter_notice_ids_map9)[vars->number], 1);
        return;
    case LEVEL_TODANO:
        TryClaimNotice(4, (&g_teleporter_notice_ids_map12)[vars->number], 1);
        return;
    case LEVEL_SMOLG:
        TryClaimNotice(4, (&g_teleporter_notice_ids_map17)[vars->number], 1);
        return;
    case LEVEL_YEEDIL:
        TryClaimNotice(4, (&g_teleporter_notice_ids_map20)[vars->number], 1);
        return;
    default:
        return;
    }
}
