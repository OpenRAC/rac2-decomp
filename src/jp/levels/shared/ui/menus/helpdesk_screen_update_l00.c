#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"

extern void prompt_bar_update_jp(char *p);
extern void prompt_bar_set_position_l00(char *p, float a, float b);
extern volatile unsigned char g_toggle_option_a __attribute__((sda));
extern unsigned char g_subtitles_option __attribute__((sda));

/* makes two float-binding calls, then toggles one of two global flag bytes selected by an object field and returns bit 6 of the flag word */
int helpdesk_screen_update_l00_jp(UiToggleScreen *page, int buttons)
{
    UiPromptBar *prompt_bar = &page->prompts;
    float *vec;
    int row;

    prompt_bar_update_jp(prompt_bar);
    vec = page->position;
    prompt_bar_set_position_l00(prompt_bar, vec[0], vec[1]);
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & (PAD_CROSS | PAD_CIRCLE)) {
        snd_play_from_global_bank(4, 0, 0);
        switch (page->selected) {
        case 0:
            g_toggle_option_a = g_toggle_option_a == 0;
            break;
        case 1:
            g_subtitles_option = g_subtitles_option == 0;
            break;
        }
    }
    return (buttons & (PAD_CROSS | PAD_CIRCLE)) != 0;
}
