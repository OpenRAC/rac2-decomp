#include "common.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"

extern PadState g_pad_state;
extern float g_list_menu_input_threshold __attribute__((sda));
extern float square_root(float);
extern float fast_arc_tan(float, float);
#define RANGES (*(float (**)[2])(object + 0x144))

/* Picks the selected direction from the stick angle (or the d-pad when the stick is idle), with a short delay between changes, and returns it. (PAL) */
int direction_list_update_pal(char *object)
{
    float x, y, magnitude, angle;
    char *pad;
    int old_selection, i;
    unsigned int buttons;

    if (--((UiDirectionList *)object)->wait < 0)
        ((UiDirectionList *)object)->wait = 0;
    if (((UiDirectionList *)object)->wait == 0) {
        pad = (char *)&g_pad_state;
        x = *(float *)(pad + 0x148);
        y = *(float *)(pad + 0x14C);
        magnitude = square_root(x*x + y*y);
        if (magnitude != 0.0f) {
            x /= magnitude;
            y /= magnitude;
        }
        angle = fast_arc_tan(x, y);
        i = 0;
        if (((UiDirectionList *)object)->is_chosen == 0)
            ((UiDirectionList *)object)->selected = -1;
        old_selection = ((UiDirectionList *)object)->selected;
        if (magnitude > g_list_menu_input_threshold) {
            while (RANGES[i][0] != 0.0f || RANGES[i][1] != 0.0f) {
                if ((RANGES[i][0] < 0.0f) != (RANGES[i][1] >= 0.0f)) {
                    if (RANGES[i][0] <= angle && angle < RANGES[i][1]) {
                        ((UiDirectionList *)object)->selected = i;
                        ((UiDirectionList *)object)->is_chosen = 1;
                        break;
                    }
                } else if (RANGES[i][1] < 0.0f) {
                    if ((RANGES[i][0] <= angle && angle <= 3.15916f) ||
                        (-3.15916f <= angle && angle < RANGES[i][1])) {
                        ((UiDirectionList *)object)->selected = i;
                        ((UiDirectionList *)object)->is_chosen = 1;
                        break;
                    }
                } else {
                    if ((RANGES[i][0] <= angle && angle < 0.0f) ||
                        (0.0f <= angle && angle < RANGES[i][1])) {
                        ((UiDirectionList *)object)->selected = i;
                        ((UiDirectionList *)object)->is_chosen = 1;
                        break;
                    }
                }
                ++i;
            }
        } else {
            buttons = *(unsigned int *)(pad + 0x1C0);
            if (buttons & 0x1000) {
                ((UiDirectionList *)object)->selected = 3;
                ((UiDirectionList *)object)->is_chosen = 1;
            } else if (buttons & 0x4000) {
                ((UiDirectionList *)object)->selected = 1;
                ((UiDirectionList *)object)->is_chosen = 1;
            } else if (buttons & 0x8000) {
                ((UiDirectionList *)object)->selected = 2;
                ((UiDirectionList *)object)->is_chosen = 1;
            } else if (buttons & 0x2000) {
                ((UiDirectionList *)object)->selected = 0;
                ((UiDirectionList *)object)->is_chosen = 1;
            }
        }
        if (old_selection != ((UiDirectionList *)object)->selected)
            ((UiDirectionList *)object)->wait = 8;
    }
    return ((UiDirectionList *)object)->selected;
}
