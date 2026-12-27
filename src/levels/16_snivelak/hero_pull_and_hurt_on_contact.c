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
#include "pvars/hero_pull_and_hurt_on_contact.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/hero.h"

extern const s32 g_player_stats;
extern s32 g_snivelak_cuboid_table;
extern struct { s32 w0; s32 w1; s32 w2; } g_snivelak_coll_line_hit_moby;

/* Pulls the hero to this object and hurts him when he is in range. */
void hero_pull_and_hurt_on_contact(Moby *moby) {
    HeroPullAndHurtOnContactVars *vars;
    s8 *hero;
    s8 *hero_base;
    s8 *hero_pos;
    s8 offset[0x10];

    vars = moby->pvars;
    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        moby->state = 1;
    }
    hero = &g_hero.motion;
    if (IsPointInCuboid(hero, vars->cuboid) != 0) {
        hero_base = hero - 0x80;
        if ((((Hero *)(s8 *)hero_base)->state.control_mode) != 0xF) {
            hero_pos = hero + 0x270;
            FastVecSub(hero_pos, g_snivelak_cuboid_table + (vars->cuboid << 7) + 0x30, hero);
            vec_set_length_xy(hero_pos, hero_pos, 1.0f);
            (((Hero *)(s8 *)hero_base)->gravity_override[3]) = 2.0f;
            (((Hero *)(s8 *)hero_base)->ground_tilt_timer) = 5;
            (*(s32 *)((s8 *)hero_base + 0x2F8)) = 0;
            if ((((Hero *)(s8 *)hero_base)->grounded_frames) != 0 && (((Hero *)(s8 *)hero_base)->state.current) != 0x38) {
                FastVecAdd(offset, hero, hero_pos);
                if (CollLine(hero + 0x60, offset, 0, (*(s32 *)((s8 *)hero_base + 0x2290)), 0) != 0 && GetCollHitMaterial() != 2 && g_snivelak_coll_line_hit_moby.w0 == 0) {
                    math_step_int_toward_target(hero + 0x244C, 0, (s32)((f32)g_player_stats * 0.333f));
                    if ((((Hero *)(s8 *)hero_base)->health.hp) != 0) {
                        SetHeroMoveState(0x38, 1);
                    }
                }
            }
        }
    }
}
