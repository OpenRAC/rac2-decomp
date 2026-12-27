#include "common.h"
#include "structs/hud.h"
#include "enums/game_mode.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/subtitle_state.h"
#include "globals/subtitle_entry.h"

extern int g_current_game_mode;
extern HudState g_hud_state __attribute__((section(".sdata")));
extern HudElement g_hud_elements[];

/* The subtitle counters are small data reached through $gp in retail, so this unit is -G8. */
extern int g_subtitle_y_by_video_mode[2] __attribute__((sda));

extern SubtitleState g_subtitle_state;
extern SubtitleEntry *g_subtitle_entries;
extern unsigned short g_subtitles_option;
extern int g_screen_height;
extern int g_is_pal_video;

/* Seeds the subtitle renderer's state from the current text entry and its font metrics. */
void subtitle_init_state(void)
{
    unsigned short metrics[12];
    int textId;
    int screenHeight;

    g_subtitle_state.state = 1;
    g_subtitle_state.timer = 0;
    if (g_subtitles_option != 0)
        snd_play_from_global_bank(0, 1, 0);
    textId = g_subtitle_entries[g_subtitle_state.entry].text;
    FontSetWindow(metrics, 0xF0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, 0x10, 7);
    text_draw_window_medium(metrics, 0x80FFA888LL, textId, -1);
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

extern char *g_moby_pool_start_current __attribute__((sda));
extern int g_moby_context_state __attribute__((sda));
extern char *g_moby_pool_start;
extern char *g_moby_pool_end;
extern int g_moby_pool_last;
extern int g_moby_memory_end;
extern char *g_moby_context_first;
extern char *g_moby_context_second;
extern int g_moby_context_third;
extern int g_moby_context_fourth;

/* Switches between two saved sets of buffer pointers when the requested index differs from the current one. */
void select_moby_context(int requested)
{
    int state = g_moby_context_state;
    if (requested != state) {
        char *first;
        char *second;
        int third, fourth, active_fourth;
        char *active_first = g_moby_pool_start_current;
        requested = state ^ 1;
        first = *(char *volatile *)&g_moby_context_first;
        *(char *volatile *)&g_moby_context_first = active_first;
        active_first = *(char *volatile *)&g_moby_pool_end;
        second = *(char *volatile *)&g_moby_context_second;
        *(char *volatile *)&g_moby_context_second = active_first;
        active_first = (char *)g_moby_pool_last;
        third = *(volatile int *)&g_moby_context_third;
        active_fourth = *(volatile int *)&g_moby_memory_end;
        fourth = *(volatile int *)&g_moby_context_fourth;
        *(volatile int *)&g_moby_context_state = requested;
        *(char *volatile *)&g_moby_pool_start = first;
        *(char *volatile *)&g_moby_pool_end = second;
        g_moby_pool_last = third;
        g_moby_context_third = (int)active_first;
        g_moby_memory_end = fourth;
        g_moby_context_fourth = active_fourth;
    }
}

/* Sets up a HUD slot with a new item and its parameters. Returns the slot serial number, unchanged if nothing differs. */
int hud_set_slot_contents(int slot, int icon, HudElementFunc init, HudElementFunc update, HudElementFunc draw, s32 *value, int max)
{
    int index = slot & HUD_SLOT_BITS;
    HudElement *element = &g_hud_elements[index];
    int flags = slot & HUD_FLAG_BITS;
    int refresh;
    int serial;
    if (g_current_game_mode == GAME_MODE_VENDOR && index != 2 && index != 0) return 0;
    if (element->next_value == value && element->next_max == max &&
        element->next_icon == icon && element->next_flags == flags &&
        element->next_init == init && element->next_update == update &&
        element->next_draw == draw) return element->id;
    serial = g_hud_state.next_id;
    element->next_value = value;
    refresh = flags & element->flags;
    element->id = serial;
    refresh &= HUD_SWAP_AT_ONCE;
    serial++;
    element->next_max = max;
    element->next_icon = icon;
    element->next_init = init;
    element->next_update = update;
    element->next_draw = draw;
    g_hud_state.next_id = serial;
    element->pending = 1;
    element->next_flags = flags;
    element->timer = 0;
    *(int *)element->fade = 0;
    if (refresh) hud_finish_element_setup(element);
    return element->id;
}
