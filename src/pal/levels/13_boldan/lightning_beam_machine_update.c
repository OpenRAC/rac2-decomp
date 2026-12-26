#include "names.h"
/*
 * func_PAL_L13_0041F0C0, the PAL copy of func_L13_0041A398: the same C, with the
 * 50 Hz scale on the two timers stored at state + 0x10, and 4 where v1.01 has 5.
 */
#include "common.h"
#include "pvars/lightning_beam.h"
#include "structs/moby.h"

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
    LightningBeamVars *state;
    s32 one;
    L13_Quad v;

    state = self->pvars;
    if (self->state != 0) {
        qcopy(&v, self->position);
        v.f[3] = state->radius;
        if (fast_bsphere_check(&v, 52.0f) < 0)
            return;
    }
    if (state->is_silent == 0)
        return;
    one = 1;
    switch (self->state) {
    case 0:
        lightning_beam_build_pal(self);
        state->timer = (*(s32 *)&state->off_frames * 5 + 2) / 6;
        self->state = 2;
        state->radius = 2.5f;
        state->unk_008 = one;
        state->unk_00A = one;
        break;
    case 1:
        if (g_lightning_beam_countdown != 0 && state->fade_frames == 0) {
            g_lightning_beam_countdown = g_lightning_beam_countdown - 1;
            lightning_beam_build_pal(self);
        }
        break;
    case 2:
        if (FastDecTimer(&state->timer) != 0) {
            self->state = 3;
            state->timer = ((int)(*(s16 *)&state->on_frames) * 5 + 2) / 6;
            lightning_beam_build_pal(self);
        }
        break;
    case 3:
        if (FastDecTimer(&state->timer) != 0) {
            if (state->starts_on != 0)
                self->state = 2;
            state->timer = 4;
        } else if (state->fade_frames == 0) {
            lightning_beam_build_pal(self);
        }
        break;
    }
    if (state->fade_frames != 0) {
        if (g_lightning_beam_machine_flag == 0)
            streak_effect_update(self);
        if (g_streak_fade_end < state->fade_frames && g_lightning_beam_machine_blocked == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, self);
    }
}
