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
typedef struct SiberiusEnemyChooseVars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x298];
    /* 0x41C */ s32 unk_41C;
    /* 0x420 */ s32 unk_420;
    /* 0x424 */ u8 pad_424[0x14];
    /* 0x438 */ s32 unk_438;
    /* 0x43C */ u8 pad_43C[0x8];
    /* 0x444 */ s32 handler_a;
    /* 0x448 */ s32 handler_b;
    /* 0x44C */ u8 pad_44C[0xC];
    /* 0x458 */ s32 unk_458;
} SiberiusEnemyChooseVars;

extern s32 ref_L07_003F8908_00(s32 a0);
extern s32 ref_L07_003F8908_01(s32 a0, s32 a1);
extern void ref_L07_003F8908_02(void *a0, s32 a1, s32 a2);
extern s32 ref_L07_003F8908_03(s32 a0);
extern s32 g_boss_l07_joint_attack_delay_frames __attribute__((sda));
extern s32 g_boss_l07_beam_attack_delay_frames __attribute__((sda));
extern s32 g_boss_l07_bomb_attack_delay_frames __attribute__((sda));
extern s32 g_boss_l07_joint_attack_timer_frames __attribute__((sda));
extern s32 g_boss_l07_beam_attack_timer_frames __attribute__((sda));
extern s32 g_boss_l07_bomb_attack_timer_frames __attribute__((sda));

/* Picks the enemy's next action from its current phase and a random roll, and sets up the timer and handlers for it. Returns the chosen action number. */
s32 enemy_choose_action(Moby *moby) {
    s32 one  = 1;
    SiberiusEnemyChooseVars *vars ;
    s32 action ;
    s32 phase ;
    s32 roll;
    s32 handler_b;
    s32 handler_a;
    s32 range_min;
    s32 range_max;

    vars = moby->pvars;
    phase = vars->unk_420;
    action = 7;
    if (phase != one) {
        action = 7;
        if (phase < 2) {
            if (phase != 0) {
                goto state_default;
            }
        } else {
            goto state_default;
        }
        goto dispatch;
    }

    one = ref_L07_003F8908_00(0xFF) & 1;
    phase = 6;
    if (one != 0) {
        action = phase;
    }
    goto dispatch;

state_default:
    roll = ref_L07_003F8908_00(vars->unk_420 + 1);
    switch (roll) {
    case 0:
        action = 7;
        break;
    case 1:
        action = 6;
        break;
    case 2:
        if (vars->unk_458 != 0) {
            action = 8;
            ref_L07_003F8908_02(&vars->unk_458, 0, 1);
        } else {
            {
                    s32 mode  = 2;

                    action = 6;
                    roll = ref_L07_003F8908_00(mode);
                    phase = 7;
                    if (roll != 0) {
                        action = phase;
                    }
                }
        }
        break;
    case 3:
        action = 9;
        break;
    }

dispatch:
switch (action) {
    case 7:
        handler_a = g_boss_l07_beam_attack_delay_frames;
        range_min = 3;
        handler_b = g_boss_l07_beam_attack_timer_frames;
        range_max = 5;
        goto block_35;
    case 6:
        handler_a = g_boss_l07_joint_attack_delay_frames;
        range_min = 2;
        handler_b = g_boss_l07_joint_attack_timer_frames;
        range_max = 3;
        goto block_35;
    case 8:
        vars->unk_438 = 1;
        vars->unk_41C = ref_L07_003F8908_03(vars->unk_180);
        goto block_36;
    case 9:
        handler_a = g_boss_l07_bomb_attack_delay_frames;
        range_min = 1;
        handler_b = g_boss_l07_bomb_attack_timer_frames;
        range_max = 3;
        goto block_35;
    default:
        return action;
    }

block_35:
    vars->handler_a = handler_a;
    vars->handler_b = handler_b;
    vars->unk_438 = ref_L07_003F8908_01(range_min, range_max);

block_36:
    return action;
}
