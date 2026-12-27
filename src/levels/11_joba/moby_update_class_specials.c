#include "common.h"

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
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

extern s8 *g_joba_moby_list_head;
extern s8 g_zero_vector[];

extern void moby_release_slots_retire(void *);
extern void fade_reduce_by_10000(void *);
extern void moby_raise_state_to_eight(void *);
extern void moby_raise_state_to_eight_copy(void *);
extern void moby_disable_to_idle(void *);

/* Goes through every game object in the world and calls the special update for its type (decoy, sheep, turrets, robots and so on). */
void moby_update_class_specials(s32 param) {
    Moby *moby;
    s16 class_id;

    moby = g_joba_moby_list_head;
    if (moby != 0) {
        do {
            class_id = moby->oclass;
            switch (class_id) {
            case MOBY_CLASS_DECOY: /* Decoy */
                moby_queue_hit(moby, param, 0x10000, moby->position, g_zero_vector, 100.0f);
                break;
            case MOBY_CLASS_SHEEP: /* Sheep */
                explosion_effect_update(moby);
                break;
            case MOBY_CLASS_DARK_SHEEP: /* Dark Sheep */
                moby_explode_and_hurt_nearby(moby);
                break;
            case MOBY_CLASS_SYNTHENOID: /* Synthenoid */
                moby_copy_sub_byte_40_to_25(moby);
                break;
            case MOBY_CLASS_KILONOID: /* Kilonoid */
                moby_copy_vars_byte_40_to_25(moby);
                break;
            case MOBY_CLASS_MINITURRET: /* Miniturret */
                moby_raise_state_to_eight(moby);
                break;
            case MOBY_CLASS_MEGATURRET: /* Megaturret */
                moby_raise_state_to_eight_copy(moby);
                break;
            case MOBY_CLASS_NANOTECH_BALL: /* moby class 806 */
                moby_release_slots_retire(moby);
                break;
            case MOBY_CLASS_SHIELD_CHARGER: /* Shield Charger */
            case MOBY_CLASS_TESLA_BARRIER: /* Tesla Barrier */
                fade_reduce_by_10000(moby);
                break;
            case MOBY_CLASS_JOBA_SHOT: /* moby class 3616 */
                moby_disable_to_idle(moby);
                break;
            case MOBY_CLASS_AMMO_PICKUP: /* moby class 2784 */
            case 0xAE1:
            case 0xAE2:
            case 0xAEC:
            case 0xB06:
            case 0xB09:
            case 0xCC0 ... 0xCC9:
            case MOBY_CLASS_AMMO: /* Ammo */
                DeleteMoby(moby);
                break;
            default:
                break;
            }
            moby = moby->next;
        } while (moby != 0);
    }
}
