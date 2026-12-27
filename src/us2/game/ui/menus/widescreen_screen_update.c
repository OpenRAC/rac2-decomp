#include "common.h"
#include "structs/ui_us2.h"
#include "game/gameplay.h"

extern void prompt_bar_update(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);
extern unsigned char g_display_mode_flag;

/* Handles input for the on/off option menu and flips the option on confirm. */
int widescreen_screen_update_us2(UiToggleScreen *object, int mask)
{
    float *anchor;

    prompt_bar_update(&object->prompts);
    anchor = object->position;
    prompt_bar_set_position(&object->prompts, anchor[0], anchor[1]);
    if ((mask & 0x40) != 0 && object->selected == 0) {
        g_display_mode_flag = g_display_mode_flag == 0;
        snd_play_from_global_bank(4, 0, 0);
        UpdateViewContext();
    }
    return (mask >> 6) & 1;
}
