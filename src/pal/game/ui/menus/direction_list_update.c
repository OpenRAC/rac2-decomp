#include "common.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "vector_math.h"

extern float g_list_menu_input_threshold __attribute__((sda));
#define RANGES (*(float (**)[2])(object + 0x144))

/* Picks the selected direction from the stick angle (or the d-pad when the stick is idle), with a short delay between changes, and returns it. (PAL) */
int direction_list_update_pal(char *object)
{
    float stick_x, stick_y, stick_length, stick_angle;
    PadState *pad;
    int old_selection, i;
    unsigned int buttons;

    if (--((UiDirectionList *)object)->wait < 0)
        ((UiDirectionList *)object)->wait = 0;
    if (((UiDirectionList *)object)->wait == 0) {
        pad = &g_pad_state;
        stick_x = pad->analog_unmasked[2];
        stick_y = pad->analog_unmasked[3];
        stick_length = square_root(stick_x*stick_x + stick_y*stick_y);
        if (stick_length != 0.0f) {
            stick_x /= stick_length;
            stick_y /= stick_length;
        }
        stick_angle = fast_arc_tan(stick_x, stick_y);
        i = 0;
        if (((UiDirectionList *)object)->is_chosen == 0)
            ((UiDirectionList *)object)->selected = -1;
        old_selection = ((UiDirectionList *)object)->selected;
        if (stick_length > g_list_menu_input_threshold) {
            while (RANGES[i][0] != 0.0f || RANGES[i][1] != 0.0f) {
                if ((RANGES[i][0] < 0.0f) != (RANGES[i][1] >= 0.0f)) {
                    if (RANGES[i][0] <= stick_angle && stick_angle < RANGES[i][1]) {
                        ((UiDirectionList *)object)->selected = i;
                        ((UiDirectionList *)object)->is_chosen = 1;
                        break;
                    }
                } else if (RANGES[i][1] < 0.0f) {
                    if ((RANGES[i][0] <= stick_angle && stick_angle <= 3.15916f) ||
                        (-3.15916f <= stick_angle && stick_angle < RANGES[i][1])) {
                        ((UiDirectionList *)object)->selected = i;
                        ((UiDirectionList *)object)->is_chosen = 1;
                        break;
                    }
                } else {
                    if ((RANGES[i][0] <= stick_angle && stick_angle < 0.0f) ||
                        (0.0f <= stick_angle && stick_angle < RANGES[i][1])) {
                        ((UiDirectionList *)object)->selected = i;
                        ((UiDirectionList *)object)->is_chosen = 1;
                        break;
                    }
                }
                ++i;
            }
        } else {
            buttons = pad->held_unmasked;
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
