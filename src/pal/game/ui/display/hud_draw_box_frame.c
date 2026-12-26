#include "include_asm.h"
#include "common.h"
#include "structs/ui_pal.h"
extern void text_box_draw_frame(char *, unsigned int, unsigned int, float, float, float, float);
extern UiState *g_ui;

/* The renderer consumes all four FP bounds, unchanged by this setup. */
void hud_draw_box_frame_pal(s32 first_arg, s32 second_arg, float top, float bottom, float left, float right) {
    s32 a;
    s32 b;

    a = first_arg;
    b = second_arg;
    if (g_ui != 0) {
        text_box_draw_frame(&g_ui->hud, a, b, top, bottom, left, right);
    }
}
