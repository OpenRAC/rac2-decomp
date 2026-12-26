#include "common.h"
#include "pvars/mutant_firefly.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* func_PAL_L01_003C2688, the PAL copy of func_L01_003BEA08: the same C, where the timers drawn from func_00310528
   take the 50 Hz scale (all but state 1's, whose range is level data), fixed timers and limits shrink by the same
   5/6, and per-frame rates rise to match. */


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
extern void part_spawn_radial_dust_puffs_pal(u8 *, void *, s32, f32, f32, f32, f32, f32, f32);
extern void func_003BD410(u8 *);
extern void mutant_firefly_init_pal(u8 *);
extern void func_003BDB28(u8 *);
extern void func_003BDBB0(u8 *);
extern void func_003BDBE8(u8 *);
extern void func_003BDF28(u8 *);
extern s32 moby_l01_steer_toward_target_pal(u8 *, f32, f32, f32, f32, f32, f32, f32, f32);
extern void firefly_update_timers_and_color_pal(u8 *);
extern void firefly_update_collision_and_light_pal(u8 *);
extern void func_003E9CF8(u8 *, s32, s32);

/* Updates the Mutant Firefly. It wanders, chases and attacks the player, and is removed when it dies or leaves the level (PAL: 50 Hz timings). */
void mutant_firefly_update_pal(Moby *moby)
{
    f32 vec[4] __attribute__((aligned(16)));
    MutantFireflyVars *data;
    u8 *moby_pos;
    u8 *position;
    u8 *target;
    f32 target_height;
    f32 speed;
    s32 hit;
    s32 flags;
    s32 is_near;

    data = moby->pvars;
    if (g_hero.state.current == HERO_STATE_STAND_STILL) {
        if (data->glow_slot != -1) {
            *(s32 *)&data->glow_level = 0;
            func_002F2A30(data->glow_slot);
            data->glow_slot = -1;
        }
        if ((s32)data->spark_effect != 0) {
            func_003258B8((s32)data->spark_effect);
            *(s32 *)&data->spark_effect = 0;
        }
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
        return;
    }
    if ((moby->flags & MOBY_HIDDEN) && data->glow_slot == -1) {
        moby->flags &= ~MOBY_HIDDEN;
        moby->in_view = 1;
    }
    if (moby->state != 0) {
        firefly_update_collision_and_light_pal(moby);
    }
    switch (moby->state) {
    case 0:
        mutant_firefly_init_pal(moby);
        break;
    case 1:
        data->range = 0;
        data->aim_target = data->near_record;
        hit = 0;
        if (data->aim.found == 1) {
            hit = 1;
        }
        if (moby->command != 0) {
            hit = 1;
        }
        if (moby->command & 2) {
            hit = 1;
        }
        if (hit) {
            moby->update_dist = data->update_distance;
            qzero(&data->movement);
            data->wing_delay = func_00310528(g_firefly_random_min, g_firefly_random_max);
            func_00310418(moby, 3, -1);
        }
        break;
    case 3:
        if (func_002E30E0(&data->wing_delay) != 0) {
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
            target_height = data->target_z;
            break;
        case 1:
            target_height = data->lowest_z - 1.7f;
            break;
        }
        func_00313BF8(&moby->position[2], target_height, 0.010000001f, 0.006f, &data->height_speed, 0.6f);
        if (func_00306448(moby) < 12.0f) {
            qcopy(vec, moby->position);
            vec[2] = data->lowest_z;
            part_spawn_radial_dust_puffs_pal(moby, vec, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (func_002E33E0(moby->position[2] - target_height) < 0.2f) {
            switch (moby->behavior) {
            case 0:
                moby->flags |= MOBY_IS_TARGET;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                data->wing_delay = ((s32)(func_00310528(0xB4, 0x168)) * 5 + 2) / 6;
                func_00310418(moby, 5, -1);
                break;
            case 1:
                moby->flags &= ~MOBY_IS_TARGET;
                if (moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                data->wing_delay = 0;
                data->range = 0;
                data->aim_target = data->near_record;
                func_00310418(moby, 1, -1);
                break;
            }
        }
        break;
    case 4:
        moby_pos = moby->position;
        func_002E3470(moby_pos, moby_pos, &data->movement);
        data->height_speed -= 0.00392f;
        moby->position[2] += 0.3f;
        if (func_002D4CE0(moby_pos, 0, moby, 0.3f) != 0 &&
            (g_hit_l01_result[0] == 0 || *(s16 *)(g_hit_l01_result[0] + 0xAA) != 0x945)) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            data->wing_delay = ((s32)(func_00310528(0xB4, 0x168)) * 5 + 2) / 6;
            func_00310418(moby, 5, -1);
        }
        if (data->height_speed < 0.0f || data->stuck_frames >= 0xC9) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            data->wing_delay = ((s32)(func_00310528(0xB4, 0x168)) * 5 + 2) / 6;
            func_00310418(moby, 5, -1);
        }
        moby->position[2] -= 0.3f;
        data->height_speed -= 0.00392f;
        if (moby->position[2] < data->lowest_z) {
            moby->position[2] = data->lowest_z;
        }
        break;
    case 5:
        if (func_002E30E0(&data->timer_258) != 0) {
            data->sway_speed_x = func_00310580(10.0f, 180.0f) * 0.0003490659f;
            data->timer_258 = ((s32)(func_00310528(0x1E, 0xB4)) * 5 + 2) / 6;
        }
        if (func_002E30E0(&data->timer_25C) != 0) {
            data->sway_speed_y = func_00310580(60.0f, 170.0f) * 0.0003490659f;
            data->timer_25C = ((s32)(func_00310528(0x3C, 0xC8)) * 5 + 2) / 6;
        }
        if (func_002E30E0(&data->bob_delay) != 0) {
            data->sway_size = func_00310580(30.0f, 160.0f) * 0.0003490659f;
            data->bob_delay = ((s32)(func_00310528(0x2D, 0x5A)) * 5 + 2) / 6;
        }
        data->sway_phase_x = func_002E4460(data->sway_phase_x, data->sway_speed_x);
        data->sway_phase_y = func_002E4460(data->sway_phase_y, data->sway_speed_y * func_002E3A60(data->sway_phase_x));
        data->bob_phase = func_002E4460(data->bob_phase,
            data->sway_size * func_002E4460(func_002E3A48(data->sway_phase_x), func_002E3A60(data->sway_phase_y)));
        data->goal[0] = func_002E3A48(func_002E4460(moby->rot[2], func_002E3A60(data->sway_phase_y) * 0.1954769f));
        data->goal[1] = func_002E3A60(func_002E4460(moby->rot[2], func_002E3A60(data->sway_phase_y) * 0.1954769f));
        data->goal[2] = 0.0f;
        func_002E3470(data->goal, data->goal, moby->position);
        func_003BDBE8(moby);
        moby_l01_steer_toward_target_pal(moby, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                      data->bob_height + func_002E3A60(data->bob_phase) * 2.0f, -2.0f);
        if (data->wing_delay == 0) {
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            data->range = 0.0f;
            func_00310418(moby, 6, 0);
        }
        break;
    case 6:
        switch (moby->behavior) {
        case 0:
            if (data->wing_delay == 0) {
                data->wing_delay = ((s32)(func_00310528(0x1E, 0x5A)) * 5 + 2) / 6;
                if (data->wing_delay >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                data->range = 0;
                func_00310418(moby, 6, 1);
            }
            break;
        case 1:
            moby_l01_steer_toward_target_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, data->bob_height + 1.7f, 1.0f);
            if (data->wing_delay == 0) {
                func_003BDF28(moby);
                data->wing_delay = ((s32)(func_00310528(0, 0)) * 5 + 2) / 6;
                if (data->wing_delay >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                data->range = 0;
                func_00310418(moby, 6, 0);
            }
            break;
        case 2:
            qcopy(data->goal, data->ground_point);
            if (moby_l01_steer_toward_target_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, data->bob_height + 1.7f, 1.0f) & 8) {
                if (moby->next_seq != 2) {
                    func_00310138(moby, 2, 0, 0xA);
                }
                func_00310418(moby, 2, 1);
            }
            break;
        }
        data->range = 0;
        if (data->aim.found == 1 || data->unk_238 != 0) {
            if (func_003104E8(9) == 0) {
                data->unk_238 = ((s32)(func_00310528(0x12C, 0x168)) * 5 + 2) / 6;
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                func_00310418(moby, 7, 0);
            }
        } else if (moby->state == 6 && data->attack_kind == 0) {
            data->range = 0;
            func_00310418(moby, 6, 2);
        }
        break;
    case 7:
        switch (moby->behavior) {
        case 0:
            if (data->wing_delay == 0) {
                data->wing_delay = ((s32)(func_00310528(0x1E, 0x5A)) * 5 + 2) / 6;
                if (data->wing_delay >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                func_00310418(moby, 7, 1);
            }
            break;
        case 1:
            if (moby_l01_steer_toward_target_pal(moby, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f, data->bob_height + 1.7f, 1.0f) & 8) {
                data->wing_delay = 0;
            }
            if (data->wing_delay == 0) {
                func_003BDF28(moby);
                data->wing_delay = ((s32)(func_00310528(0, 0)) * 5 + 2) / 6;
                if (data->wing_delay >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                func_00310418(moby, 7, 0);
            }
            break;
        }
        data->range = data->aim_range;
        data->aim_target = data->far_record;
        if (data->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            g_hero_l01_control_mode == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            data->aim.found = 0;
            if (data->unk_238 == 0) {
                data->range = 0;
                func_00310418(moby, 6, 0);
            }
        } else if (*(s32 *)data->group_count < 3 && data->call_delay == 0) {
            position = moby->position;
            target = ((u8 *)data->aim.position);
            if (func_002E3650(position, target) < 12.0f &&
                func_003165E8(position, data->shape_index, data->shape_b, data->shape_c, -1) != 0) {
                data->unk_254 = 1;
                qcopy(data->goal, target);
                data->range = 0;
                data->aim_target = data->far_record;
                func_00310418(moby, 8, 0);
                *(s32 *)data->group_count += 1;
            }
        }
        break;
    case 8:
        qcopy(data->goal, data->aim.position);
        switch (moby->behavior) {
        case 0:
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            if (func_002E3650(moby->position, data->aim.position) < 1.0f &&
                func_002E33E0(moby->position[2] - data->aim.moby->position[2]) < 1.3f) {
                if (moby->next_seq != 4) {
                    func_00310138(moby, 4, 0, 0xA);
                }
                data->range = 0;
                data->aim_target = data->far_record;
                func_00310418(moby, 8, 1);
            }
            break;
        case 1:
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            data->range = 0;
            data->aim_target = data->far_record;
            func_00310418(moby, 8, 2);
            break;
        case 2:
            speed = 0.4f;
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, speed, 0.5f);
            if (moby->seq == 4) {
                if (func_00306448(moby) > 19.5f && func_00306448(moby) < 29.0f) {
                    func_00307390(moby, 1, vec);
                    func_00311EB8(moby, vec, 0x4000001, 0, 1, 0, speed, data->info.damage, 1.0f);
                }
                if (moby->anim_flags & MOBY_ANIM_ENDED) {
                    data->wing_delay = 0x64;
                    data->call_delay = ((s32)(func_00310528(0xB4, 0x104)) * 5 + 2) / 6;
                    if (moby->next_seq != 1) {
                        func_00310138(moby, 1, 0, 3);
                    }
                    data->range = 0;
                    data->aim_target = data->far_record;
                    func_00310418(moby, 8, 3);
                }
            }
            break;
        case 3:
            if (func_002E30E0(&data->wing_delay) != 0) {
                if (func_002E3650(moby->position, data->aim.position) < 1.0f &&
                    func_002E33E0(moby->position[2] - data->aim.moby->position[2]) < 1.3f) {
                    if (moby->next_seq != 4) {
                        func_00310138(moby, 4, 0, 3);
                    }
                    data->range = 0;
                    data->aim_target = data->far_record;
                    func_00310418(moby, 8, 1);
                } else {
                    qcopy(data->goal, data->aim.position);
                    data->range = 0;
                    data->aim_target = data->far_record;
                    func_00310418(moby, 8, 0);
                }
            }
            break;
        }
        data->range = 0;
        data->aim_target = data->far_record;
        is_near = func_003165E8(moby->position, data->shape_index, data->shape_b, data->shape_c, -1) != 0;
        if (data->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            !is_near || g_hero_l01_control_mode == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (data->unk_238 != 0) {
                func_003BDBB0(moby);
                data->wing_delay = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                data->range = 0;
                func_00310418(moby, 6, 1);
            } else {
                func_003BDBB0(moby);
                func_002E34A0(data->goal, moby->position, data->goal);
                func_002E3470(data->goal, data->goal, moby->position);
                func_002E3738(data->goal, data->goal, 5.0f);
                func_003BDBE8(moby);
                data->turn_speed *= 3.0f;
                if (is_near) {
                    moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                } else {
                    moby_l01_steer_toward_target_pal(moby, 780.0f, 180.0f, 810.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                }
                data->wing_delay = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                data->call_delay = ((s32)(func_00310528(0xB4, 0x104)) * 5 + 2) / 6;
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                func_00310418(moby, 7, 1);
            }
        }
        break;
    case 9:
        data->frames_awake += 1;
        flags = func_0031D548(moby, &data->reaction.fade.timer);
        if (flags & 1) {
            func_00310418(moby, 0xB, -1);
        } else if ((flags & 2) || data->frames_awake >= 0x12D) {
            data->reaction.phase = 2;
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            data->frames_awake = 0;
            qzero(&data->movement);
            data->range = data->aim_range;
            data->aim_target = data->far_record;
            func_00310418(moby, 7, 0);
        }
        break;
    case 11:
        func_003BDB28(moby);
        if (data->glow_slot != -1) {
            *(s32 *)&data->glow_level = 0;
            func_002F2A30(data->glow_slot);
            data->glow_slot = -1;
        }
        data->unk_188 = 0;
        func_003BD410(moby);
        func_003BDBB0(moby);
        data->reaction.fade.normal[0] = 0x40;
        data->reaction.fade.normal[1] = 0x40;
        data->reaction.fade.normal[2] = 0x40;
        func_003E9CF8(moby, 0, 0);
        func_0030F920(moby, 0, 3);
        func_00306250(moby);
        return;
    }
    firefly_update_timers_and_color_pal(moby);
    if (moby->position[0] < 30.0f || moby->position[0] > 993.0f ||
        moby->position[1] < 30.0f || moby->position[1] > 993.0f ||
        moby->position[2] < 30.0f || moby->position[2] > 993.0f) {
        func_00306250(moby);
    }
}
