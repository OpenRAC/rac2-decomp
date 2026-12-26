#include "common.h"
#include "units.h"
#include "game/text.h"


extern int g_text_pulse_counter;
extern unsigned char g_display_mode_flag __attribute__((sda));
extern float FastCos(float);
extern int FastTweenColor(float, int, int);

void text_draw_pulsing_pal(void)
{
    int y;
    long style;
    unsigned char *text;
    float f;
    int v;

    y = 0x148;
    if (g_display_mode_flag) {
        y = 0x17C;
    }
    v = g_text_pulse_counter;
    f = (float)(v % 100) * 0.02f - 1.0f;
    if (f < -1.0f) {
        f = -1.0f;
    }
    if (1.0f < f) {
        f = 1.0f;
    }
    f = FastCos(f * PI);
    f = f + 1.0f;
    style = FastTweenColor(f * 0.5f, 0x7FE0E0E0, 0x5FF0C070);
    text = GetLocalizedString(0xE45);
    text_draw_medium(0x3C, y, style, text, -1);
}
