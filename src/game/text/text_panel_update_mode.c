#include "include_asm.h"
#include "names.h"

extern void text_panel_update_fade(char *a0);

extern void func_L00_0042E388_1(char *a0);

extern void func_L00_0042E138_1(char *a0);

extern char *func_L00_0042BAD0_10(void *p);

extern char *func_L00_0042C290_10(void *p);

extern void func_00336320_1(char *a);

extern void func_00336A78_1(char *a);

/* Returns early when a float field reached through a two-level pointer chain is exactly zero; otherwise dispatches on an integer state (0 or 2 selects one of two callees) and then always calls a third callee with the same object pointer. */
/* Updates a text panel each frame according to its mode, unless it is hidden. */
void text_panel_update_mode(char *panel)
{
    if (*(float *)(*(int *)(panel + 4)) == 0.0f)
        return;

    switch (*(int *)(panel + 456))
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
void ui_nop_d(char *object)
{
}

/* func_00338F58 is matched in 00338F58.c. */

/* Initialises eight sub-objects at byte offsets 8, 84, 160, 236 (step 76) and 312, 384, 456, 528 (step 72) of the argument with two different helpers and returns the argument. */
/* Sets up the eight text parts of the mission screen and returns the screen. */
void *mission_screen_init_parts(char *screen)
{
    func_L00_0042BAD0_10(screen + 8);
    func_L00_0042BAD0_10(screen + 84);
    func_L00_0042BAD0_10(screen + 160);
    func_L00_0042BAD0_10(screen + 236);
    func_L00_0042C290_10(screen + 312);
    func_L00_0042C290_10(screen + 384);
    func_L00_0042C290_10(screen + 456);
    func_L00_0042C290_10(screen + 528);
    return screen;
}


/* func_00339078 is defined in 00339078-g16.c. */

typedef struct { float x, y; } Float2;

typedef struct {
    char pad[0x1C8];
    unsigned short count;
    unsigned short unused;
    unsigned int maximum;
    unsigned int levels;
} Statistics;

extern void object_set_first_float4(void *, float, float, float, float);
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
int mission_screen_place_parts(char *screen)
{
    Float2 picture0_offset = {0.0f, 0.0f};
    Float2 picture2_offset = {0.0f, 0.0f};
    Float2 picture3_offset = {0.0f, 0.0f};
    Float2 picture1_offset = {0.0f, 0.0f};
    Float2 text0_offset = g_mission_screen_first_text_offset;
    Float2 text1_offset = g_mission_screen_second_text_offset;
    Float2 text2_offset = g_mission_screen_third_text_offset;

    object_set_first_float4(screen + 8, picture0_offset.x + (*(float **)(screen + 4))[0], picture0_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x54, picture1_offset.x + (*(float **)(screen + 4))[0], picture1_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0xA0, picture2_offset.x + (*(float **)(screen + 4))[0], picture2_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0xEC, picture3_offset.x + (*(float **)(screen + 4))[0], picture3_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x138, text0_offset.x + (*(float **)(screen + 4))[0], text0_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x180, text1_offset.x + (*(float **)(screen + 4))[0], text1_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    object_set_first_float4(screen + 0x1C8, text2_offset.x + (*(float **)(screen + 4))[0], text2_offset.y + (*(float **)(screen + 4))[1], 0.0f, 0.0f);
    text_format_location_name(screen + 0x258, g_selected_map_index);
    if (g_game_time >= 11) {
        if (g_progress_statistics.count < 0xffff) g_progress_statistics.count++;
    }
    if (g_frame_counter > g_progress_statistics.maximum) g_progress_statistics.maximum = g_frame_counter;
    g_progress_statistics.levels = (g_progress_statistics.levels | (1u << g_current_map_index)) | 0x80000000u;
    return 0;
}

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
/* Draws the seven text parts of the mission screen, if it is visible. */
void mission_screen_draw_parts(char *screen)
{
    if (*(int *)(screen + 664) == 0)
        return;
    func_00336320_1(screen + 8);
    func_00336320_1(screen + 84);
    func_00336320_1(screen + 160);
    func_00336320_1(screen + 236);
    func_00336A78_1(screen + 312);
    func_00336A78_1(screen + 384);
    func_00336A78_1(screen + 456);
}

/* Shuts down the mission screen's parts and returns the screen. */
char *mission_screen_shutdown(char *screen)
{
    extern int prompt_bar_destroy(void *);
    extern void *object_construct_derived_a(void *);
    prompt_bar_destroy(screen + 8);
    object_construct_derived_a(screen + 0x2A8);
    return screen;
}
