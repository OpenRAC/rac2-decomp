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

/* The private data of the object, as far as this file uses it. */
typedef struct JobaEnemyVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 pad_72[0x20E];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
} JobaEnemyVars;

extern void ref_L11_003F2C28_00(void *, void *);
extern void ref_L11_003F2C28_01(void *, s32, s32, s32);
extern void ref_L11_003F2C28_02(void *, void *);
extern void ref_L11_003F2C28_03(void *, void *, s32, s32, f32);
extern void ref_L11_003F2C28_04(void);
extern f32 ref_L11_003F2C28_05 __attribute__((sda));
extern u8 ref_L11_003F2C28_06[];
extern u8 ref_L11_003F2C28_07[];

/* Runs the enemy's effect and sound helpers each frame, sets them up once, and counts up
   its small frame counters. */
void joba_enemy_update_effects(Moby *moby) {
    JobaEnemyVars *vars = moby->pvars;
    s32 *state = (s32 *)((u8 *)vars + 0x28C);
    s8 *counter;
    void *call_buffer;
    s32 countdown;
    u16 frame_count;

    ref_L11_003F2C28_04();
    ref_L11_003F2C28_00(ref_L11_003F2C28_06, moby);
    ref_L11_003F2C28_00(ref_L11_003F2C28_07, moby);
    ref_L11_003F2C28_02(moby, &vars->unk_70);

    if (vars->unk_70 == 0) {
        if (*state != 0) {
            counter = (u8 *)vars + 0x274;
            goto loop_setup;
        }
        ref_L11_003F2C28_01(moby,
                      vars->unk_280,
                      vars->unk_284,
                      vars->unk_288);
        *state = 1;
    } else {
        *state = 0;
    }
    counter = (u8 *)vars + 0x274;
loop_setup:
    call_buffer = (u8 *)vars + 0x2A0;
    countdown = 1;
    do {
        if (*(s16 *)counter < 0x7FFF) {
            *(s16 *)counter = (u16)*(s16 *)counter + 1;
        }
        countdown--;
        counter += 2;
    } while (countdown >= 0);

    frame_count = moby->state_time;
    if (frame_count <= 0xFFFEU) {
        moby->state_time = frame_count + 1;
    }
    ref_L11_003F2C28_03(moby, call_buffer, 0xC, 1, ref_L11_003F2C28_05);
}
