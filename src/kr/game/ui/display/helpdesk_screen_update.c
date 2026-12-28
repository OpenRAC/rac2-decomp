#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/camera.h"

extern void prompt_bar_update_kr(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);

extern void prompt_bar_set_position(char *p, float a, float b);
extern volatile unsigned char g_toggle_option_a __attribute__((sda));
extern unsigned char g_subtitles_option __attribute__((sda));

/* Updates the two-toggle menu: up/down changes the selected row and confirm flips that row's option byte. */
int helpdesk_screen_update_kr(UiToggleScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    float *vec;
    int value;

    prompt_bar_update_kr(child);
    vec = object->position;
    prompt_bar_set_position(child, vec[0], vec[1]);
    if (flags & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        value = object->selected;
        object->selected = (value + 1) % 2;
    } else if (flags & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        value = object->selected;
        object->selected = (value + 1) % 2;
    } else if (flags & (PAD_CROSS | PAD_CIRCLE)) {
        snd_play_from_global_bank(4, 0, 0);
        switch (object->selected) {
        case 0:
            g_toggle_option_a = g_toggle_option_a == 0;
            break;
        case 1:
            g_subtitles_option = g_subtitles_option == 0;
            break;
        }
    }
    return (flags & (PAD_CROSS | PAD_CIRCLE)) != 0;
}

extern void prompt_bar_update_kr (char *object);
extern void prompt_bar_set_position (char *object, float x, float y);

extern void prompt_bar_set_position(char *, float, float);
