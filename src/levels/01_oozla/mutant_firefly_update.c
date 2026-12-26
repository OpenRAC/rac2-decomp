#include "common.h"
#include "pvars/mutant_firefly.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* func_L01_003BEA08: the level's state-machine update for a swimming critter (states 0-11 at
   moby + 0x20, sub-state at + 0x95, pvars at + 0x68), followed by the shared out-of-bounds check.
   Built -G8 in its own unit so the three level scalars are $gp-relative. Values that retail keeps in
   saved registers across the sub-switches (moby + 0x10 in state 8, data + 0x1E0 / + 0x100) are left
   to gcse: written out at each use, its reaching registers reproduce retail's copies. Each state has
   its own locals so the block-local ones go through local-alloc, as in retail. */

extern s32 g_firefly_random_min __attribute__((sda));
extern s32 g_firefly_random_max __attribute__((sda));
extern s32 g_hero_l01_control_mode __attribute__((sda));
extern u8 *g_hit_l01_result[];

extern s32 func_002D4CE0(void *, s32, u8 *, f32);
extern s32 func_002E30E0(void *);
extern f32 func_002E33E0(f32);
extern void func_002E3470(void *, void *, void *);
extern void func_002E34A0(void *, void *, void *);
extern f32 func_002E3650(void *, void *);
extern void func_002E3738(void *, void *, f32);
extern f32 func_002E3A48(f32);
extern f32 func_002E3A60(f32);
extern f32 func_002E4460(f32, f32);
extern void func_002F2A30(s32);
extern void func_00306250(u8 *);
extern f32 func_00306448(u8 *);
extern void func_00307390(u8 *, s32, void *);
extern void func_0030F920(u8 *, s32, s32);
extern void func_00310138(u8 *, s32, s32, s32);
extern void func_00310418(u8 *, s32, s32);
extern s32 func_003104E8(s32);
extern s32 func_00310528(s32, s32);
extern f32 func_00310580(f32, f32);
extern void func_00311EB8(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void func_00313BF8(void *, f32, f32, f32, void *, f32);
extern s32 func_003165E8(void *, s32, s32, s32, s32);
extern s32 func_0031D548(u8 *, void *);
extern void func_003258B8(s32);
extern void func_003BD178(u8 *, void *, s32, f32, f32, f32, f32, f32, f32);
extern void func_003BD410(u8 *);
extern void func_003BD6B0(u8 *);
extern void func_003BDB28(u8 *);
extern void func_003BDBB0(u8 *);
extern void func_003BDBE8(u8 *);
extern void func_003BDF28(u8 *);
extern s32 func_003BE058(u8 *, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003BE4D0(u8 *);
extern void func_003BE628(u8 *);
extern void func_003E9CF8(u8 *, s32, s32);

/* Updates the Mutant Firefly. It wanders, chases and attacks the player, and is removed when it dies or leaves the level. */
void mutant_firefly_update(Moby *moby)
{
    f32 vec[4] __attribute__((aligned(16)));
    MutantFireflyVars *vars;
    u8 *pos;
    u8 *position;
    u8 *target;
    f32 target_height;
    f32 speed;
    s32 got_hit;
    s32 flags;
    s32 in_range;

    vars = moby->pvars;
    if (g_hero.state.current == HERO_STATE_STAND_STILL) {
        if (vars->glow_slot != -1) {
            *(s32 *)&vars->glow_level = 0;
            func_002F2A30(vars->glow_slot);
            vars->glow_slot = -1;
        }
        if ((s32)vars->spark_effect != 0) {
            func_003258B8((s32)vars->spark_effect);
            *(s32 *)&vars->spark_effect = 0;
        }
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
        return;
    }
    if ((moby->flags & MOBY_HIDDEN) && vars->glow_slot == -1) {
        moby->flags &= ~MOBY_HIDDEN;
        moby->in_view = 1;
    }
    if (moby->state != 0) {
        func_003BE628(moby);
    }
    switch (moby->state) {
    case 0:
        func_003BD6B0(moby);
        break;
    case 1:
        vars->range = 0;
        vars->aim_target = vars->near_record;
        got_hit = 0;
        if (vars->aim.found == 1) {
            got_hit = 1;
        }
        if (moby->command != 0) {
            got_hit = 1;
        }
        if (moby->command & 2) {
            got_hit = 1;
        }
        if (got_hit) {
            moby->update_dist = vars->update_distance;
            qzero(&vars->movement);
            vars->wing_delay = func_00310528(g_firefly_random_min, g_firefly_random_max);
            func_00310418(moby, 3, -1);
        }
        break;
    case 3:
        if (func_002E30E0(&vars->wing_delay) != 0) {
            if (moby->next_seq != 0) {
                func_00310138(moby, 0, 0, 0xA);
            }
            func_00310418(moby, 2, 0);
        }
        break;
    case 2:
        target_height = moby->position[2];
        switch (moby->behavior) {
        case 0:
            target_height = vars->target_z;
            break;
        case 1:
            target_height = vars->lowest_z - 1.7f;
            break;
        }
        func_00313BF8(&moby->position[2], target_height, 0.0069444445f, 0.0041666669f, &vars->height_speed, 0.5f);
        if (func_00306448(moby) < 12.0f) {
            qcopy(vec, moby->position);
            vec[2] = vars->lowest_z;
            func_003BD178(moby, vec, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (func_002E33E0(moby->position[2] - target_height) < 0.2f) {
            switch (moby->behavior) {
            case 0:
                moby->flags |= MOBY_IS_TARGET;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->wing_delay = func_00310528(0xB4, 0x168);
                func_00310418(moby, 5, -1);
                break;
            case 1:
                moby->flags &= ~MOBY_IS_TARGET;
                if (moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                vars->wing_delay = 0;
                vars->range = 0;
                vars->aim_target = vars->near_record;
                func_00310418(moby, 1, -1);
                break;
            }
        }
        break;
    case 4:
        pos = moby->position;
        func_002E3470(pos, pos, &vars->movement);
        vars->height_speed -= 0.0027222224f;
        moby->position[2] += 0.3f;
        if (func_002D4CE0(pos, 0, moby, 0.3f) != 0 &&
            (g_hit_l01_result[0] == 0 || *(s16 *)(g_hit_l01_result[0] + 0xAA) != 0x945 /* moby class 2373 */)) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            vars->wing_delay = func_00310528(0xB4, 0x168);
            func_00310418(moby, 5, -1);
        }
        if (vars->height_speed < 0.0f || vars->stuck_frames >= 0xF1) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            vars->wing_delay = func_00310528(0xB4, 0x168);
            func_00310418(moby, 5, -1);
        }
        moby->position[2] -= 0.3f;
        vars->height_speed -= 0.0027222224f;
        if (moby->position[2] < vars->lowest_z) {
            moby->position[2] = vars->lowest_z;
        }
        break;
    case 5:
        if (func_002E30E0(&vars->timer_258) != 0) {
            vars->sway_speed_x = func_00310580(10.0f, 180.0f) * 0.00029088825f;
            vars->timer_258 = func_00310528(0x1E, 0xB4);
        }
        if (func_002E30E0(&vars->timer_25C) != 0) {
            vars->sway_speed_y = func_00310580(60.0f, 170.0f) * 0.00029088825f;
            vars->timer_25C = func_00310528(0x3C, 0xC8);
        }
        if (func_002E30E0(&vars->bob_delay) != 0) {
            vars->sway_size = func_00310580(30.0f, 160.0f) * 0.00029088825f;
            vars->bob_delay = func_00310528(0x2D, 0x5A);
        }
        vars->sway_phase_x = func_002E4460(vars->sway_phase_x, vars->sway_speed_x);
        vars->sway_phase_y = func_002E4460(vars->sway_phase_y, vars->sway_speed_y * func_002E3A60(vars->sway_phase_x));
        vars->bob_phase = func_002E4460(vars->bob_phase,
            vars->sway_size * func_002E4460(func_002E3A48(vars->sway_phase_x), func_002E3A60(vars->sway_phase_y)));
        vars->goal[0] = func_002E3A48(func_002E4460(moby->rot[2], func_002E3A60(vars->sway_phase_y) * 0.16289742f));
        vars->goal[1] = func_002E3A60(func_002E4460(moby->rot[2], func_002E3A60(vars->sway_phase_y) * 0.16289742f));
        vars->goal[2] = 0.0f;
        func_002E3470(vars->goal, vars->goal, moby->position);
        func_003BDBE8(moby);
        func_003BE058(moby, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                      vars->bob_height + func_002E3A60(vars->bob_phase) * 2.0f, -2.0f);
        if (vars->wing_delay == 0) {
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            vars->range = 0.0f;
            func_00310418(moby, 6, 0);
        }
        break;
    case 6:
        switch (moby->behavior) {
        case 0:
            if (vars->wing_delay == 0) {
                vars->wing_delay = func_00310528(0x1E, 0x5A);
                if (vars->wing_delay >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->range = 0;
                func_00310418(moby, 6, 1);
            }
            break;
        case 1:
            func_003BE058(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, vars->bob_height + 1.7f, 1.0f);
            if (vars->wing_delay == 0) {
                func_003BDF28(moby);
                vars->wing_delay = func_00310528(0, 0);
                if (vars->wing_delay >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                vars->range = 0;
                func_00310418(moby, 6, 0);
            }
            break;
        case 2:
            qcopy(vars->goal, vars->ground_point);
            if (func_003BE058(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, vars->bob_height + 1.7f, 1.0f) & 8) {
                if (moby->next_seq != 2) {
                    func_00310138(moby, 2, 0, 0xA);
                }
                func_00310418(moby, 2, 1);
            }
            break;
        }
        vars->range = 0;
        if (vars->aim.found == 1 || vars->unk_238 != 0) {
            if (func_003104E8(9) == 0) {
                vars->unk_238 = func_00310528(0x12C, 0x168);
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                func_00310418(moby, 7, 0);
            }
        } else if (moby->state == 6 && vars->attack_kind == 0) {
            vars->range = 0;
            func_00310418(moby, 6, 2);
        }
        break;
    case 7:
        switch (moby->behavior) {
        case 0:
            if (vars->wing_delay == 0) {
                vars->wing_delay = func_00310528(0x1E, 0x5A);
                if (vars->wing_delay >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                func_00310418(moby, 7, 1);
            }
            break;
        case 1:
            if (func_003BE058(moby, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f, vars->bob_height + 1.7f, 1.0f) & 8) {
                vars->wing_delay = 0;
            }
            if (vars->wing_delay == 0) {
                func_003BDF28(moby);
                vars->wing_delay = func_00310528(0, 0);
                if (vars->wing_delay >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                func_00310418(moby, 7, 0);
            }
            break;
        }
        vars->range = vars->aim_range;
        vars->aim_target = vars->far_record;
        if (vars->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            g_hero_l01_control_mode == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            vars->aim.found = 0;
            if (vars->unk_238 == 0) {
                vars->range = 0;
                func_00310418(moby, 6, 0);
            }
        } else if (*(s32 *)vars->group_count < 3 && vars->call_delay == 0) {
            position = moby->position;
            target = vars->aim.position;
            if (func_002E3650(position, target) < 12.0f &&
                func_003165E8(position, vars->shape_index, vars->shape_b, vars->shape_c, -1) != 0) {
                vars->unk_254 = 1;
                qcopy(vars->goal, target);
                vars->range = 0;
                vars->aim_target = vars->far_record;
                func_00310418(moby, 8, 0);
                *(s32 *)vars->group_count += 1;
            }
        }
        break;
    case 8:
        qcopy(vars->goal, vars->aim.position);
        switch (moby->behavior) {
        case 0:
            func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            if (func_002E3650(moby->position, vars->aim.position) < 1.0f &&
                func_002E33E0(moby->position[2] - vars->aim.moby->position[2]) < 1.3f) {
                if (moby->next_seq != 4) {
                    func_00310138(moby, 4, 0, 0xA);
                }
                vars->range = 0;
                vars->aim_target = vars->far_record;
                func_00310418(moby, 8, 1);
            }
            break;
        case 1:
            func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            vars->range = 0;
            vars->aim_target = vars->far_record;
            func_00310418(moby, 8, 2);
            break;
        case 2:
            speed = 0.4f;
            func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, speed, 0.5f);
            if (moby->seq == 4) {
                if (func_00306448(moby) > 19.5f && func_00306448(moby) < 29.0f) {
                    func_00307390(moby, 1, vec);
                    func_00311EB8(moby, vec, 0x4000001, 0, 1, 0, speed, vars->info.damage, 1.0f);
                }
                if (moby->anim_flags & MOBY_ANIM_ENDED) {
                    vars->wing_delay = 0x78;
                    vars->call_delay = func_00310528(0xB4, 0x104);
                    if (moby->next_seq != 1) {
                        func_00310138(moby, 1, 0, 3);
                    }
                    vars->range = 0;
                    vars->aim_target = vars->far_record;
                    func_00310418(moby, 8, 3);
                }
            }
            break;
        case 3:
            if (func_002E30E0(&vars->wing_delay) != 0) {
                if (func_002E3650(moby->position, vars->aim.position) < 1.0f &&
                    func_002E33E0(moby->position[2] - vars->aim.moby->position[2]) < 1.3f) {
                    if (moby->next_seq != 4) {
                        func_00310138(moby, 4, 0, 3);
                    }
                    vars->range = 0;
                    vars->aim_target = vars->far_record;
                    func_00310418(moby, 8, 1);
                } else {
                    qcopy(vars->goal, vars->aim.position);
                    vars->range = 0;
                    vars->aim_target = vars->far_record;
                    func_00310418(moby, 8, 0);
                }
            }
            break;
        }
        vars->range = 0;
        vars->aim_target = vars->far_record;
        in_range = func_003165E8(moby->position, vars->shape_index, vars->shape_b, vars->shape_c, -1) != 0;
        if (vars->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            !in_range || g_hero_l01_control_mode == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (vars->unk_238 != 0) {
                func_003BDBB0(moby);
                vars->wing_delay = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->range = 0;
                func_00310418(moby, 6, 1);
            } else {
                func_003BDBB0(moby);
                func_002E34A0(vars->goal, moby->position, vars->goal);
                func_002E3470(vars->goal, vars->goal, moby->position);
                func_002E3738(vars->goal, vars->goal, 5.0f);
                func_003BDBE8(moby);
                vars->turn_speed *= 3.0f;
                if (in_range) {
                    func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                } else {
                    func_003BE058(moby, 780.0f, 180.0f, 810.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                }
                vars->wing_delay = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->call_delay = func_00310528(0xB4, 0x104);
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                func_00310418(moby, 7, 1);
            }
        }
        break;
    case 9:
        vars->frames_awake += 1;
        flags = func_0031D548(moby, &vars->reaction.fade.timer);
        if (flags & 1) {
            func_00310418(moby, 0xB, -1);
        } else if ((flags & 2) || vars->frames_awake >= 0x169) {
            vars->reaction.phase = 2;
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            vars->frames_awake = 0;
            qzero(&vars->movement);
            vars->range = vars->aim_range;
            vars->aim_target = vars->far_record;
            func_00310418(moby, 7, 0);
        }
        break;
    case 11:
        func_003BDB28(moby);
        if (vars->glow_slot != -1) {
            *(s32 *)&vars->glow_level = 0;
            func_002F2A30(vars->glow_slot);
            vars->glow_slot = -1;
        }
        vars->unk_188 = 0;
        func_003BD410(moby);
        func_003BDBB0(moby);
        vars->reaction.fade.normal[0] = 0x40;
        vars->reaction.fade.normal[1] = 0x40;
        vars->reaction.fade.normal[2] = 0x40;
        func_003E9CF8(moby, 0, 0);
        func_0030F920(moby, 0, 3);
        func_00306250(moby);
        return;
    }
    func_003BE4D0(moby);
    if (moby->position[0] < 30.0f || moby->position[0] > 993.0f ||
        moby->position[1] < 30.0f || moby->position[1] > 993.0f ||
        moby->position[2] < 30.0f || moby->position[2] > 993.0f) {
        func_00306250(moby);
    }
}
