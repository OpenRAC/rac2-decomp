#include "names.h"
/* func_L22_003A5018 (3,008 bytes, levels 22 and 23): the HUD counters panel (gauges, counts,
 * hint text). Own unit: -O2 -G8 -ffunction-sections -g -frac2-sched-global-yield
 * (config/cflags.txt). In count 1, sched1 ties the colour load into a cross-block pseudo with
 * the argument setup a0 = text; retail issues the argument setup first, which the switch does on
 * such full ties (docs/build/compiler-notes.md). Landed under the owner's standard of
 * 12 November 2026; forced on for every USA v1.01 unit it changes 211 functions.
 */
#include "common.h"
#include "structs/moby.h"

extern u8 * g_hud_l22_sprite_base MACRO_ADDR;
extern int g_hud_label_mode MACRO_ADDR;
extern float g_hud_l22_scale MACRO_ADDR;
extern int g_ship_progress_count NOT_SDA;
extern int g_space_ship_max_health MACRO_ADDR;
extern int g_screen_width MACRO_ADDR;
typedef struct HudCounters {
    int unknown[2];
    int rightCount;
    int rightIcons;
    int unknown10[2];
    int leftCount;
    int leftIcons;
} HudCounters;
extern HudCounters g_ship_pickup_table NOT_SDA;
extern char g_str_hud_count_format[] NOT_SDA;
extern int g_pickup_message_kind MACRO_ADDR;
extern int g_pickup_message_amount MACRO_ADDR;
extern int g_pickup_message_timer MACRO_ADDR;
extern u64 g_hud_color_word_left MACRO_ADDR;
extern u64 g_hud_color_word_right MACRO_ADDR;
extern u8 *g_space_hud_ship_moby __attribute__((sda));
extern float g_space_hud_frame_x __attribute__((sda)), g_space_hud_frame_y __attribute__((sda));
extern u64 g_space_hud_progress_bar_color __attribute__((sda)), g_space_hud_health_bar_color __attribute__((sda));
extern int ref_L22_003A5018_05 __attribute__((sda));
extern float g_space_hud_hint_y_scale __attribute__((sda));
extern int g_space_hud_bar_anchor_width __attribute__((sda));
extern int g_space_hud_bar_anchor_height __attribute__((sda));
extern int g_space_hud_bar_anchor_x __attribute__((sda));
extern int g_space_hud_bar_anchor_y __attribute__((sda));
extern int g_space_hud_bar_height __attribute__((sda));
extern int g_space_hud_bar_width __attribute__((sda));
extern int g_space_hud_bar_inset __attribute__((sda));
extern int g_space_hud_gauge_icon_a_x __attribute__((sda));
extern int g_space_hud_gauge_icon_a_y __attribute__((sda));
extern int g_space_hud_gauge_icon_a_width __attribute__((sda));
extern int g_space_hud_gauge_icon_a_height __attribute__((sda));
extern int g_space_hud_gauge_icon_b_x __attribute__((sda));
extern int g_space_hud_gauge_icon_b_y __attribute__((sda));
extern int g_space_hud_gauge_icon_b_width __attribute__((sda));
extern int g_space_hud_gauge_icon_b_height __attribute__((sda));
extern int g_space_hud_counter_icon_a_x __attribute__((sda));
extern int g_space_hud_counter_icon_a_y __attribute__((sda));
extern int g_space_hud_counter_icon_a_width __attribute__((sda));
extern int g_space_hud_counter_icon_a_height __attribute__((sda));
extern int g_space_hud_counter_icon_b_x __attribute__((sda));
extern int g_space_hud_counter_icon_b_y __attribute__((sda));
extern int g_space_hud_counter_icon_b_width __attribute__((sda));
extern int g_space_hud_counter_icon_b_height __attribute__((sda));
extern int g_space_hud_count_color __attribute__((sda));
extern int g_space_hud_show_hint __attribute__((sda));
extern int g_space_hud_left_count_x __attribute__((sda));
extern int g_space_hud_left_count_y __attribute__((sda));
extern int g_space_hud_right_count_x __attribute__((sda));
extern int g_space_hud_right_count_y __attribute__((sda));
extern int g_space_hud_left_pickup_icon_x __attribute__((sda));
extern int g_space_hud_left_pickup_icon_y __attribute__((sda));
extern int g_space_hud_right_pickup_icon_x __attribute__((sda));
extern int g_space_hud_right_pickup_icon_y __attribute__((sda));
extern int g_space_hud_pickup_icon_width __attribute__((sda));
extern int g_space_hud_pickup_icon_height __attribute__((sda));
extern u8 g_hud_sprite_gradient[] SDATA(ref_L22_003A5018_42);
extern int g_space_hud_draw_counter __attribute__((sda));
extern int g_space_hud_pickup_icon_spacing __attribute__((sda));

extern void *table_find_by_id(void *, int);
extern void gfx_draw_scaled_object_two_axes(void *, unsigned int, float, float, float, float, float);
extern int GetIconFrame(int, int);
extern void hud_draw_sprite_gradient(void *, int, int, int, int, void *);
extern void gfx_draw_screen_rectangle(int, int, int, int, int, void *);
extern int sprintf(char *, char *, ...);
extern int func_001157AC(char *);
extern int text_draw_centered_medium(int, int, u64, char *, int);
extern char *GetLocalizedString(int);
extern int level_l00_call_module_handler_with_arg_9(int, int);
extern void resident_msg_box_init_localized(int, int, int);
extern int fast_dec_word_timer(void *);
extern void FontSetWindow(void *, int, int, int, int, int, int, int, int);
extern void level_forward_draw_args(void *, unsigned int, char *, int, int, int, int, char *, int, int);
extern void module_l00_call_handler_2(void);

extern int g_hud_label_mode;
/* Returns value times scale plus half, truncated to an integer. The handle and mode arguments
   only change a temporary that is then thrown away. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_label_mode;
    float scaled = value * scale + half;
    int coord = (int)scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return coord;
}

/* Converts a HUD coordinate to screen units: multiplies by the HUD scale and adds 0.5 before
   truncating, and in mode 1 also adds the given offset. */
static __inline__ int screen_coord(int mode, float value, float offset)
{
    float scaled = value * g_hud_l22_scale + 0.5f;

    if (mode == 1)
        return (int)(scaled + offset);
    return (int)scaled;
}

/* Draws the space combat HUD: the side gauges, health and shield bars, the two counters with their icons, and the hint box. */
int DrawSpaceCombatHud(void) {
    char text_buffer[64];
    char *text;
    union { u64 d[2]; u32 w[4]; } gradient_colors;
    u8 text_window[32];
    Moby *ship = g_space_hud_ship_moby;
    u8 *pvars = ship->pvars;
    int bar_y;
    int frame_one, icon_frame_one;
    int text_color;
    char *label, *hint;

    {
        void *sprite = (void *)(u32)table_find_by_id(g_hud_l22_sprite_base + 0x8710, 0xC3);
        float sy = (float)screen_coord(g_hud_label_mode, g_space_hud_frame_y, 3.0f);
        gfx_draw_scaled_object_two_axes(sprite, 0x60442D00, g_space_hud_frame_x, sy, 1.0f, 1.0f, 0.0f);
    }
    {
        void *sprite = (void *)(u32)table_find_by_id(g_hud_l22_sprite_base + 0x8710, 0xC4);
        float sy = (float)screen_coord(g_hud_label_mode, g_space_hud_frame_y, 3.0f);
        gfx_draw_scaled_object_two_axes(sprite, 0x60241700, g_space_hud_frame_x, sy, 1.0f, 1.0f, 0.0f);
    }
    {
        void *sprite = (void *)(u32)table_find_by_id(g_hud_l22_sprite_base + 0x8710, 0xC5);
        float sy = (float)screen_coord(g_hud_label_mode, g_space_hud_frame_y, 3.0f);
        gfx_draw_scaled_object_two_axes(sprite, 0x55F0C070, g_space_hud_frame_x, sy, 1.0f, 1.0f, 0.0f);
    }
    {
        void *sprite = (void *)(u32)table_find_by_id(g_hud_l22_sprite_base + 0x8710, 0xC3);
        float sy = (float)screen_coord(g_hud_label_mode, g_space_hud_frame_y, 3.0f);
        gfx_draw_scaled_object_two_axes(sprite, 0x60442D00, g_space_hud_frame_x, sy, -1.0f, 1.0f, 0.0f);
    }
    {
        void *sprite = (void *)(u32)table_find_by_id(g_hud_l22_sprite_base + 0x8710, 0xC4);
        float sy = (float)screen_coord(g_hud_label_mode, g_space_hud_frame_y, 3.0f);
        gfx_draw_scaled_object_two_axes(sprite, 0x60241700, g_space_hud_frame_x, sy, -1.0f, 1.0f, 0.0f);
    }
    {
        void *sprite = (void *)(u32)table_find_by_id(g_hud_l22_sprite_base + 0x8710, 0xC5);
        float sy = (float)screen_coord(g_hud_label_mode, g_space_hud_frame_y, 3.0f);
        gfx_draw_scaled_object_two_axes(sprite, 0x55F0C070, g_space_hud_frame_x, sy, -1.0f, 1.0f, 0.0f);
    }
    frame_one = 1;
    { void *sprite = (void *)(u32)GetIconFrame(0xEAA4, frame_one);
    hud_draw_sprite_gradient(sprite, g_space_hud_gauge_icon_a_x, label_y(sprite, (float)g_space_hud_gauge_icon_a_y, g_hud_l22_scale, 0.5f, 1), g_space_hud_gauge_icon_a_width, g_space_hud_gauge_icon_a_height, g_hud_sprite_gradient); }
    { void *sprite = (void *)(u32)GetIconFrame(0xEAA4, 0);
    hud_draw_sprite_gradient(sprite, g_space_hud_gauge_icon_b_x, label_y(sprite, (float)g_space_hud_gauge_icon_b_y, g_hud_l22_scale, 0.5f, 1), g_space_hud_gauge_icon_b_width, g_space_hud_gauge_icon_b_height, g_hud_sprite_gradient); }

    {
        float ratio = (float)g_ship_progress_count / (float)*(short *)(pvars + 0x324);
        int x, width;
        gradient_colors.d[0] = g_space_hud_progress_bar_color;
        width = g_space_hud_bar_width;
        x = g_space_hud_bar_anchor_x + g_space_hud_bar_anchor_width + g_space_hud_bar_inset;
        bar_y = g_space_hud_bar_anchor_y + g_space_hud_bar_anchor_height / 2 - g_space_hud_bar_height / 2;
        g_space_hud_draw_counter++;
        gradient_colors.d[1] = g_hud_color_word_left;
        gradient_colors.w[1] = (gradient_colors.w[1] & 0xFFFF00FF) | ((int)(ratio * 255.0f) << 8);
        gfx_draw_screen_rectangle(x, bar_y, x + (int)(ratio * (float)width), bar_y + g_space_hud_bar_height, 0xFFFFF1, &gradient_colors);
    }
    {
        float ratio = *(float *)(pvars + 0x20) / (float)g_space_ship_max_health;
        int right, width, height;
        gradient_colors.d[0] = g_space_hud_health_bar_color;
        width = g_space_hud_bar_width;
        right = g_screen_width - g_space_hud_bar_anchor_x - g_space_hud_bar_anchor_width - 4;
        gradient_colors.w[0] = (gradient_colors.w[1] & 0xFFFF00FF) | ((int)(ratio * 255.0f) << 8);
        height = g_space_hud_bar_height;
        gradient_colors.d[1] = g_hud_color_word_right;
        gfx_draw_screen_rectangle(right - (int)(ratio * (float)width), bar_y, right, bar_y + height, 0xFFFFF1, &gradient_colors);
    }

    {
        void *sprite = (void *)(u32)GetIconFrame(0xEAA5, 0);
        hud_draw_sprite_gradient(sprite, g_space_hud_counter_icon_a_x, screen_coord(g_hud_label_mode, (float)g_space_hud_counter_icon_a_y, 1.0f), g_space_hud_counter_icon_a_width, g_space_hud_counter_icon_a_height, g_hud_sprite_gradient);
    }
    {
        void *sprite = (void *)(u32)GetIconFrame(0xEAA5, 0);
        hud_draw_sprite_gradient(sprite, g_space_hud_counter_icon_b_x, screen_coord(g_hud_label_mode, (float)g_space_hud_counter_icon_b_y, 1.0f), g_space_hud_counter_icon_b_width, g_space_hud_counter_icon_b_height, g_hud_sprite_gradient);
    }
    icon_frame_one = 1;
    sprintf(text_buffer, g_str_hud_count_format, g_ship_pickup_table.leftCount);
    text = text_buffer;
    {
    int value = label_y(ship, (float)g_space_hud_left_count_y, g_hud_l22_scale, 0.5f, 1);
    text_color = g_space_hud_count_color;
    text_draw_centered_medium(g_space_hud_left_count_x, value, text_color, text, func_001157AC(text));
    }
    sprintf(text, g_str_hud_count_format, g_ship_pickup_table.rightCount);
    {
    int value = label_y((void *)text_color, (float)g_space_hud_right_count_y, g_hud_l22_scale, 0.5f, 1);
    text_color = g_space_hud_count_color;
    text_draw_centered_medium(g_space_hud_right_count_x, value, text_color, text, func_001157AC(text));
    }
    if (g_ship_pickup_table.leftIcons) {
        void *sprite = (void *)(u32)GetIconFrame(0xEAA5, icon_frame_one);
        hud_draw_sprite_gradient(sprite, g_space_hud_left_pickup_icon_x, screen_coord(g_hud_label_mode, (float)g_space_hud_left_pickup_icon_y, 1.0f), g_space_hud_pickup_icon_width, g_space_hud_pickup_icon_height, g_hud_sprite_gradient);
    }
    if (g_ship_pickup_table.leftIcons >= 2) {
        void *sprite = (void *)(u32)GetIconFrame(0xEAA5, 1);
        int x = g_space_hud_left_pickup_icon_x + g_space_hud_pickup_icon_spacing;
        hud_draw_sprite_gradient(sprite, x, screen_coord(g_hud_label_mode, (float)g_space_hud_left_pickup_icon_y, 1.0f), g_space_hud_pickup_icon_width, g_space_hud_pickup_icon_height, g_hud_sprite_gradient);
    }
    if (g_ship_pickup_table.rightIcons) {
        void *sprite = (void *)(u32)GetIconFrame(0xEAA5, 1);
        hud_draw_sprite_gradient(sprite, g_space_hud_right_pickup_icon_x, screen_coord(g_hud_label_mode, (float)g_space_hud_right_pickup_icon_y, 1.0f), g_space_hud_pickup_icon_width, g_space_hud_pickup_icon_height, g_hud_sprite_gradient);
    }
    if (g_ship_pickup_table.rightIcons >= 2) {
        void *sprite = (void *)(u32)GetIconFrame(0xEAA5, 1);
        int x = g_space_hud_right_pickup_icon_x - g_space_hud_pickup_icon_spacing;
        hud_draw_sprite_gradient(sprite, x, screen_coord(g_hud_label_mode, (float)g_space_hud_right_pickup_icon_y, 1.0f), g_space_hud_pickup_icon_width, g_space_hud_pickup_icon_height, g_hud_sprite_gradient);
    }
    if (g_pickup_message_kind != -1 && ship->behavior != 10) {
        switch (g_pickup_message_kind) {
        case 0: level_l00_call_module_handler_with_arg_9((int)GetLocalizedString(0x2FA3), -1); break;
        case 2: GetLocalizedString(0x1241); resident_msg_box_init_localized(0x1241, *(short *)(pvars + 0x32C), -1); break;
        case 1: GetLocalizedString(0x1240); resident_msg_box_init_localized(0x1240, g_pickup_message_amount, -1); break;
        }
        ref_L22_003A5018_05 = 0;
        fast_dec_word_timer(&g_pickup_message_timer);
        if (g_pickup_message_timer <= 0) g_pickup_message_kind = -1;
    }
    if (g_space_hud_show_hint) {
        FontSetWindow(text_window, 240, 480, 44, 468, 256, label_y(pvars, 320.0f, g_space_hud_hint_y_scale, 0.5f, 1), 16, 3);
        label = GetLocalizedString(0x9FC);
        hint = GetLocalizedString(0x2F2C);
        level_forward_draw_args(text_window, 0x80F0F0F0, label, 0, 0, -1, 0, hint, 0, 0);
    }
    module_l00_call_handler_2();
    return 1;
}
