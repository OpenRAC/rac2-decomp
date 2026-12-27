#include "common.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/render.h"
/*
 * lightning_beam_machine_update_pal, the PAL copy of lightning_beam_machine_update: the same C, with the
 * 50 Hz scale on the two timers stored at state + 0x10, and 4 where v1.01 has 5.
 */
#include "pvars/lightning_beam.h"
#include "structs/moby.h"
#include "game/particles.h"

typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) L13_Quad;

extern s32 g_lightning_beam_countdown __attribute__((sda));
extern s32 g_lightning_beam_machine_flag __attribute__((sda));
extern s32 g_streak_fade_end __attribute__((sda));
extern s32 g_lightning_beam_machine_blocked __attribute__((sda));
extern void lightning_beam_build_pal(u8 *a0);
extern u8 gfx_draw_electric_beam[];

/* Lightning beam machine: builds a new beam on a timer and, while its beam is alive, updates the streak and draws the electric beam. */
void lightning_beam_machine_update_pal(Moby *moby)
{
    LightningBeamVars *vars;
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
    switch (moby->state) {
    case 0:
        lightning_beam_build_pal(moby);
        vars->timer = PAL_FRAMES(*(s32 *)&vars->off_frames);
        moby->state = 2;
        vars->radius = 2.5f;
        vars->unk_008 = 1;
        vars->unk_00A = 1;
        break;
    case 1:
        if (g_lightning_beam_countdown != 0 && vars->fade_frames == 0) {
            g_lightning_beam_countdown = g_lightning_beam_countdown - 1;
            lightning_beam_build_pal(moby);
        }
        break;
    case 2:
        if (FastDecTimer(&vars->timer) != 0) {
            moby->state = 3;
            vars->timer = PAL_FRAMES(*(s16 *)&vars->on_frames);
            lightning_beam_build_pal(moby);
        }
        break;
    case 3:
        if (FastDecTimer(&vars->timer) != 0) {
            if (vars->starts_on != 0)
                moby->state = 2;
            vars->timer = 4;
        } else if (vars->fade_frames == 0) {
            lightning_beam_build_pal(moby);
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
