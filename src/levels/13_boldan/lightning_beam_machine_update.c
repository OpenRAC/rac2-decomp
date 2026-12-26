#include "common.h"
#include "pvars/lightning_beam.h"
#include "structs/moby.h"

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
        check_pos.f[3] = vars->radius;
        if (fast_bsphere_check(&check_pos, 52.0f) < 0)
            return;
    }
    if (vars->is_silent == 0)
        return;
    one = 1;
    switch (moby->state) {
    case 0:
        lightning_beam_build(moby);
        vars->timer = vars->off_frames;
        moby->state = 2;
        vars->radius = 2.5f;
        vars->unk_008 = one;
        vars->unk_00A = one;
        break;
    case 1:
        if (g_lightning_beam_countdown != 0 && vars->fade_frames == 0) {
            g_lightning_beam_countdown = g_lightning_beam_countdown - 1;
            lightning_beam_build(moby);
        }
        break;
    case 2:
        if (FastDecTimer(&vars->timer) != 0) {
            moby->state = 3;
            vars->timer = vars->on_frames;
            lightning_beam_build(moby);
        }
        break;
    case 3:
        if (FastDecTimer(&vars->timer) != 0) {
            if (vars->starts_on != 0)
                moby->state = 2;
            vars->timer = 5;
        } else if (vars->fade_frames == 0) {
            lightning_beam_build(moby);
        }
        break;
    }
    if (vars->fade_frames != 0) {
        if (g_lightning_beam_machine_flag == 0)
            streak_effect_update(moby);
        if (g_streak_fade_end < vars->fade_frames && g_lightning_beam_machine_blocked == 0)
            gfx_add_draw_callback_third(gfx_draw_electric_beam, moby);
    }
}
