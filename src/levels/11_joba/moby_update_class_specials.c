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

extern s8 *g_joba_moby_list_head;
extern s8 ref_L11_00447360_01[];

extern void ref_L11_00447360_02(void *, s32, s32, void *, s8 *, f32);
extern void ref_L11_00447360_03(void *);
extern void ref_L11_00447360_04(void *);
extern void ref_L11_00447360_05(void *);
extern void ref_L11_00447360_06(void *);
extern void ref_L11_00447360_07(void *);
extern void ref_L11_00447360_08(void *);
extern void ref_L11_00447360_09(void *);
extern void ref_L11_00447360_10(void *);
extern void ref_L11_00447360_11(void *);
extern void ref_L11_00447360_12(void *);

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
                ref_L11_00447360_02(moby, param, 0x10000, moby->position, ref_L11_00447360_01, 100.0f);
                break;
            case MOBY_CLASS_SHEEP: /* Sheep */
                ref_L11_00447360_11(moby);
                break;
            case MOBY_CLASS_DARK_SHEEP: /* Dark Sheep */
                ref_L11_00447360_12(moby);
                break;
            case MOBY_CLASS_SYNTHENOID: /* Synthenoid */
                ref_L11_00447360_06(moby);
                break;
            case MOBY_CLASS_KILONOID: /* Kilonoid */
                ref_L11_00447360_05(moby);
                break;
            case MOBY_CLASS_MINITURRET: /* Miniturret */
                ref_L11_00447360_07(moby);
                break;
            case MOBY_CLASS_MEGATURRET: /* Megaturret */
                ref_L11_00447360_08(moby);
                break;
            case MOBY_CLASS_NANOTECH_BALL: /* moby class 806 */
                ref_L11_00447360_03(moby);
                break;
            case MOBY_CLASS_SHIELD_CHARGER: /* Shield Charger */
            case MOBY_CLASS_TESLA_BARRIER: /* Tesla Barrier */
                ref_L11_00447360_04(moby);
                break;
            case 0xE20: /* moby class 3616 */
                ref_L11_00447360_10(moby);
                break;
            case 0xAE0: /* moby class 2784 */
            case 0xAE1:
            case 0xAE2:
            case 0xAEC:
            case 0xB06:
            case 0xB09:
            case 0xCC0 ... 0xCC9:
            case MOBY_CLASS_AMMO: /* Ammo */
                ref_L11_00447360_09(moby);
                break;
            default:
                break;
            }
            moby = moby->next;
        } while (moby != 0);
    }
}
