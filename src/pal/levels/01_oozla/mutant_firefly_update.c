#include "common.h"
#include "structs/moby.h"

/* func_PAL_L01_003C2688, the PAL copy of func_L01_003BEA08: the same C, where the timers drawn from func_00310528
   take the 50 Hz scale (all but state 1's, whose range is level data), fixed timers and limits shrink by the same
   5/6, and per-frame rates rise to match. */

typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s16 h[0x1300]; s32 i[0x980]; f32 f[0x980]; void *ptr[0x980]; } Hero;

extern char g_hero_state[];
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
    u8 *data;
    u8 *moby_pos;
    u8 *position;
    u8 *target;
    f32 target_height;
    f32 speed;
    s32 hit;
    s32 flags;
    s32 is_near;

    data = moby->pvars;
    if (((Hero *)g_hero_state)->i[0x2294 / 4] == 0x6F) {
        if (*(s16 *)(data + 0x202) != -1) {
            *(s32 *)(data + 0x204) = 0;
            func_002F2A30(*(s16 *)(data + 0x202));
            *(s16 *)(data + 0x202) = -1;
        }
        if (*(s32 *)(data + 0x290) != 0) {
            func_003258B8(*(s32 *)(data + 0x290));
            *(s32 *)(data + 0x290) = 0;
        }
        moby->in_view = 0;
        moby->flags |= 1;
        return;
    }
    if ((moby->flags & 1) && *(s16 *)(data + 0x202) == -1) {
        moby->flags &= 0xFFFE;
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
        *(f32 *)(data + 0x22C) = 0;
        *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x294);
        hit = 0;
        if (*(s32 *)(data + 0x114) == 1) {
            hit = 1;
        }
        if (moby->unk_BC != 0) {
            hit = 1;
        }
        if (moby->unk_BC & 2) {
            hit = 1;
        }
        if (hit) {
            moby->update_dist = data[0x200];
            qzero(data + 0x1F0);
            *(s32 *)(data + 0x230) = func_00310528(g_firefly_random_min, g_firefly_random_max);
            func_00310418(moby, 3, -1);
        }
        break;
    case 3:
        if (func_002E30E0(data + 0x230) != 0) {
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
            target_height = *(f32 *)(data + 0x228);
            break;
        case 1:
            target_height = *(f32 *)(data + 0x224) - 1.7f;
            break;
        }
        func_00313BF8(&moby->position[2], target_height, 0.010000001f, 0.006f, data + 0x1F8, 0.6f);
        if (func_00306448(moby) < 12.0f) {
            qcopy(vec, moby->position);
            vec[2] = *(f32 *)(data + 0x224);
            part_spawn_radial_dust_puffs_pal(moby, vec, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (func_002E33E0(moby->position[2] - target_height) < 0.2f) {
            switch (moby->behavior) {
            case 0:
                moby->flags |= 0x1000;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                *(s32 *)(data + 0x230) = ((s32)(func_00310528(0xB4, 0x168)) * 5 + 2) / 6;
                func_00310418(moby, 5, -1);
                break;
            case 1:
                moby->flags &= 0xEFFF;
                if (moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                *(s32 *)(data + 0x230) = 0;
                *(f32 *)(data + 0x22C) = 0;
                *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x294);
                func_00310418(moby, 1, -1);
                break;
            }
        }
        break;
    case 4:
        moby_pos = moby->position;
        func_002E3470(moby_pos, moby_pos, data + 0x1F0);
        *(f32 *)(data + 0x1F8) -= 0.00392f;
        moby->position[2] += 0.3f;
        if (func_002D4CE0(moby_pos, 0, moby, 0.3f) != 0 &&
            (g_hit_l01_result[0] == 0 || *(s16 *)(g_hit_l01_result[0] + 0xAA) != 0x945)) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            *(s32 *)(data + 0x230) = ((s32)(func_00310528(0xB4, 0x168)) * 5 + 2) / 6;
            func_00310418(moby, 5, -1);
        }
        if (*(f32 *)(data + 0x1F8) < 0.0f || *(s32 *)(data + 0x234) >= 0xC9) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            *(s32 *)(data + 0x230) = ((s32)(func_00310528(0xB4, 0x168)) * 5 + 2) / 6;
            func_00310418(moby, 5, -1);
        }
        moby->position[2] -= 0.3f;
        *(f32 *)(data + 0x1F8) -= 0.00392f;
        if (moby->position[2] < *(f32 *)(data + 0x224)) {
            moby->position[2] = *(f32 *)(data + 0x224);
        }
        break;
    case 5:
        if (func_002E30E0(data + 0x258) != 0) {
            *(f32 *)(data + 0x260) = func_00310580(10.0f, 180.0f) * 0.0003490659f;
            *(s32 *)(data + 0x258) = ((s32)(func_00310528(0x1E, 0xB4)) * 5 + 2) / 6;
        }
        if (func_002E30E0(data + 0x25C) != 0) {
            *(f32 *)(data + 0x264) = func_00310580(60.0f, 170.0f) * 0.0003490659f;
            *(s32 *)(data + 0x25C) = ((s32)(func_00310528(0x3C, 0xC8)) * 5 + 2) / 6;
        }
        if (func_002E30E0(data + 0x278) != 0) {
            *(f32 *)(data + 0x268) = func_00310580(30.0f, 160.0f) * 0.0003490659f;
            *(s32 *)(data + 0x278) = ((s32)(func_00310528(0x2D, 0x5A)) * 5 + 2) / 6;
        }
        *(f32 *)(data + 0x26C) = func_002E4460(*(f32 *)(data + 0x26C), *(f32 *)(data + 0x260));
        *(f32 *)(data + 0x270) = func_002E4460(*(f32 *)(data + 0x270), *(f32 *)(data + 0x264) * func_002E3A60(*(f32 *)(data + 0x26C)));
        *(f32 *)(data + 0x274) = func_002E4460(*(f32 *)(data + 0x274),
            *(f32 *)(data + 0x268) * func_002E4460(func_002E3A48(*(f32 *)(data + 0x26C)), func_002E3A60(*(f32 *)(data + 0x270))));
        *(f32 *)(data + 0x1E0) = func_002E3A48(func_002E4460(moby->rot[2], func_002E3A60(*(f32 *)(data + 0x270)) * 0.1954769f));
        *(f32 *)(data + 0x1E4) = func_002E3A60(func_002E4460(moby->rot[2], func_002E3A60(*(f32 *)(data + 0x270)) * 0.1954769f));
        *(f32 *)(data + 0x1E8) = 0.0f;
        func_002E3470(data + 0x1E0, data + 0x1E0, moby->position);
        func_003BDBE8(moby);
        moby_l01_steer_toward_target_pal(moby, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                      *(f32 *)(data + 0x24C) + func_002E3A60(*(f32 *)(data + 0x274)) * 2.0f, -2.0f);
        if (*(s32 *)(data + 0x230) == 0) {
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            *(f32 *)(data + 0x22C) = 0.0f;
            func_00310418(moby, 6, 0);
        }
        break;
    case 6:
        switch (moby->behavior) {
        case 0:
            if (*(s32 *)(data + 0x230) == 0) {
                *(s32 *)(data + 0x230) = ((s32)(func_00310528(0x1E, 0x5A)) * 5 + 2) / 6;
                if (*(s32 *)(data + 0x230) >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                *(f32 *)(data + 0x22C) = 0;
                func_00310418(moby, 6, 1);
            }
            break;
        case 1:
            moby_l01_steer_toward_target_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, *(f32 *)(data + 0x24C) + 1.7f, 1.0f);
            if (*(s32 *)(data + 0x230) == 0) {
                func_003BDF28(moby);
                *(s32 *)(data + 0x230) = ((s32)(func_00310528(0, 0)) * 5 + 2) / 6;
                if (*(s32 *)(data + 0x230) >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                *(f32 *)(data + 0x22C) = 0;
                func_00310418(moby, 6, 0);
            }
            break;
        case 2:
            qcopy(data + 0x1E0, data + 0x1D0);
            if (moby_l01_steer_toward_target_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, *(f32 *)(data + 0x24C) + 1.7f, 1.0f) & 8) {
                if (moby->next_seq != 2) {
                    func_00310138(moby, 2, 0, 0xA);
                }
                func_00310418(moby, 2, 1);
            }
            break;
        }
        *(f32 *)(data + 0x22C) = 0;
        if (*(s32 *)(data + 0x114) == 1 || *(s32 *)(data + 0x238) != 0) {
            if (func_003104E8(9) == 0) {
                *(s32 *)(data + 0x238) = ((s32)(func_00310528(0x12C, 0x168)) * 5 + 2) / 6;
                *(f32 *)(data + 0x22C) = *(f32 *)(data + 0x20C);
                *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                func_00310418(moby, 7, 0);
            }
        } else if (moby->state == 6 && *(s32 *)(data + 0x208) == 0) {
            *(f32 *)(data + 0x22C) = 0;
            func_00310418(moby, 6, 2);
        }
        break;
    case 7:
        switch (moby->behavior) {
        case 0:
            if (*(s32 *)(data + 0x230) == 0) {
                *(s32 *)(data + 0x230) = ((s32)(func_00310528(0x1E, 0x5A)) * 5 + 2) / 6;
                if (*(s32 *)(data + 0x230) >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                *(f32 *)(data + 0x22C) = *(f32 *)(data + 0x20C);
                *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                func_00310418(moby, 7, 1);
            }
            break;
        case 1:
            if (moby_l01_steer_toward_target_pal(moby, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f, *(f32 *)(data + 0x24C) + 1.7f, 1.0f) & 8) {
                *(s32 *)(data + 0x230) = 0;
            }
            if (*(s32 *)(data + 0x230) == 0) {
                func_003BDF28(moby);
                *(s32 *)(data + 0x230) = ((s32)(func_00310528(0, 0)) * 5 + 2) / 6;
                if (*(s32 *)(data + 0x230) >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                *(f32 *)(data + 0x22C) = *(f32 *)(data + 0x20C);
                *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                func_00310418(moby, 7, 0);
            }
            break;
        }
        *(f32 *)(data + 0x22C) = *(f32 *)(data + 0x20C);
        *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
        if (*(s32 *)(data + 0x114) == 0 || ((Hero *)g_hero_state)->i[0x2294 / 4] == 0x31 ||
            ((Hero *)g_hero_state)->i[0x229C / 4] == 0x11 || ((Hero *)g_hero_state)->i[0x229C / 4] == 0x12 ||
            g_hero_l01_control_mode == 2 || ((Hero *)g_hero_state)->i[0x2294 / 4] == 0x6F) {
            *(s32 *)(data + 0x114) = 0;
            if (*(s32 *)(data + 0x238) == 0) {
                *(f32 *)(data + 0x22C) = 0;
                func_00310418(moby, 6, 0);
            }
        } else if (**(s32 **)(data + 0x250) < 3 && *(s32 *)(data + 0x23C) == 0) {
            position = moby->position;
            target = data + 0x100;
            if (func_002E3650(position, target) < 12.0f &&
                func_003165E8(position, *(s32 *)(data + 0x210), *(s32 *)(data + 0x218), *(s32 *)(data + 0x21C), -1) != 0) {
                *(s32 *)(data + 0x254) = 1;
                qcopy(data + 0x1E0, target);
                *(f32 *)(data + 0x22C) = 0;
                *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                func_00310418(moby, 8, 0);
                **(s32 **)(data + 0x250) += 1;
            }
        }
        break;
    case 8:
        qcopy(data + 0x1E0, data + 0x100);
        switch (moby->behavior) {
        case 0:
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            if (func_002E3650(moby->position, data + 0x100) < 1.0f &&
                func_002E33E0(moby->position[2] - *(f32 *)(*(u8 **)(data + 0x110) + 0x18)) < 1.3f) {
                if (moby->next_seq != 4) {
                    func_00310138(moby, 4, 0, 0xA);
                }
                *(f32 *)(data + 0x22C) = 0;
                *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                func_00310418(moby, 8, 1);
            }
            break;
        case 1:
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            *(f32 *)(data + 0x22C) = 0;
            *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
            func_00310418(moby, 8, 2);
            break;
        case 2:
            speed = 0.4f;
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, speed, 0.5f);
            if (moby->seq == 4) {
                if (func_00306448(moby) > 19.5f && func_00306448(moby) < 29.0f) {
                    func_00307390(moby, 1, vec);
                    func_00311EB8(moby, vec, 0x4000001, 0, 1, 0, speed, data[0x34], 1.0f);
                }
                if (moby->anim_flags & 2) {
                    *(s32 *)(data + 0x230) = 0x64;
                    *(s32 *)(data + 0x23C) = ((s32)(func_00310528(0xB4, 0x104)) * 5 + 2) / 6;
                    if (moby->next_seq != 1) {
                        func_00310138(moby, 1, 0, 3);
                    }
                    *(f32 *)(data + 0x22C) = 0;
                    *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                    func_00310418(moby, 8, 3);
                }
            }
            break;
        case 3:
            if (func_002E30E0(data + 0x230) != 0) {
                if (func_002E3650(moby->position, data + 0x100) < 1.0f &&
                    func_002E33E0(moby->position[2] - *(f32 *)(*(u8 **)(data + 0x110) + 0x18)) < 1.3f) {
                    if (moby->next_seq != 4) {
                        func_00310138(moby, 4, 0, 3);
                    }
                    *(f32 *)(data + 0x22C) = 0;
                    *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                    func_00310418(moby, 8, 1);
                } else {
                    qcopy(data + 0x1E0, data + 0x100);
                    *(f32 *)(data + 0x22C) = 0;
                    *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                    func_00310418(moby, 8, 0);
                }
            }
            break;
        }
        *(f32 *)(data + 0x22C) = 0;
        *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
        is_near = func_003165E8(moby->position, *(s32 *)(data + 0x210), *(s32 *)(data + 0x218), *(s32 *)(data + 0x21C), -1) != 0;
        if (*(s32 *)(data + 0x114) == 0 || ((Hero *)g_hero_state)->i[0x2294 / 4] == 0x31 ||
            ((Hero *)g_hero_state)->i[0x229C / 4] == 0x11 || ((Hero *)g_hero_state)->i[0x229C / 4] == 0x12 ||
            !is_near || g_hero_l01_control_mode == 2 || ((Hero *)g_hero_state)->i[0x2294 / 4] == 0x6F) {
            if (*(s32 *)(data + 0x238) != 0) {
                func_003BDBB0(moby);
                *(s32 *)(data + 0x230) = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                *(f32 *)(data + 0x22C) = 0;
                func_00310418(moby, 6, 1);
            } else {
                func_003BDBB0(moby);
                func_002E34A0(data + 0x1E0, moby->position, data + 0x1E0);
                func_002E3470(data + 0x1E0, data + 0x1E0, moby->position);
                func_002E3738(data + 0x1E0, data + 0x1E0, 5.0f);
                func_003BDBE8(moby);
                *(f32 *)(data + 0x244) *= 3.0f;
                if (is_near) {
                    moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                } else {
                    moby_l01_steer_toward_target_pal(moby, 780.0f, 180.0f, 810.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                }
                *(s32 *)(data + 0x230) = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                *(s32 *)(data + 0x23C) = ((s32)(func_00310528(0xB4, 0x104)) * 5 + 2) / 6;
                *(f32 *)(data + 0x22C) = *(f32 *)(data + 0x20C);
                *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
                func_00310418(moby, 7, 1);
            }
        }
        break;
    case 9:
        *(s32 *)(data + 0x220) += 1;
        flags = func_0031D548(moby, data + 0x50);
        if (flags & 1) {
            func_00310418(moby, 0xB, -1);
        } else if ((flags & 2) || *(s32 *)(data + 0x220) >= 0x12D) {
            data[0x6A] = 2;
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            *(s32 *)(data + 0x220) = 0;
            qzero(data + 0x1F0);
            *(f32 *)(data + 0x22C) = *(f32 *)(data + 0x20C);
            *(s32 *)(data + 0x29C) = *(s32 *)(data + 0x298);
            func_00310418(moby, 7, 0);
        }
        break;
    case 11:
        func_003BDB28(moby);
        if (*(s16 *)(data + 0x202) != -1) {
            *(s32 *)(data + 0x204) = 0;
            func_002F2A30(*(s16 *)(data + 0x202));
            *(s16 *)(data + 0x202) = -1;
        }
        *(s16 *)(data + 0x188) = 0;
        func_003BD410(moby);
        func_003BDBB0(moby);
        data[0x54] = 0x40;
        data[0x55] = 0x40;
        data[0x56] = 0x40;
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
