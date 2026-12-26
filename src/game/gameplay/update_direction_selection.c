#include "common.h"
#include "structs/pad.h"

/* Stick or d-pad selection among direction ranges: the stick's angle is looked up in the
   [start, end) table at +0x144 (a range may wrap through +/-pi or through zero), the d-pad picks
   entries 3, 1, 2 or 0. +0x14C is the selection, +0x150 keeps it while the stick is released and
   +0x154 is a 10-frame repeat delay. Reading the table field at each use gives retail's copy of
   the first table pointer. Its own unit: the nops before the divisions need -g. */
extern PadState g_pad_state;
extern float g_list_menu_input_threshold __attribute__((sda));
extern float square_root(float);
extern float fast_arc_tan(float, float);

#define RANGES (*(float (**)[2])(object + 0x144))

/* Picks a menu entry by direction and returns its index (-1 for none). The left stick's angle is
   matched against the table of angle ranges at +0x144 (a range may wrap through +/-pi or zero);
   otherwise the d-pad picks entry 3, 1, 2 or 0. A change blocks further input for 10 frames. */
int UpdateDirectionSelection(char *object)
{
    float stick_x, stick_y, stick_length, stick_angle;
    char *pad;
    int old_selection, i;
    unsigned int buttons;

    if (--*(int *)(object + 0x154) < 0)
        *(int *)(object + 0x154) = 0;
    if (*(int *)(object + 0x154) == 0) {
        pad = (char *)&g_pad_state;
        stick_x = *(float *)(pad + 0x148);
        stick_y = *(float *)(pad + 0x14C);
        stick_length = square_root(stick_x*stick_x + stick_y*stick_y);
        if (stick_length != 0.0f) {
            stick_x /= stick_length;
            stick_y /= stick_length;
        }
        stick_angle = fast_arc_tan(stick_x, stick_y);
        i = 0;
        if (*(int *)(object + 0x150) == 0)
            *(int *)(object + 0x14C) = -1;
        old_selection = *(int *)(object + 0x14C);
        if (stick_length > g_list_menu_input_threshold) {
            while (RANGES[i][0] != 0.0f || RANGES[i][1] != 0.0f) {
                if ((RANGES[i][0] < 0.0f) != (RANGES[i][1] >= 0.0f)) {
                    if (RANGES[i][0] <= stick_angle && stick_angle < RANGES[i][1]) {
                        *(int *)(object + 0x14C) = i;
                        *(int *)(object + 0x150) = 1;
                        break;
                    }
                } else if (RANGES[i][1] < 0.0f) {
                    if ((RANGES[i][0] <= stick_angle && stick_angle <= 3.15916f) ||
                        (-3.15916f <= stick_angle && stick_angle < RANGES[i][1])) {
                        *(int *)(object + 0x14C) = i;
                        *(int *)(object + 0x150) = 1;
                        break;
                    }
                } else {
                    if ((RANGES[i][0] <= stick_angle && stick_angle < 0.0f) ||
                        (0.0f <= stick_angle && stick_angle < RANGES[i][1])) {
                        *(int *)(object + 0x14C) = i;
                        *(int *)(object + 0x150) = 1;
                        break;
                    }
                }
                ++i;
            }
        } else {
            buttons = *(unsigned int *)(pad + 0x1C0);
            if (buttons & 0x1000) {
                *(int *)(object + 0x14C) = 3;
                *(int *)(object + 0x150) = 1;
            } else if (buttons & 0x4000) {
                *(int *)(object + 0x14C) = 1;
                *(int *)(object + 0x150) = 1;
            } else if (buttons & 0x8000) {
                *(int *)(object + 0x14C) = 2;
                *(int *)(object + 0x150) = 1;
            } else if (buttons & 0x2000) {
                *(int *)(object + 0x14C) = 0;
                *(int *)(object + 0x150) = 1;
            }
        }
        if (old_selection != *(int *)(object + 0x14C))
            *(int *)(object + 0x154) = 10;
    }
    return *(int *)(object + 0x14C);
}
