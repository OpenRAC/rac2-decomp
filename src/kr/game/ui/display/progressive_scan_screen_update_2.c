#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/camera.h"

extern void prompt_bar_update_kr(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);
extern short g_screen_adjust_offsets[];

/* Updates the screen adjust menu: moves the screen offset with the d-pad, clamped, and plays a sound when it changes. */
int progressive_scan_screen_update_kr(UiToggleScreen *object, int mask)
{
    UiPromptBar *prompt = &object->prompts;
    short oldX;
    short oldY;
    int *anchor;

    prompt_bar_update_kr(prompt);
    anchor = (int *)object->position;
    prompt_bar_set_position(prompt, *(float *)anchor, *(float *)(anchor + 1));
    if ((mask & 0x60) != 0 && object->selected == 0)
        snd_play_from_global_bank(4, 0, 0);
    if ((mask & 0xf000) != 0) {
        short *p = g_screen_adjust_offsets;
        oldX = p[180];
        oldY = p[181];
        if ((mask & 0x1000) != 0) {
            ((unsigned short *)p)[181] = ((unsigned short *)p)[181] - 1;
            if ((short)((unsigned short *)p)[181] < -32)
                p[181] = -32;
        }
        if ((mask & 0x4000) != 0) {
            unsigned short *q = (unsigned short *)g_screen_adjust_offsets;
            q[181] = q[181] + 1;
            if ((short)q[181] > 32)
                ((short *)q)[181] = 32;
        }
        if ((mask & 0x8000) != 0) {
            unsigned short *q = (unsigned short *)g_screen_adjust_offsets;
            q[180] = q[180] - 1;
            if ((short)q[180] < -40)
                ((short *)q)[180] = -40;
        }
        if ((mask & 0x2000) != 0) {
            unsigned short *q = (unsigned short *)g_screen_adjust_offsets;
            q[180] = q[180] + 1;
            if ((short)q[180] > 40)
                ((short *)q)[180] = 40;
        }
        {
            short *q = g_screen_adjust_offsets;
            if (oldX != q[180] || oldY != q[181])
                snd_play_from_global_bank(4, 0, 0);
        }
        gfx_reapply_display_layout();
    }
    return (mask & (PAD_CROSS | PAD_CIRCLE)) != 0;
}

extern void prompt_bar_set_position(char *p, float a, float b);

extern void prompt_bar_update_kr (char *object);
extern void prompt_bar_set_position (char *object, float x, float y);

extern void prompt_bar_set_position(char *, float, float);
