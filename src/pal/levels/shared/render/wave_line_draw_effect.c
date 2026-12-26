#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "pvars/wave_line_draw.h"
#include "game/render.h"

/* wave_line_draw_effect_pal, the PAL copy of wave_line_draw_effect: the same C, where the step is scaled by 1.2f for 50 Hz. */
extern float g_wave_line_scroll_step __attribute__((sda));
extern int g_wave_ribbon_first_color __attribute__((sda));
extern int g_wave_ribbon_second_color __attribute__((sda));
extern int g_wave_ribbon_first_alpha __attribute__((sda));
extern int g_wave_ribbon_second_alpha __attribute__((sda));
extern void wave_line_draw_ribbon(char *, int, int, int, int);

/* Scrolls the wave line texture and draws its two ribbons (PAL: 1.2x scroll step). */
void wave_line_draw_effect_pal(Moby *object)
{
    WaveLineDrawVars *state = object->pvars;
    float scroll = state->scroll - g_wave_line_scroll_step * 1.2f;

    state->scroll = scroll;
    if (scroll <= -8.0f) {
        state->scroll = scroll + 8.0f;
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_CLOSER);

    wave_line_draw_ribbon(object, state->points_00, g_wave_ribbon_first_color, g_wave_ribbon_first_alpha, 10);
    wave_line_draw_ribbon(object, state->points_04, g_wave_ribbon_second_color, g_wave_ribbon_second_alpha, 20);
}
