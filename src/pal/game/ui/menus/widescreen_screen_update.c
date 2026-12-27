#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"

extern void prompt_bar_set_texts_pal(void *, char *, char *, char *);
extern void prompt_bar_update_pal(char *p);
extern unsigned char g_display_mode_flag;

/* widescreen_screen_update_pal, the PAL copy of widescreen_screen_update: the same C, with the three-string setup added. */
int widescreen_screen_update_pal(UiToggleScreen *object, int mask)
{
    float *position;
    UiPromptBar *child;
    char *text, *second;

    child = &object->prompts;
    text = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(child);
    position = object->position;
    prompt_bar_set_position(child, position[0], position[1]);
    if ((mask & 0x40) != 0 && object->selected == 0) {
        g_display_mode_flag = g_display_mode_flag == 0;
        snd_play_from_global_bank(4, 0, 0);
        UpdateViewContext();
    }
    return (mask >> 6) & 1;
}
