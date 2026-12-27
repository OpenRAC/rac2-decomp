#include "common.h"
#include "structs/ui_us2.h"

/* controls_screen_update_us2, the USA v2.00 copy of controls_screen_update: the same C, where template sibling controls_screen_update_l00_us2; rename-macro prompt_bar_update becomes prompt_bar_update_us2; rename g_vibration_option becomes D_US2_001A7BBA; rename g_quick_select_pauses becomes D_US2_001A7BBB. */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
/* makes two float-binding calls, then toggles one of two global flag bytes selected by an object field and returns bit 6 of the flag word */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
/* resets a sub-object, applies a two-float transform, and when bit 6 of flags is set and an int field is zero calls a mode setter and toggles a global byte */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
extern void prompt_bar_update(char *p);
extern void prompt_bar_set_position(char *p, float a, float b);
extern unsigned char g_option_toggles[] __attribute__((sda));

/* Updates a two-toggle menu: up/down changes the selected row and confirm flips that row's option byte. (USA v2.00) */
int controls_screen_update_us2(UiToggleScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    float *vec;
    int value;

    prompt_bar_update(child);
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
    } else if (flags & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (object->selected) {
        case 0:
            g_option_toggles[2] = g_option_toggles[2] == 0;
            break;
        case 1:
            g_option_toggles[3] = g_option_toggles[3] == 0;
            break;
        }
    }
    return (flags >> 6) & 1;
}
