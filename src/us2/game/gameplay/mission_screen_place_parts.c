#include "common.h"
#include "structs/ui_us2.h"

typedef struct { float x, y; } Float2;
typedef struct {
    char pad[0x1C8];
    unsigned short count;
    unsigned short unused;
    unsigned int maximum;
    unsigned int levels;
} Statistics;
extern void widget_set_position(void *, float, float, float, float);
extern char *text_format_location_name(void *, int);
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
int mission_screen_place_parts_us2(UiMissionScreen *a0)
{
    Float2 z0 = {0.0f, 0.0f};
    Float2 z1 = {0.0f, 0.0f};
    Float2 z2 = {0.0f, 0.0f};
    Float2 z3 = {0.0f, 0.0f};
    Float2 g0 = g_mission_screen_first_text_offset;
    Float2 g1 = g_mission_screen_second_text_offset;
    Float2 g2 = g_mission_screen_third_text_offset;

    widget_set_position(a0->sprites, z0.x + (a0->position)[0], z0.y + (a0->position)[1], 0.0f, 0.0f);
    widget_set_position(&a0->sprites[1], z3.x + (a0->position)[0], z3.y + (a0->position)[1], 0.0f, 0.0f);
    widget_set_position(&a0->sprites[2], z1.x + (a0->position)[0], z1.y + (a0->position)[1], 0.0f, 0.0f);
    widget_set_position(&a0->sprites[3], z2.x + (a0->position)[0], z2.y + (a0->position)[1], 0.0f, 0.0f);
    widget_set_position(a0->labels, g0.x + (a0->position)[0], g0.y + (a0->position)[1], 0.0f, 0.0f);
    widget_set_position(&a0->labels[1], g1.x + (a0->position)[0], g1.y + (a0->position)[1], 0.0f, 0.0f);
    widget_set_position(&a0->labels[2], g2.x + (a0->position)[0], g2.y + (a0->position)[1], 0.0f, 0.0f);
    text_format_location_name(a0->name, g_selected_map_index);
    if (g_game_time >= 11) {
        if (g_progress_statistics.count < 0xffff) g_progress_statistics.count++;
    }
    if (g_frame_counter > g_progress_statistics.maximum) g_progress_statistics.maximum = g_frame_counter;
    g_progress_statistics.levels = (g_progress_statistics.levels | (1u << g_current_map_index)) | 0x80000000u;
    return 0;
}

