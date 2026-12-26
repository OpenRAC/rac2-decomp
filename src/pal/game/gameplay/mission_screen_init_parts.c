#include "common.h"
#include "structs/ui_pal.h"

extern void *sprite_construct(void *p);
extern char *label_construct(void *p);

/* func_00338F58 is matched in 00338F58.c. */

/* Initialises eight sub-objects at byte offsets 8, 84, 160, 236 (step 76) and 312, 384, 456, 528 (step 72) of the argument with two different helpers and returns the argument. */
void *mission_screen_construct_pal(UiMissionScreen *screen)
{
    sprite_construct(screen->sprites);
    sprite_construct(&screen->sprites[1]);
    sprite_construct(&screen->sprites[2]);
    sprite_construct(&screen->sprites[3]);
    label_construct(screen->labels);
    label_construct(&screen->labels[1]);
    label_construct(&screen->labels[2]);
    label_construct(&screen->labels[3]);
    return screen;
}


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

/* func_PAL_0033B218, the PAL copy of func_00339320: the same C, where the widgets from +0x180 sit 0x10 and 0x20 further on,
   the object at +0x258 is at +0x298, and the highest level time is scaled to 50 Hz before it is compared and kept. */
int mission_screen_place_parts_pal(UiMissionScreen *screen)
{
    Float2 z0 = {0.0f, 0.0f};
    Float2 z1 = {0.0f, 0.0f};
    Float2 z2 = {0.0f, 0.0f};
    Float2 z3 = {0.0f, 0.0f};
    Float2 g0 = g_mission_screen_first_text_offset;
    Float2 g1 = g_mission_screen_second_text_offset;
    Float2 g2 = g_mission_screen_third_text_offset;

    widget_set_position(screen->sprites, z0.x + (screen->position)[0], z0.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[1], z3.x + (screen->position)[0], z3.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[2], z1.x + (screen->position)[0], z1.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->sprites[3], z2.x + (screen->position)[0], z2.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(screen->labels, g0.x + (screen->position)[0], g0.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[1], g1.x + (screen->position)[0], g1.y + (screen->position)[1], 0.0f, 0.0f);
    widget_set_position(&screen->labels[2], g2.x + (screen->position)[0], g2.y + (screen->position)[1], 0.0f, 0.0f);
    text_format_location_name(screen->name, g_selected_map_index);
    if (g_game_time >= 11) {
        if (g_progress_statistics.count < 0xffff) g_progress_statistics.count++;
    }
    if (((int)g_frame_counter * 5 + 2) / 6 > g_progress_statistics.maximum) g_progress_statistics.maximum = ((int)g_frame_counter * 5 + 2) / 6;
    g_progress_statistics.levels = (g_progress_statistics.levels | (1u << g_current_map_index)) | 0x80000000u;
    return 0;
}

extern void sprite_draw(char *a);
extern void label_draw_pal(char *a);

/* early-returns when a 32-bit field is zero, otherwise calls one helper four times and another three times with fixed byte offsets off the argument pointer. */
void mission_screen_draw_parts_pal(UiMissionScreen *screen)
{
    if (screen->enabled == 0)
        return;
    sprite_draw(screen->sprites);
    sprite_draw(&screen->sprites[1]);
    sprite_draw(&screen->sprites[2]);
    sprite_draw(&screen->sprites[3]);
    label_draw_pal(screen->labels);
    label_draw_pal(&screen->labels[1]);
    label_draw_pal(&screen->labels[2]);
}




void popup_set_flag_on_pal(UiPopup *a0) {s32 v=1;a0->flag=v;}

extern void prompt_bar_set_texts_enabled(unsigned char *owner, int value);

void popup_set_box_value_pal(UiPopup *owner, int value)
{
    prompt_bar_set_texts_enabled(&owner->prompts, value);
}

/* Measured target: byte-identical across all 27 levels. */
void popup_set_row_pal(UiPopup *a0, s32 a1) { a0->row = a1; }

extern char *func_00288FB8_3(int);
extern void prompt_bar_set_texts(char *, int, int, int);
extern void prompt_bar_set_spacing(char *, float);

/* Calls a one-argument helper three times with three fixed small integers, passes the three results and a pointer plus 8 to a four-argument helper, calls a two-argument helper with the same address and 0.0f, then clears the word at offset 764. */
void popup_init_texts_hidden_pal(UiPopup *p)
{
    int first = func_00288FB8_3(2991);
    int second = func_00288FB8_3(2989);

    prompt_bar_set_texts(&p->prompts, first, second, func_00288FB8_3(2912));
    prompt_bar_set_spacing(&p->prompts, 0.0f);
    p->unk_2FC = 0;
}



extern char *func_L00_0042BAD0_1(char *object);
extern char *func_L00_0042C290_1(char *object);

/* calls two one-argument functions on a sequence of sub-objects of the argument (four at 8..236 stride 76, nine at 312..888 stride 72) and returns the argument */
char *list_screen_construct_pal(UiListScreen *object)
{
    func_L00_0042BAD0_1(object->sprites);
    func_L00_0042BAD0_1(&object->sprites[1]);
    func_L00_0042BAD0_1(&object->sprites[2]);
    func_L00_0042BAD0_1(&object->sprites[3]);
    func_L00_0042C290_1(object->labels);
    func_L00_0042C290_1(&object->labels[1]);
    func_L00_0042C290_1(&object->labels[2]);
    func_L00_0042C290_1(&object->labels[3]);
    func_L00_0042C290_1(&object->labels[4]);
    func_L00_0042C290_1(&object->labels[5]);
    func_L00_0042C290_1(&object->labels[6]);
    func_L00_0042C290_1(&object->labels[7]);
    func_L00_0042C290_1(&object->labels[8]);
    return object;
}

typedef struct {
    float x, y;
} Point2;

extern void *memset(void *, int, int);
extern void widget_set_scale(void *, float, float, float, float);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, int);
extern Point2 g_list_screen_title_pos, g_list_screen_list_pos, g_list_screen_prev_pos, g_list_screen_next_pos;
extern Point2 g_list_screen_scale __attribute__((sda));
extern Point2 D_001ADD00_gp __asm__("D_001ADD00__gp") __attribute__((section(".sdata")));
extern char g_map_overlay_state[];
extern int g_menu_text_id_table[];
extern char g_circle_menu_icon_data[];

/* func_PAL_0033BE50, the PAL copy of func_00339F28: the same C, where the six list widgets from
   +0x190 sit 0x58 apart instead of 0x48, and the scale pair is read directly at each call instead
   of through a stack copy. Retail reads its x through $gp and its y absolute, so x uses the
   measured GP view of the same address. */
int list_screen_layout_pal(UiListScreen *obj, int unused)
{
    Point2 z0, z1, z2, z3;
    Point2 title, list, prev, next;
    char *base;
    int index;

    memset(&z0, 0, 8);
    memset(&z1, 0, 8);
    memset(&z2, 0, 8);
    memset(&z3, 0, 8);
    title = g_list_screen_title_pos;
    list = g_list_screen_list_pos;
    prev = g_list_screen_prev_pos;
    next = g_list_screen_next_pos;
    widget_set_scale(&obj->labels[1], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[2], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[3], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[4], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[5], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_scale(&obj->labels[6], D_001ADD00_gp.x, g_list_screen_scale.y, 0.0f, 0.0f);
    widget_set_position(obj->sprites, z0.x + (obj->position)[0],
                  z0.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->sprites[1], z3.x + (obj->position)[0],
                  z3.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->sprites[2], z1.x + (obj->position)[0],
                  z1.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->sprites[3], z2.x + (obj->position)[0],
                  z2.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(obj->labels, title.x + (obj->position)[0],
                  title.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->labels[1], list.x + (obj->position)[0],
                  list.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->labels[2], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 18.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[3], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 36.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[4], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 54.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[5], list.x + (obj->position)[0],
                  list.y + (obj->position)[1] + 72.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[6], list.x + 8.0f + (obj->position)[0],
                  list.y + (obj->position)[1] + 90.0f, 0.0f, 0.0f);
    widget_set_position(&obj->labels[7], prev.x + (obj->position)[0],
                  prev.y + (obj->position)[1], 0.0f, 0.0f);
    widget_set_position(&obj->labels[8], next.x + (obj->position)[0],
                  next.y + (obj->position)[1], 0.0f, 0.0f);
    base = g_map_overlay_state;
    text_format_location_name(obj->text, *(int *)(base + 0x230));
    index = g_menu_text_id_table[*(int *)(base + 0x230) * 2 + 1];
    if (index >= 0)
        label_set_text(&obj->labels[8], GetLocalizedString(index));
    else
        label_set_text(&obj->labels[8], (int)g_circle_menu_icon_data);
    return 0;
}

extern void F8ad956d6_FUN_00336320(char *target);
extern void F8ad956d6_FUN_002FC560(int marker, int code);
extern void F8ad956d6_FUN_00295F60(int first, int second);
extern int F8ad956d6_FUN_002DAF68(char *target);
extern void F8ad956d6_FUN_00336A78(char *target);

/* Draws the list screen: panels, prompt-style effects and the nine text widgets, when active (PAL version). */
void list_screen_draw_pal(UiListScreen *object)
{
    UiListScreen *screen = object;

    if (screen->enabled == 0)
        return;
    F8ad956d6_FUN_00336320(screen->sprites);
    F8ad956d6_FUN_00336320(&screen->sprites[1]);
    F8ad956d6_FUN_002FC560(66, 68);
    F8ad956d6_FUN_002FC560(71, 11);
    F8ad956d6_FUN_00295F60(0, 1);
    F8ad956d6_FUN_002DAF68(0);
    F8ad956d6_FUN_00336320(&screen->sprites[2]);
    F8ad956d6_FUN_00336320(&screen->sprites[3]);
    F8ad956d6_FUN_00336A78(screen->labels);
    F8ad956d6_FUN_00336A78(&screen->labels[1]);
    F8ad956d6_FUN_00336A78(&screen->labels[2]);
    F8ad956d6_FUN_00336A78(&screen->labels[3]);
    F8ad956d6_FUN_00336A78(&screen->labels[4]);
    F8ad956d6_FUN_00336A78(&screen->labels[5]);
    F8ad956d6_FUN_00336A78(&screen->labels[6]);
    F8ad956d6_FUN_00336A78(&screen->labels[7]);
    F8ad956d6_FUN_00336A78(&screen->labels[8]);
}

