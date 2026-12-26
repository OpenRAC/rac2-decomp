#include "common.h"
#include "structs/moby.h"
#include "pvars/electric_orb.h"

extern void DeleteMoby(char *);
extern int fast_dec_word_timer(void *);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FastTweenColor(float, int, int);
extern float IntToFloat(int);
extern void gfx_add_draw_callback_first(void *, void *);
extern void electric_orb_draw_pal(char *);
extern int g_electric_orb_spin_rate __attribute__((sda));
extern int g_electric_orb_color_a __attribute__((sda));
extern int g_electric_orb_color_b;
extern int g_electric_orb_color_c;
extern int g_electric_orb_color_d;

/* Per-frame update of the electric orb: pulses its colour and queues its draw, or removes it when its timer ends. */
void electric_orb_update_pal(Moby *orb) {
    ElectricOrbVars *state = orb->pvars;

    if (fast_dec_word_timer(state) != 0) {
        DeleteMoby(orb);
    } else {
        f32 phase_old = state->angle;
        f32 phase, wave;
        int color, blended, rgb, alpha_bits;

        if (state->unk_0C != 0) {
            phase = FastAddRotations(phase_old, (f32)g_electric_orb_spin_rate * 0.0003490659f);
            state->angle = phase;
            wave = FastSin(phase);
            color = FastTweenColor(wave * 0.5f + 0.5f, g_electric_orb_color_a, g_electric_orb_color_b);
        } else {
            phase = FastAddRotations(phase_old, (f32)g_electric_orb_spin_rate * 0.0003490659f);
            state->angle = phase;
            wave = FastSin(phase);
            color = FastTweenColor(wave * wave * 0.5f + 0.5f, g_electric_orb_color_c, g_electric_orb_color_d);
        }
        blended = FastTweenColor(0.15f, state->alpha_bits | state->rgb, color);
        rgb = blended & 0xFFFFFF;
        alpha_bits = blended & 0xFF000000;
        state->alpha_bits = alpha_bits;
        state->rgb = rgb;
        *(f32 *)&state->intensity = IntToFloat(alpha_bits >> 24) * 0.00390625f;
        gfx_add_draw_callback_first(electric_orb_draw_pal, orb);
    }
}
