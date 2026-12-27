#include "common.h"
#include "enums/item_id.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"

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

extern s32 g_chosen_items;
extern s32 g_chosen_head_item;
extern s32 g_current_map_index __attribute__((sda));
extern volatile u8 g_has_commando_suit;
extern u8 g_has_lancer;
extern u8 g_has_gravity_bomb;
extern volatile u8 g_has_megacorp_helmet;
extern volatile s8 g_unlocked_commando_suit;
extern s8 g_vendor_item_list;
extern s8 g_vendor_item_second;

/* Gives the starting items when the player does not have them yet, then checks the item list. */
void level_grant_starting_items(void) {
    if (g_has_lancer == 0) {
        give_item(ITEM_LANCER);
        hero_equip_item(ITEM_LANCER);
        g_vendor_item_list = 0x5E;
        g_chosen_items = 0x1E;
    }
    if (g_has_gravity_bomb == 0) {
        give_item(ITEM_GRAVITY_BOMB);
        hero_equip_item(ITEM_GRAVITY_BOMB);
        g_vendor_item_second = 0x6A;
    }
    if (g_has_megacorp_helmet == 0) {
        give_item(ITEM_MEGACORP_HELMET);
        g_chosen_head_item = 0x2F;
    }
    if (g_has_commando_suit == 0) {
        g_unlocked_commando_suit = 1;
        g_has_commando_suit = 1;
    }
    level_validate_item_list();
    vendor_add_items_of_level(g_current_map_index);
}
