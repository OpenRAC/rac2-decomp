#include "common.h"
#include "units.h"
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
#include "pvars/flying_creature.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

extern s8 g_zero_vector[];
extern void enemy_attach_turn_child_parts(s8 *, s8 *, s32, s8 *, f32);

/* Counts down two timers, eases a turning angle towards its goal and keeps the age counter going up. */
void creature_tick_timers(Moby *moby) {
    FlyingCreatureVars *vars;
    f32 angle;
    u16 age;

    vars = moby->pvars;
    FastDecTimer(&vars->idle_delay);
    FastDecTimer(&vars->timer_222);
    group_sync_counter(moby, &vars->timer_278);
    if (moby->behavior == FLYING_CREATURE_FIGHTS) {
        angle = FastAddRotations(vars->angle, PER_SEC(DEG(720)));
        vars->angle = angle;
        enemy_attach_turn_child_parts(moby, vars->wobble_270, 1, g_zero_vector, angle);
    } else {
        angle = FastAddRotations(vars->angle, PER_SEC(DEG(40)));
        vars->angle = angle;
        enemy_attach_turn_child_parts(moby, vars->wobble_270, 0, g_zero_vector, angle);
    }
    age = moby->state_time;
    if (age <= 0xFFFE) {
        moby->state_time = age + 1;
    }
}
