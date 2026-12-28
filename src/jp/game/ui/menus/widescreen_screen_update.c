#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"

extern void prompt_bar_update_jp(char *p);
extern void prompt_bar_set_position(char *p, float x, float y);
extern unsigned char g_display_mode_flag;

/* Handles input for the on/off option menu and flips the option on confirm. */
int widescreen_screen_update_jp(UiToggleScreen *object, int mask)
{
    float *anchor;

    prompt_bar_update_jp(&object->prompts);
    anchor = object->position;
    prompt_bar_set_position(&object->prompts, anchor[0], anchor[1]);
    if ((mask & 0x60) != 0 && object->selected == 0) {
        g_display_mode_flag = g_display_mode_flag == 0;
        snd_play_from_global_bank(4, 0, 0);
        UpdateViewContext();
    }
    return (mask & (PAD_CROSS | PAD_CIRCLE)) != 0;
}
