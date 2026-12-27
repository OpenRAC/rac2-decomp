#include "common.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"

extern unsigned char g_pal_toggle_flags[] __attribute__((sda));

/* Input handler for the toggle page: moves the selection with the d-pad and flips the selected PAL toggle flag on X. */
int controls_screen_update_l00_pal(char *page, int buttons)
{
    char *prompt_bar = (u8 *)page + 8;
    float *position;
    int row;

    prompt_bar_update(prompt_bar);
    position = *(float **)(page + 0x2DC);
    prompt_bar_set_position(prompt_bar, position[0], position[1]);
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        row = *(int *)(page + 0x2D8);
        *(int *)(page + 0x2D8) = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        row = *(int *)(page + 0x2D8);
        *(int *)(page + 0x2D8) = (row + 1) % 2;
    } else if (buttons & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (*(int *)(page + 0x2D8)) {
        case 0:
            g_pal_toggle_flags[2] = g_pal_toggle_flags[2] == 0;
            break;
        case 1:
            g_pal_toggle_flags[3] = g_pal_toggle_flags[3] == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}

