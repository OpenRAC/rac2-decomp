#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
extern void prompt_bar_update_jp(char *p);
extern void prompt_bar_set_position(char *p, float a, float b);
extern unsigned char g_language_settings[] __attribute__((sda));

/* Updates a two-toggle menu: up/down changes the selected row and confirm flips that row's option byte. */
int controls_screen_update_jp(UiToggleScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    float *vec;
    int value;

    prompt_bar_update_jp(child);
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
            g_language_settings[2] = g_language_settings[2] == 0;
            break;
        case 1:
            g_language_settings[3] = g_language_settings[3] == 0;
            break;
        }
    }
    return (flags & (PAD_CROSS | PAD_CIRCLE)) != 0;
}
