#include "names.h"
/*
 * func_PAL_L13_0041F0C0, the PAL copy of func_L13_0041A398: the same C, with the
 * 50 Hz scale on the two timers stored at state + 0x10, and 4 where v1.01 has 5.
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LightningBeamPalVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u16 timer;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 pad_14[0x610];
    /* 0x624 */ f32 unk_624;
    /* 0x628 */ s32 unk_628;
} LightningBeamPalVars;

extern s32 g_lightning_beam_countdown __attribute__((sda));
extern s32 g_lightning_beam_machine_flag __attribute__((sda));
extern s32 g_streak_fade_end __attribute__((sda));
extern s32 g_lightning_beam_machine_blocked __attribute__((sda));
extern s32 fast_bsphere_check(void *a0, f32 f12);
extern s32 FastDecTimer(void *a0);
extern void lightning_beam_build_pal(u8 *a0);
extern void streak_effect_update(u8 *a0);
extern void gfx_add_draw_callback_third(void *a0, u8 *a1);
extern u8 gfx_draw_electric_beam[];

typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) L13_Quad;

/* Lightning beam machine: builds a new beam on a timer and, while its beam is alive, updates the streak and draws the electric beam. */
void lightning_beam_machine_update_pal(Moby *self)
{
    LightningBeamPalVars *state;
    s32 one;
    L13_Quad v;

    state = self->pvars;
    if (self->state != 0) {
        qcopy(&v, self->position);
        v.f[3] = state->unk_624;
        if (fast_bsphere_check(&v, 52.0f) < 0)
            return;
    }
    if (state->unk_628 == 0)
        return;
    one = 1;
    switch (self->state) {
    case 0:
        lightning_beam_build_pal(self);
        state->timer = (state->unk_0C * 5 + 2) / 6;
        self->state = 2;
        state->unk_624 = 2.5f;
        state->unk_08 = one;
        state->unk_0A = one;
        break;
    case 1:
        if (g_lightning_beam_countdown != 0 && state->unk_12 == 0) {
            g_lightning_beam_countdown = g_lightning_beam_countdown - 1;
            lightning_beam_build_pal(self);
        }
        break;
    case 2:
        if (FastDecTimer((u8 *)state + 0x10) != 0) {
            self->state = 3;
            state->timer = ((int)(state->unk_04) * 5 + 2) / 6;
            lightning_beam_build_pal(self);
        }
        break;
    case 3:
        if (FastDecTimer((u8 *)state + 0x10) != 0) {
            if (state->unk_06 != 0)
                self->state = 2;
            state->timer = 4;
        } else if (state->unk_12 == 0) {
            lightning_beam_build_pal(self);
        }
        break;
    }
    if (state->unk_12 != 0) {
        if (g_lightning_beam_machine_flag == 0)
            streak_effect_update(self);
        if (g_streak_fade_end < state->unk_12 && g_lightning_beam_machine_blocked == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, self);
    }
}
