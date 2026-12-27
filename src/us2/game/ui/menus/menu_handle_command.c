#include "common.h"
#include "enums/message_mode.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/save.h"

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
#include "structs/hero.h"

/* menu_handle_command_us2, the USA v2.00 copy of menu_handle_command: the same C, where
 * case 4 also sets a v2.00-only flag. */

extern s32 g_menu_action_callback_a;
extern s32 g_menu_action_callback_b;
extern s8 g_page_options[];
extern s32 g_menu_flags[];

/* Handles one of five menu commands by number. Some call an optional callback, others open a sub screen (USA v2.00: command 4 also sets a flag). */
s32 menu_handle_command_us2(s32 command) {
    s32 result;

    result = 0;
    switch (command) {
    case 0:
        g_hero.move_lock_timer = 10;
        result = 1;
        break;
    case 1:
        result = 1;
        g_hero.move_lock_timer = 10;
        if (g_menu_action_callback_a != 0) {
            select_moby_context(0);
            ((void (*)(s32))g_menu_action_callback_a)(0);
            select_moby_context(1);
        }
        break;
    case 2:
        result = 1;
        g_hero.move_lock_timer = 10;
        if (g_menu_action_callback_b != 0) {
            select_moby_context(0);
            ((void (*)(s32))g_menu_action_callback_b)(0);
            select_moby_context(1);
        }
        break;
    case 3:
        result = menu_send_request(3, g_page_options);
        break;
    case 4:
        if (game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_STAYS, MESSAGE_OPENS_MENU, 4, 0) == 0) {
            request_set_setting_b(3);
            g_menu_flags[0] = 1;
            result = 1;
        }
        break;
    }
    return result;
}
