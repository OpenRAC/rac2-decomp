#include "common.h"
#include "structs/ui_pal.h"

/* controls_screen_update_pal, the PAL copy of controls_screen_update: the same C, where template sibling helpdesk_screen_update_l00_pal; rename-macro prompt_bar_update becomes prompt_bar_update_pal; rename g_toggle_option_a becomes g_pal_language_flag_a; rename g_subtitles_option becomes g_pal_language_flag_b. */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
extern void prompt_bar_update(char *p);
extern void prompt_bar_set_position(char *p, float a, float b);
extern unsigned char g_pal_toggle_flags[] __attribute__((sda));

/* Updates a menu with two on/off options: the left and right buttons switch the selected option and the cross button flips it (PAL: option flags in g_pal_toggle_flags). */
int controls_screen_update_pal(UiToggleScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    float *position;
    int value;

    prompt_bar_update(child);
    position = object->position;
    prompt_bar_set_position(child, position[0], position[1]);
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
            g_pal_toggle_flags[2] = g_pal_toggle_flags[2] == 0;
            break;
        case 1:
            g_pal_toggle_flags[3] = g_pal_toggle_flags[3] == 0;
            break;
        }
    }
    return (flags >> 6) & 1;
}
