#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LightningBeamVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 pad_0E[0x2];
    /* 0x10 */ u16 timer;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 pad_14[0x610];
    /* 0x624 */ f32 unk_624;
    /* 0x628 */ s32 unk_628;
} LightningBeamVars;

extern s32 g_lightning_beam_countdown __attribute__((sda));
extern s32 g_lightning_beam_machine_flag __attribute__((sda));
extern s32 g_streak_fade_end __attribute__((sda));
extern s32 g_lightning_beam_machine_blocked __attribute__((sda));
extern s32 fast_bsphere_check(void *a0, f32 f12);
extern s32 FastDecTimer(void *a0);
extern void lightning_beam_build(u8 *a0);
extern void streak_effect_update(u8 *a0);
extern void gfx_add_draw_callback_third(void *a0, u8 *a1);
extern u8 gfx_draw_electric_beam[];

typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) L13_Quad;

/* Runs the beam machine: while on screen it makes a new lightning beam, ticks it, and plays its sound. */
void lightning_beam_machine_update(Moby *moby)
{
    LightningBeamVars *vars;
    s32 one;
    L13_Quad check_pos;

    vars = moby->pvars;
    if (moby->state != 0) {
        qcopy(&check_pos, moby->position);
        check_pos.f[3] = vars->unk_624;
        if (fast_bsphere_check(&check_pos, 52.0f) < 0)
            return;
    }
    if (vars->unk_628 == 0)
        return;
    one = 1;
    switch (moby->state) {
    case 0:
        lightning_beam_build(moby);
        vars->timer = vars->unk_0C;
        moby->state = 2;
        vars->unk_624 = 2.5f;
        vars->unk_08 = one;
        vars->unk_0A = one;
        break;
    case 1:
        if (g_lightning_beam_countdown != 0 && vars->unk_12 == 0) {
            g_lightning_beam_countdown = g_lightning_beam_countdown - 1;
            lightning_beam_build(moby);
        }
        break;
    case 2:
        if (FastDecTimer((u8 *)vars + 0x10) != 0) {
            moby->state = 3;
            vars->timer = vars->unk_04;
            lightning_beam_build(moby);
        }
        break;
    case 3:
        if (FastDecTimer((u8 *)vars + 0x10) != 0) {
            if (vars->unk_06 != 0)
                moby->state = 2;
            vars->timer = 5;
        } else if (vars->unk_12 == 0) {
            lightning_beam_build(moby);
        }
        break;
    }
    if (vars->unk_12 != 0) {
        if (g_lightning_beam_machine_flag == 0)
            streak_effect_update(moby);
        if (g_streak_fade_end < vars->unk_12 && g_lightning_beam_machine_blocked == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, moby);
    }
}
