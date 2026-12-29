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
#include "pvars/beam_link_emitter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/render.h"

extern void sub_object_arm_defaults(void);
extern int weapon_select_aim_target(void *, s32, s32, s32, f32, f32);

/* Handles damage to a Dobbo moby: when hit it loses health, flashes and reacts, or dies when health runs out. */
void dobbo_handle_damage(Moby *moby) {
    BeamLinkEmitterVars *vars;
    s32 hit_damage;
    s32 hit_result;
    s32 can_take_hit ;
    void *color_fade;
    f32 new_health;
    f32 damage;

    vars = moby->pvars;
    if (moby->behavior == 0) {
        color_fade = (u8 *)vars + 0x70;
        sub_object_arm_defaults();
    } else {
        color_fade = (u8 *)vars + 0x70;
        hit_damage = 0;
        hit_result = moby_get_hit(moby, 0x10000, 0);
        can_take_hit = vars->info.hit_timer < 1;
        hit_damage = can_take_hit ? hit_result : hit_damage;
        damage = moby_update_aim_target_strength(moby, hit_damage);
        if (hit_damage != 0) {
            if (damage > 0.0f) {
                new_health = vars->info.health - damage;
                vars->info.health = new_health;
                if (new_health <= 0.0f) {
                    moby_set_state(moby, BEAM_EMITTER_EXPLODES, 4);
                } else {
                    vars->unk_77 = (s8)(FloatToInt(damage * 20.0f) + 0x64);
                    gfx_start_color_fade(moby, color_fade);
                    if (moby->next_seq != 4) {
                        anim_start_blended(moby, 4, 0, 1);
                    }
                    moby_set_state(moby, BEAM_EMITTER_IS_HIT, -1);
                }
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
    }
    gfx_update_color_fade(moby, color_fade);
    weapon_select_aim_target(moby, vars->color, 0, 0, 0.0f, 0.0f);
}
