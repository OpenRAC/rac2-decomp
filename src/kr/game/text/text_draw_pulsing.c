#include "common.h"
#include "enums/text_id_kr.h"
#include "units.h"
#include "game/text.h"

extern void text_draw_small_kr(int, int y, u64 style, void *text, int length);

extern int g_text_pulse_counter;
extern unsigned char g_display_mode_flag __attribute__((sda));
extern float FastCos(float);
extern int FastTweenColor(float, int, int);

/* Draws a line of text that slowly changes colour back and forth. */
void text_draw_pulsing_kr(void)
{
    int y;
    long style;
    unsigned char *text;
    float wave;
    int counter;

    y = 0x148;
    if (g_display_mode_flag) {
        y = 0x17C;
    }
    counter = g_text_pulse_counter;
    wave = (float)(counter % 100) * 0.02f - 1.0f;
    if (wave < -1.0f) {
        wave = -1.0f;
    }
    if (1.0f < wave) {
        wave = 1.0f;
    }
    wave = FastCos(wave * PI);
    wave = wave + 1.0f;
    style = FastTweenColor(wave * 0.5f, 0x7FE0E0E0, 0x5FF0C070);
    text = GetLocalizedString(TEXT_PRESS_START);
    text_draw_small_kr(0x3C, y, style, text, -1);
}
