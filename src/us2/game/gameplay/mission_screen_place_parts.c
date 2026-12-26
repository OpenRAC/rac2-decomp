#include "common.h"
#include "structs/ui_us2.h"


/* Returns early when a float field reached through a two-level pointer chain is exactly zero; otherwise dispatches on an integer state (0 or 2 selects one of two callees) and then always calls a third callee with the same object pointer. */
/* func_00338F58 is matched in 00338F58.c. */

/* Initialises eight sub-objects at byte offsets 8, 84, 160, 236 (step 76) and 312, 384, 456, 528 (step 72) of the argument with two different helpers and returns the argument. */
/* func_00339078 is defined in 00339078-g16.c. */

typedef struct { float x, y; } Float2;

typedef struct {
    char pad[0x1C8];
    unsigned short count;
    unsigned short unused;
    unsigned int maximum;
    unsigned int levels;
} Statistics;

extern void widget_set_position(void *, float, float, float, float);
/* The retail callee hands a value back in v0; the declaration says so because v0
   then stays the call's return register and is not handed to the tail's reloads. */
extern char *text_format_location_name(void *, int);

/* The three position pairs live in the program's own data, so they have no address
   of their own: each program reads them from its own bytes. */
extern Float2 g_mission_screen_first_text_offset;
extern Float2 g_mission_screen_second_text_offset;
extern Float2 g_mission_screen_third_text_offset;

extern int g_game_time __attribute__((sda));
extern int g_selected_map_index;
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern Statistics g_progress_statistics;

/* Places the seven sub-objects of the argument at their world positions, hands the
   current level to the one at +0x258, and updates the statistics block: the visit
   count once the game time has reached 11, the highest level number seen and the
   bit of the level that was reached. */
int mission_screen_place_parts_us2(UiMissionScreen *screen)
{
    Float2 picture0_offset = {0.0f, 0.0f};
    Float2 picture2_offset = {0.0f, 0.0f};
    Float2 picture3_offset = {0.0f, 0.0f};
    Float2 picture1_offset = {0.0f, 0.0f};
    Float2 text0_offset = g_mission_screen_first_text_offset;
    Float2 text1_offset = g_mission_screen_second_text_offset;
    Float2 text2_offset = g_mission_screen_third_text_offset;

    widget_set_position(screen->sprites, picture0_offset.x + (screen->position)[0], picture0_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[1], picture1_offset.x + (screen->position)[0], picture1_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[2], picture2_offset.x + (screen->position)[0], picture2_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[3], picture3_offset.x + (screen->position)[0], picture3_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(screen->labels, text0_offset.x + (screen->position)[0], text0_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[1], text1_offset.x + (screen->position)[0], text1_offset.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[2], text2_offset.x + (screen->position)[0], text2_offset.y + (screen->position)[1], 0.0f, 0.0f);
    text_format_location_name(screen->name, g_selected_map_index);
    if (g_game_time >= 11) {
        if (g_progress_statistics.count < 0xffff) g_progress_statistics.count++;
    }
    if (g_frame_counter > g_progress_statistics.maximum) g_progress_statistics.maximum = g_frame_counter;
    g_progress_statistics.levels = (g_progress_statistics.levels | (1u << g_current_map_index)) | 0x80000000u;
    return 0;
}

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
