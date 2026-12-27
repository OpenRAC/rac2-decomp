#include "common.h"
#include "structs/vector.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/particles.h"
#include "structs/usage_stat.h"

extern void func_L00_0042E388_1(char *a0); /* ui_nop_c_l00. KEPT: the main program calls it at one address, which some levels do not share. */

extern void func_L00_0042E138_1(char *a0); /* ui_nop_b_l00. KEPT: the same */

extern char *sprite_construct_l00(void *p);

extern char *label_construct_l00(void *p);

/* Returns early when a float field reached through a two-level pointer chain is exactly zero; otherwise dispatches on an integer state (0 or 2 selects one of two callees) and then always calls a third callee with the same object pointer. */
/* Updates a text panel each frame according to its mode, unless it is hidden. */
void text_panel_update_mode(UiTextBox *panel)
{
    if (*(float *)((int)panel->fade) == 0.0f)
        return;

    switch (panel->mode)
    {
    case 0:
        text_panel_update_fade(panel);
        break;
    case 2:
        func_L00_0042E388_1(panel);
        break;
    }

    func_L00_0042E138_1(panel);
}

/* Does nothing. */
void ui_nop_d(UiTextBox *object)
{
}

/* Initialises eight sub-objects at byte offsets 8, 84, 160, 236 (step 76) and 312, 384, 456, 528 (step 72) of the argument with two different helpers and returns the argument. */
/* Sets up the eight text parts of the mission screen and returns the screen. */
void *mission_screen_construct(UiMissionScreen *screen)
{
    sprite_construct_l00(screen->sprites);
    sprite_construct_l00(&screen->sprites[1]);
    sprite_construct_l00(&screen->sprites[2]);
    sprite_construct_l00(&screen->sprites[3]);
    label_construct_l00(screen->labels);
    label_construct_l00(&screen->labels[1]);
    label_construct_l00(&screen->labels[2]);
    label_construct_l00(&screen->labels[3]);
    return screen;
}

/* The retail callee hands a value back in v0; the declaration says so because v0
   then stays the call's return register and is not handed to the tail's reloads. */

/* The three position pairs live in the program's own data, so they have no address
   of their own: each program reads them from its own bytes. */
extern Vec2f g_mission_screen_first_text_offset;
extern Vec2f g_mission_screen_second_text_offset;
extern Vec2f g_mission_screen_third_text_offset;

extern int g_level_frame_count __attribute__((sda));
extern int g_selected_map_index;
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern UsageStat g_progress_statistics[];

/* Places the seven sub-objects of the argument at their world positions, hands the
   current level to the one at +0x258, and updates the statistics block: the visit
   count once the game time has reached 11, the highest level number seen and the
   bit of the level that was reached. */
int mission_screen_place_parts(UiMissionScreen *screen)
{
    Vec2f picture0_offset = {0.0f, 0.0f};
    Vec2f picture2_offset = {0.0f, 0.0f};
    Vec2f picture3_offset = {0.0f, 0.0f};
    Vec2f picture1_offset = {0.0f, 0.0f};
    Vec2f text0_offset = g_mission_screen_first_text_offset;
    Vec2f text1_offset = g_mission_screen_second_text_offset;
    Vec2f text2_offset = g_mission_screen_third_text_offset;

    widget_set_position(screen->sprites, picture0_offset.x + screen->position[0], picture0_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[1], picture1_offset.x + screen->position[0], picture1_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[2], picture2_offset.x + screen->position[0], picture2_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[3], picture3_offset.x + screen->position[0], picture3_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(screen->labels, text0_offset.x + screen->position[0], text0_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[1], text1_offset.x + screen->position[0], text1_offset.y + screen->position[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[2], text2_offset.x + screen->position[0], text2_offset.y + screen->position[1], 0.0f, 0.0f);
    text_format_location_name(screen->name, g_selected_map_index);
    if (g_level_frame_count >= 11) {
        if (g_progress_statistics[38].count < 0xffff) g_progress_statistics[38].count++;
    }
    if (g_frame_counter > g_progress_statistics[38].last_time) g_progress_statistics[38].last_time = g_frame_counter;
    g_progress_statistics[38].level_mask = (g_progress_statistics[38].level_mask | (1 << g_current_map_index)) | 0x80000000;
    return 0;
}

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
/* Draws the seven text parts of the mission screen, if it is visible. */
void mission_screen_draw_parts(UiMissionScreen *screen)
{
    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw(screen->labels);
    label_draw(&screen->labels[1]);
    label_draw(&screen->labels[2]);
}

/* Shuts down the mission screen's parts and returns the screen. */
char *popup_construct(UiPopup *screen)
{
    prompt_bar_construct(&screen->prompts);
    sprite_construct(&screen->highlight);
    return screen;
}
