#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "pvars/electric_orb.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"


extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FastTweenColor(float, int, int);
extern float IntToFloat(int);
extern void electric_orb_draw_pal(char *);
extern int g_electric_orb_spin_rate __attribute__((sda));
extern int g_electric_orb_color_a __attribute__((sda));
extern int g_electric_orb_color_b;
extern int g_electric_orb_color_c;
extern int g_electric_orb_color_d;

/* Per-frame update of the electric orb: pulses its colour and queues its draw, or removes it when its timer ends. */
void electric_orb_update_pal(Moby *moby) {
    ElectricOrbVars *state = moby->pvars;

    if (fast_dec_word_timer(state) != 0) {
        DeleteMoby(moby);
    } else {
        f32 phase_old = state->angle;
        f32 newAngle, wave;
        int blendColour, mixedColour, rgbPart, alphaPart;

        if (state->unk_0C != 0) {
            newAngle = FastAddRotations(phase_old, (f32)g_electric_orb_spin_rate * PAL_SPEED(DEG_PER_SEC(1)));
            state->angle = newAngle;
            wave = FastSin(newAngle);
            blendColour = FastTweenColor(wave * 0.5f + 0.5f, g_electric_orb_color_a, g_electric_orb_color_b);
        } else {
            newAngle = FastAddRotations(phase_old, (f32)g_electric_orb_spin_rate * PAL_SPEED(DEG_PER_SEC(1)));
            state->angle = newAngle;
            wave = FastSin(newAngle);
            blendColour = FastTweenColor(wave * wave * 0.5f + 0.5f, g_electric_orb_color_c, g_electric_orb_color_d);
        }
        mixedColour = FastTweenColor(0.15f, state->alpha_bits | state->rgb, blendColour);
        rgbPart = mixedColour & 0xFFFFFF;
        alphaPart = mixedColour & 0xFF000000;
        state->alpha_bits = alphaPart;
        state->rgb = rgbPart;
        *(f32 *)&state->intensity = IntToFloat(alphaPart >> 24) * 0.00390625f;
        gfx_add_draw_callback_first(electric_orb_draw_pal, moby);
    }
}
