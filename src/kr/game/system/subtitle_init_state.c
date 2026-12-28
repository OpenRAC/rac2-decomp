#include "common.h"
#include "structs/hud.h"
#include "enums/game_mode.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/subtitle_state.h"
#include "globals/subtitle_entry.h"

extern void text_draw_window_small_kr(void *layout, u64 style, void *text, int length);
extern HudState g_hud_state __attribute__((section(".sdata")));

/* The subtitle counters are small data reached through $gp in retail, so this unit is -G8. */
extern int g_subtitle_y_by_video_mode[2] __attribute__((sda));

extern SubtitleState g_subtitle_state;
extern SubtitleEntry *g_subtitle_entries;
extern unsigned short g_subtitles_option;
extern int g_screen_height;
extern int g_is_pal_video;

/* Seeds the subtitle renderer's state from the current text entry and its font metrics. */
void subtitle_init_state_kr(void)
{
    unsigned short metrics[12];
    int textId;
    int screenHeight;

    g_subtitle_state.state = 1;
    g_subtitle_state.timer = 0;
    if (g_subtitles_option != 0)
        snd_play_from_global_bank(0, 1, 0);
    textId = g_subtitle_entries[g_subtitle_state.entry].text;
    FontSetWindow(metrics, 0xF0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, 0x13, 7);
    text_draw_window_small_kr(metrics, 0x80FFA888LL, textId, -1);
    g_subtitle_state.half_width = ((short)metrics[6] >> 1) + 10;
    g_subtitle_state.half_height = ((short)metrics[7] >> 1) + 5;
    g_subtitle_state.x = 0x100;
    g_subtitle_state.y = g_subtitle_y_by_video_mode[g_is_pal_video];
    g_subtitle_state.box_half_width = 8;
    g_subtitle_state.box_half_height = 8;
    g_subtitle_state.duration = 0;
    if (textId != 0)
        g_subtitle_state.duration = strlen(textId) * 7;
    screenHeight = g_screen_height;
    g_subtitle_state.y = screenHeight - 0x3C;
    if (screenHeight - 0xC < g_subtitle_state.y + g_subtitle_state.half_height) {
        int boxBottom = g_subtitle_state.half_height + 0xC;
        g_subtitle_state.y = screenHeight - boxBottom;
    }
}
