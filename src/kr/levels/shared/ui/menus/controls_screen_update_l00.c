#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"

extern void prompt_bar_update_kr(struct UiPromptBar *object);
extern void prompt_bar_set_position_l00(void *position, float, float y);
extern volatile unsigned char g_vibration_option __attribute__((sda));
extern unsigned char g_quick_select_pauses __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *position;
} ControlsScreenUpdatePage;

/* Updates the option page, handles left/right and cross presses, and toggles one of two option bytes; returns bit 6 of the buttons. */
int controls_screen_update_l00_kr(ControlsScreenUpdatePage *page, int buttons)
{
    char *prompt_bar = (u8 *)page + 8;
    float *position;
    int row;

    prompt_bar_update_kr(prompt_bar);
    position = page->position;
    prompt_bar_set_position_l00(prompt_bar, position[0], position[1]);
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->unk_2D8;
        page->unk_2D8 = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->unk_2D8;
        page->unk_2D8 = (row + 1) % 2;
    } else if (buttons & (PAD_CROSS | PAD_CIRCLE)) {
        snd_play_from_global_bank(4, 0, 0);
        switch (page->unk_2D8) {
        case 0:
            g_vibration_option = g_vibration_option == 0;
            break;
        case 1:
            g_quick_select_pauses = g_quick_select_pauses == 0;
            break;
        }
    }
    return (buttons & (PAD_CROSS | PAD_CIRCLE)) != 0;
}
