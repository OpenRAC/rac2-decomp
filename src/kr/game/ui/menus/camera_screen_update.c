#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"

extern void prompt_bar_update_kr(void *);

/* Handles input for the four option menu: moves the selection and changes the chosen option. */
int camera_screen_update_kr(UiToggleScreen *object, int pressed)
{
    UiPromptBar *prompt_bar = &object->prompts;
    unsigned int *invert_aim = (unsigned int *)0x1A7BAC;
    unsigned int *ship_steer = (unsigned int *)0x1A7BB0;
    int *control_mode = (int *)0x1A7BB4;
    unsigned char *display_mode = (unsigned char *)0x1A7BB9;
    float *anchor;
    int selected;

    prompt_bar_update_kr(prompt_bar);
    anchor = object->position;
    prompt_bar_set_position(prompt_bar, anchor[0], anchor[1]);
    if (pressed & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 3) % 4;
    } else if (pressed & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 1) % 4;
    } else if (pressed & (PAD_CROSS | PAD_CIRCLE)) {
        snd_play_from_global_bank(4, 0, 0);
        switch (object->selected) {
        case 0:
            *invert_aim = *invert_aim < 1;
            break;
        case 1:
            *ship_steer = *ship_steer < 1;
            break;
        case 2:
            *control_mode = (*control_mode + 1) % 3;
            break;
        case 3:
            *display_mode = *display_mode < 1;
            UpdateViewContext();
            break;
        }
    }
    return (pressed & (PAD_CROSS | PAD_CIRCLE)) != 0;
}

typedef struct { int ids[2]; } OptionPair;
typedef struct { int ids[3]; } OptionTriple;
extern OptionPair g_on_off_option_text __attribute__((section(".data")));
extern OptionPair g_on_off_text_ids __attribute__((section(".data")));
extern OptionTriple g_mode_option_text __attribute__((section(".data")));
