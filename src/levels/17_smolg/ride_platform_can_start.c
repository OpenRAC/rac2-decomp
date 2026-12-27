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
#include "structs/hero.h"
#include "pvars/falling_ride.h"
#ifndef NULL
#define NULL 0
#endif

extern struct Gl { s32 w0; s32 w1; s32 w2; } g_controller_active;
extern s32 ref_L17_003C5B68_00 __attribute__((sda));

/* Tells whether a ride platform can start moving now. Returns 1 for a class 0x920 platform, or
   for a class 0x929 platform that is empty, stopped and whose trigger is finished. Returns 0
   otherwise. */
s32 ride_platform_can_start(Moby *moby) {
    FallingRideVars *vars;
    void *carried;
    s32 class_id;
    s32 carried_class;
    s32 trigger_index;
    s32 trigger_state;
    void *trigger;

    if (g_controller_active.w0 == 0) {
        return 0;
    }
    class_id = moby->oclass;
    if (class_id == MOBY_CLASS_FALLING_BREAKABLE) {
success:
        return 1;
    }
    if (class_id != MOBY_CLASS_FALLING_OBJECT) {
        goto fail;
    }
    vars = moby->pvars;
    carried = (*(void **)((char *)&vars->carried));
    if (carried != NULL) {
        carried_class = (*(u16 *)((char *)carried + 0xAA));
        if ((u32) (carried_class - 0x920) < 2 || (s16) carried_class == class_id) goto fail;
    }
    if ((vars->fall_speed) == 0.0f) {
        trigger_index = (vars->trigger_moby);
        if (trigger_index == -1) {
            return 1;
        }
        trigger = (void *) (ref_L17_003C5B68_00 + (trigger_index << 8));
        if (trigger == NULL) {
            return 1;
        }
        trigger_state = (*(u8 *)((char *)trigger + 0x20));
        if (trigger_state == 0xFE) {
            goto success;
        }
        if (trigger_state == 0xFD) {
            goto success;
        }
    }
fail:
    return 0;
}
