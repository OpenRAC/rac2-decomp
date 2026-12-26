#include "names.h"
/* func_L03_003C7018 (656 bytes, Endako): the two-line menu panel. Own unit:
 * -O2 -G0 -ffunction-sections -Wa,--r5900-la-addend=sn -frac2-sched2-barrier-hold
 * (config/cflags.txt). label_y/label_y2 are the dead-test rounding helpers allowed by owner
 * ruling (7 November 2026). In draw 2 the loop-note barrier (a cvt.s.w, latency 3) is still
 * pending when the argument loads issue; retail issues only top-priority insns until it
 * completes, which the switch models (docs/build/compiler-notes.md). Owner standard of
 * 12 November 2026; forced on everywhere the switch changes no other function.
 */
#include "common.h"

struct MenuCoordinate { float x, y; };
extern unsigned char *g_menu_data_base __attribute__((sda));
extern float g_panel_text_x SDATA(D_L03_001B014C);
extern float g_panel_title_y SDATA(D_L03_001B0150);
extern float g_panel_param_c SDATA(D_L03_001B0154);
extern float g_panel_param_d SDATA(D_L03_001B0158);
extern struct MenuCoordinate g_panel_line_coords[] SDATA(D_L03_001B0160);
extern int g_remote_view_index SDATA(D_L03_001B0140);
extern int g_screen_l03_mode __attribute__((sda));
extern float g_screen_l03_scale __attribute__((sda));
extern char g_str_panel_label_format[], g_str_menu_label_format[];
extern unsigned char g_panel_line_flag[] __attribute__((sda));
extern void *image_table_find(unsigned char *, int);
extern void gfx_draw_scaled_object_two_axes(char *, int, float, float, float, float, float);
extern char *GetLocalizedString(int);
extern int sprintf(char *, char *, ...);
extern int FloatToInt(float);
extern int text_draw_centered_medium(int, int, unsigned long, unsigned char *, int);
extern void sub_object_get_value_first(char *);
extern void sub_object_get_value_second(char *);

/* Returns base_y times scale plus half, truncated to an integer. The handle and screen mode
   checks leave the result unchanged. */
static __inline__ int label_y(void *handle, float base_y, float scale, float half, int active)
{
    int mode = g_screen_l03_mode;
    float scaled = base_y * scale + half;
    int y = (int)scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return y;
}
/* Returns value * scale + half truncated to an integer, like label_y; its tests on the handle
   and the screen mode also leave the result unchanged. */
static __inline__ int label_y2(void *handle, float base_y, float scale, float half, int active)
{
    int mode = g_screen_l03_mode;
    float scaled = base_y * scale + half;
    int y = (int)scaled;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = half;
    return y;
}

/* Scales a coordinate by the screen scale, rounds it, and adds the offset only when the screen
   mode equals the value passed as `one`. */
static __inline__ int screen_coord(int mode, float coord, float offset, int one)
{
    float scaled = coord * g_screen_l03_scale + 0.5f;

    if (mode == one)
        return (int)(scaled + offset);
    return (int)scaled;
}

/* Draws the two-line menu panel: a title line, four option labels and, when needed, the extra panel. */
int menu_draw_two_line_panel(void)
{
    if (g_menu_data_base) {
        int one;
        int i;

        {
            char *title;
            float y, x, scale_x, scale_y;

            do {
                title = (char *)image_table_find(g_menu_data_base + 0x8710, 0xc6);
                y = (float)label_y(title, g_panel_title_y, g_screen_l03_scale, 0.5f, 1);
                x = g_panel_text_x;
                scale_x = g_panel_param_c;
                scale_y = g_panel_param_d;
            } while (0);
            gfx_draw_scaled_object_two_axes(title, 0x60442d00, x, y, scale_x, scale_y, 0.0f);
        }
        {
            char *title;
            float y, x, scale_x, scale_y;

            do {
            do {
                title = (char *)image_table_find(g_menu_data_base + 0x8710, 0xc7);
                y = (float)label_y2(title, g_panel_title_y, g_screen_l03_scale, 0.5f, 1);
                x = g_panel_text_x;
                scale_x = g_panel_param_c;
                scale_y = g_panel_param_d;
            } while (0);
            do {
                gfx_draw_scaled_object_two_axes(title, 0x55f0c070, x, y, scale_x, scale_y, 0.0f);
                i = 0;
            } while (0);
            } while (0);
        }
        one = 1;
        {
            int string_ids[4] = {11599,12116,12769,12770};
            unsigned char text_buffer[128];
            unsigned char *text;
            text = text_buffer;
            do {
                int shift = 5;
                int x;
                unsigned char *label = GetLocalizedString(string_ids[i]);
                if (i == one) {
                    sprintf((char *)text, g_str_panel_label_format, label, g_remote_view_index + 1);
                    shift = -4;
                } else {
                    sprintf((char *)text, g_str_menu_label_format, label);
                }
                x = FloatToInt(g_panel_line_coords[i].x);
                text_draw_centered_medium(x, FloatToInt((float)screen_coord(g_screen_l03_mode, g_panel_line_coords[i].y, (float)shift, one)), 0x80808080UL, text, 0x80);
                i++;
            } while (i < 4);
        }
        if (g_panel_line_flag[0]) {
            sub_object_get_value_first((char *)g_menu_data_base + 0x36f28);
            sub_object_get_value_second((char *)g_menu_data_base + 0x36f28);
        }
    }
    return 1;
}
