#include "common.h"
#include "structs/hud.h"
#include "vector_math.h"
#include "game/gameplay.h"

/* Starts a counter element: shows it for 180 frames and sets up its counter values. */
void hud_init_counter_element_pal(HudElement *element) { element->timer = 0xB4; element->anim.x_offset = 0; element->anim.y_offset = 0; hud_init_counter_values(element); }

extern int hud_pick_anim_frame_pal(void *);

/* Moves the shown counter value toward the real one and fades the element in and out (PAL: 50 Hz timings). */
void hud_update_counter_element_pal(HudElement *element)
{
    unsigned char *fadeBytes = element->fade;
    int delta, limit, step;
    if (element->value) {
        int value = *element->value;
        if (value < 0) value = 0;
        element->target = value;
        if (element->max < value) element->target = element->max;
    }
    if (element->shown != element->target) {
        element->timer = 150;
        if (element->slide >= 24) {
            delta = __builtin_abs(element->shown - element->target);
            if (delta) {
                step = FloatToInt(square_root(IntToFloat(delta) * 0.04f) * 5.0f);
                limit = delta / 4;
                if (step < limit) step = limit;
                if (step > 121) step = 121;
                else if (step < 1) step = 1;
                fadeBytes[3] += step;
                if (fadeBytes[3] >= 3) {
                    step = fadeBytes[3] / 2;
                    if (element->target < element->shown) element->shown -= step;
                    else element->shown += step;
                    fadeBytes[3] -= step * 2;
                }
            }
        }
    }
    if (element->timer >= 4) {
        if (fadeBytes[0] < 7) fadeBytes[0]++;
        else if (fadeBytes[1] < 7) fadeBytes[1]++;
    } else {
        if (fadeBytes[1] != 0 || fadeBytes[0] != 0) element->slide = 1;
        {
            int fade = fadeBytes[1];
            if (fade) fadeBytes[1] = fade - 1;
            else {
                if (fadeBytes[0]) fadeBytes[0]--;
            }
        }
    }
    hud_pick_anim_frame_pal((char *)element + 0x40);
}
