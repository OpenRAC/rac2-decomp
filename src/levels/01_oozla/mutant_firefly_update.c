#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MutantFireflyVars {
    /* 0x00 */ u8 pad_00[0x100];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ void *unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u8 pad_118[0x70];
    /* 0x188 */ s16 unk_188;
    /* 0x18A */ u8 pad_18A[0x46];
    /* 0x1D0 */ f32 unk_1D0[4];
    /* 0x1E0 */ f32 unk_1E0[4];
    /* 0x1F0 */ u8 pad_1F0[0x8];
    /* 0x1F8 */ f32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x6];
    /* 0x202 */ s16 unk_202;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ s32 unk_208;
    /* 0x20C */ f32 unk_20C;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 pad_214[0x4];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ s32 unk_21C;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 pad_240[0x4];
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ u8 pad_248[0x4];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ s32 *unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ f32 unk_26C;
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ u8 pad_27C[0x14];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 unk_29C;
} MutantFireflyVars;

/* func_L01_003BEA08: the level's state-machine update for a swimming critter (states 0-11 at
   moby + 0x20, sub-state at + 0x95, pvars at + 0x68), followed by the shared out-of-bounds check.
   Built -G8 in its own unit so the three level scalars are $gp-relative. Values that retail keeps in
   saved registers across the sub-switches (moby + 0x10 in state 8, data + 0x1E0 / + 0x100) are left
   to gcse: written out at each use, its reaching registers reproduce retail's copies. Each state has
   its own locals so the block-local ones go through local-alloc, as in retail. */

typedef int TI128 __attribute__((mode(TI)));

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
        if (vars->unk_202 != -1) {
            vars->unk_204 = 0;
            func_002F2A30(vars->unk_202);
            vars->unk_202 = -1;
        }
        if (vars->unk_290 != 0) {
            func_003258B8(vars->unk_290);
            vars->unk_290 = 0;
        }
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
        return;
    }
    if ((moby->flags & MOBY_HIDDEN) && vars->unk_202 == -1) {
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
        vars->unk_22C = 0;
        vars->unk_29C = vars->unk_294;
        got_hit = 0;
        if (vars->unk_114 == 1) {
            got_hit = 1;
        }
        if (moby->unk_BC != 0) {
            got_hit = 1;
        }
        if (moby->unk_BC & 2) {
            got_hit = 1;
        }
        if (got_hit) {
            moby->update_dist = ((u8 *)vars)[0x200];
            qzero((u8 *)vars + 0x1F0);
            vars->unk_230 = func_00310528(g_firefly_random_min, g_firefly_random_max);
            func_00310418(moby, 3, -1);
        }
        break;
    case 3:
        if (func_002E30E0((u8 *)vars + 0x230) != 0) {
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
            target_height = vars->unk_228;
            break;
        case 1:
            target_height = vars->unk_224 - 1.7f;
            break;
        }
        func_00313BF8(&moby->position[2], target_height, 0.0069444445f, 0.0041666669f, &vars->unk_1F8, 0.5f);
        if (func_00306448(moby) < 12.0f) {
            qcopy(vec, moby->position);
            vec[2] = vars->unk_224;
            func_003BD178(moby, vec, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (func_002E33E0(moby->position[2] - target_height) < 0.2f) {
            switch (moby->behavior) {
            case 0:
                moby->flags |= MOBY_IS_TARGET;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->unk_230 = func_00310528(0xB4, 0x168);
                func_00310418(moby, 5, -1);
                break;
            case 1:
                moby->flags &= ~MOBY_IS_TARGET;
                if (moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                vars->unk_230 = 0;
                vars->unk_22C = 0;
                vars->unk_29C = vars->unk_294;
                func_00310418(moby, 1, -1);
                break;
            }
        }
        break;
    case 4:
        pos = moby->position;
        func_002E3470(pos, pos, (u8 *)vars + 0x1F0);
        vars->unk_1F8 -= 0.0027222224f;
        moby->position[2] += 0.3f;
        if (func_002D4CE0(pos, 0, moby, 0.3f) != 0 &&
            (g_hit_l01_result[0] == 0 || *(s16 *)(g_hit_l01_result[0] + 0xAA) != 0x945 /* moby class 2373 */)) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            vars->unk_230 = func_00310528(0xB4, 0x168);
            func_00310418(moby, 5, -1);
        }
        if (vars->unk_1F8 < 0.0f || vars->unk_234 >= 0xF1) {
            if (moby->next_seq != 3) {
                func_00310138(moby, 3, 0, 3);
            }
            vars->unk_230 = func_00310528(0xB4, 0x168);
            func_00310418(moby, 5, -1);
        }
        moby->position[2] -= 0.3f;
        vars->unk_1F8 -= 0.0027222224f;
        if (moby->position[2] < vars->unk_224) {
            moby->position[2] = vars->unk_224;
        }
        break;
    case 5:
        if (func_002E30E0((u8 *)vars + 0x258) != 0) {
            vars->unk_260 = func_00310580(10.0f, 180.0f) * 0.00029088825f;
            vars->unk_258 = func_00310528(0x1E, 0xB4);
        }
        if (func_002E30E0((u8 *)vars + 0x25C) != 0) {
            vars->unk_264 = func_00310580(60.0f, 170.0f) * 0.00029088825f;
            vars->unk_25C = func_00310528(0x3C, 0xC8);
        }
        if (func_002E30E0((u8 *)vars + 0x278) != 0) {
            vars->unk_268 = func_00310580(30.0f, 160.0f) * 0.00029088825f;
            vars->unk_278 = func_00310528(0x2D, 0x5A);
        }
        vars->unk_26C = func_002E4460(vars->unk_26C, vars->unk_260);
        vars->unk_270 = func_002E4460(vars->unk_270, vars->unk_264 * func_002E3A60(vars->unk_26C));
        vars->unk_274 = func_002E4460(vars->unk_274,
            vars->unk_268 * func_002E4460(func_002E3A48(vars->unk_26C), func_002E3A60(vars->unk_270)));
        vars->unk_1E0[0] = func_002E3A48(func_002E4460(moby->rot[2], func_002E3A60(vars->unk_270) * 0.16289742f));
        vars->unk_1E0[1] = func_002E3A60(func_002E4460(moby->rot[2], func_002E3A60(vars->unk_270) * 0.16289742f));
        vars->unk_1E0[2] = 0.0f;
        func_002E3470(vars->unk_1E0, vars->unk_1E0, moby->position);
        func_003BDBE8(moby);
        func_003BE058(moby, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                      vars->unk_24C + func_002E3A60(vars->unk_274) * 2.0f, -2.0f);
        if (vars->unk_230 == 0) {
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            vars->unk_22C = 0.0f;
            func_00310418(moby, 6, 0);
        }
        break;
    case 6:
        switch (moby->behavior) {
        case 0:
            if (vars->unk_230 == 0) {
                vars->unk_230 = func_00310528(0x1E, 0x5A);
                if (vars->unk_230 >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->unk_22C = 0;
                func_00310418(moby, 6, 1);
            }
            break;
        case 1:
            func_003BE058(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, vars->unk_24C + 1.7f, 1.0f);
            if (vars->unk_230 == 0) {
                func_003BDF28(moby);
                vars->unk_230 = func_00310528(0, 0);
                if (vars->unk_230 >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                vars->unk_22C = 0;
                func_00310418(moby, 6, 0);
            }
            break;
        case 2:
            qcopy(vars->unk_1E0, vars->unk_1D0);
            if (func_003BE058(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, vars->unk_24C + 1.7f, 1.0f) & 8) {
                if (moby->next_seq != 2) {
                    func_00310138(moby, 2, 0, 0xA);
                }
                func_00310418(moby, 2, 1);
            }
            break;
        }
        vars->unk_22C = 0;
        if (vars->unk_114 == 1 || vars->unk_238 != 0) {
            if (func_003104E8(9) == 0) {
                vars->unk_238 = func_00310528(0x12C, 0x168);
                vars->unk_22C = vars->unk_20C;
                vars->unk_29C = vars->unk_298;
                func_00310418(moby, 7, 0);
            }
        } else if (moby->state == 6 && vars->unk_208 == 0) {
            vars->unk_22C = 0;
            func_00310418(moby, 6, 2);
        }
        break;
    case 7:
        switch (moby->behavior) {
        case 0:
            if (vars->unk_230 == 0) {
                vars->unk_230 = func_00310528(0x1E, 0x5A);
                if (vars->unk_230 >= 7 && moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->unk_22C = vars->unk_20C;
                vars->unk_29C = vars->unk_298;
                func_00310418(moby, 7, 1);
            }
            break;
        case 1:
            if (func_003BE058(moby, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f, vars->unk_24C + 1.7f, 1.0f) & 8) {
                vars->unk_230 = 0;
            }
            if (vars->unk_230 == 0) {
                func_003BDF28(moby);
                vars->unk_230 = func_00310528(0, 0);
                if (vars->unk_230 >= 7 && moby->next_seq != 1) {
                    func_00310138(moby, 1, 0, 3);
                }
                vars->unk_22C = vars->unk_20C;
                vars->unk_29C = vars->unk_298;
                func_00310418(moby, 7, 0);
            }
            break;
        }
        vars->unk_22C = vars->unk_20C;
        vars->unk_29C = vars->unk_298;
        if (vars->unk_114 == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            g_hero_l01_control_mode == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            vars->unk_114 = 0;
            if (vars->unk_238 == 0) {
                vars->unk_22C = 0;
                func_00310418(moby, 6, 0);
            }
        } else if (*vars->unk_250 < 3 && vars->unk_23C == 0) {
            position = moby->position;
            target = vars->unk_100;
            if (func_002E3650(position, target) < 12.0f &&
                func_003165E8(position, vars->unk_210, vars->unk_218, vars->unk_21C, -1) != 0) {
                vars->unk_254 = 1;
                qcopy(vars->unk_1E0, target);
                vars->unk_22C = 0;
                vars->unk_29C = vars->unk_298;
                func_00310418(moby, 8, 0);
                *vars->unk_250 += 1;
            }
        }
        break;
    case 8:
        qcopy(vars->unk_1E0, vars->unk_100);
        switch (moby->behavior) {
        case 0:
            func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            if (func_002E3650(moby->position, vars->unk_100) < 1.0f &&
                func_002E33E0(moby->position[2] - *(f32 *)(((u8 *)vars->unk_110) + 0x18)) < 1.3f) {
                if (moby->next_seq != 4) {
                    func_00310138(moby, 4, 0, 0xA);
                }
                vars->unk_22C = 0;
                vars->unk_29C = vars->unk_298;
                func_00310418(moby, 8, 1);
            }
            break;
        case 1:
            func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            vars->unk_22C = 0;
            vars->unk_29C = vars->unk_298;
            func_00310418(moby, 8, 2);
            break;
        case 2:
            speed = 0.4f;
            func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, speed, 0.5f);
            if (moby->seq == 4) {
                if (func_00306448(moby) > 19.5f && func_00306448(moby) < 29.0f) {
                    func_00307390(moby, 1, vec);
                    func_00311EB8(moby, vec, 0x4000001, 0, 1, 0, speed, ((u8 *)vars)[0x34], 1.0f);
                }
                if (moby->anim_flags & MOBY_ANIM_ENDED) {
                    vars->unk_230 = 0x78;
                    vars->unk_23C = func_00310528(0xB4, 0x104);
                    if (moby->next_seq != 1) {
                        func_00310138(moby, 1, 0, 3);
                    }
                    vars->unk_22C = 0;
                    vars->unk_29C = vars->unk_298;
                    func_00310418(moby, 8, 3);
                }
            }
            break;
        case 3:
            if (func_002E30E0((u8 *)vars + 0x230) != 0) {
                if (func_002E3650(moby->position, vars->unk_100) < 1.0f &&
                    func_002E33E0(moby->position[2] - *(f32 *)(((u8 *)vars->unk_110) + 0x18)) < 1.3f) {
                    if (moby->next_seq != 4) {
                        func_00310138(moby, 4, 0, 3);
                    }
                    vars->unk_22C = 0;
                    vars->unk_29C = vars->unk_298;
                    func_00310418(moby, 8, 1);
                } else {
                    qcopy(vars->unk_1E0, vars->unk_100);
                    vars->unk_22C = 0;
                    vars->unk_29C = vars->unk_298;
                    func_00310418(moby, 8, 0);
                }
            }
            break;
        }
        vars->unk_22C = 0;
        vars->unk_29C = vars->unk_298;
        in_range = func_003165E8(moby->position, vars->unk_210, vars->unk_218, vars->unk_21C, -1) != 0;
        if (vars->unk_114 == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            !in_range || g_hero_l01_control_mode == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (vars->unk_238 != 0) {
                func_003BDBB0(moby);
                vars->unk_230 = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->unk_22C = 0;
                func_00310418(moby, 6, 1);
            } else {
                func_003BDBB0(moby);
                func_002E34A0(vars->unk_1E0, moby->position, vars->unk_1E0);
                func_002E3470(vars->unk_1E0, vars->unk_1E0, moby->position);
                func_002E3738(vars->unk_1E0, vars->unk_1E0, 5.0f);
                func_003BDBE8(moby);
                vars->unk_244 *= 3.0f;
                if (in_range) {
                    func_003BE058(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                } else {
                    func_003BE058(moby, 780.0f, 180.0f, 810.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                }
                vars->unk_230 = 0;
                if (moby->next_seq != 3) {
                    func_00310138(moby, 3, 0, 3);
                }
                vars->unk_23C = func_00310528(0xB4, 0x104);
                vars->unk_22C = vars->unk_20C;
                vars->unk_29C = vars->unk_298;
                func_00310418(moby, 7, 1);
            }
        }
        break;
    case 9:
        vars->unk_220 += 1;
        flags = func_0031D548(moby, (u8 *)vars + 0x50);
        if (flags & 1) {
            func_00310418(moby, 0xB, -1);
        } else if ((flags & 2) || vars->unk_220 >= 0x169) {
            ((u8 *)vars)[0x6A] = 2;
            if (moby->next_seq != 1) {
                func_00310138(moby, 1, 0, 3);
            }
            vars->unk_220 = 0;
            qzero((u8 *)vars + 0x1F0);
            vars->unk_22C = vars->unk_20C;
            vars->unk_29C = vars->unk_298;
            func_00310418(moby, 7, 0);
        }
        break;
    case 11:
        func_003BDB28(moby);
        if (vars->unk_202 != -1) {
            vars->unk_204 = 0;
            func_002F2A30(vars->unk_202);
            vars->unk_202 = -1;
        }
        vars->unk_188 = 0;
        func_003BD410(moby);
        func_003BDBB0(moby);
        ((u8 *)vars)[0x54] = 0x40;
        ((u8 *)vars)[0x55] = 0x40;
        ((u8 *)vars)[0x56] = 0x40;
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
