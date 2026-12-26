#include "common.h"
#include "structs/gs_packet.h"
#include "structs/font_window.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void VU1_addGSregister(u32 final_word, u64 value);
extern void gfx_append_draw_list_packet_c(void);
/* joba_hud_draw_challenge: draws the level's six HUD text boxes (layout table scaled by g_hud_label_y_param
 * and rounded), then per mode (data + 0x1F0 == 5, 9, 8, 12, else) the titles, the time or count
 * through sprintf (sprintf), and the boss bar (hud_draw_boss_health_bar).
 * one/k2/k3 are set-once label_y actives and three/three2/three3 set-once box constants; plain &r90
 * lets gcse keep the rectangle in $s5. The label_y/label_y4/hud_coord dead-test helpers, set-once
 * constant locals and gfx_draw_scaled_object_two_axes's bank-preserving argument order are allowed by owner rulings
 * (2026-11-08/09). */
#include "structs/moby.h"


typedef struct {
    u8 pad[0xB0];
    f32 text_scale;
} HudRenderState;

extern s32 g_help_prompt_table[] __attribute__((sda));
extern f32 g_hud_label_y_param;
extern u8 g_hud_l11_render_state[];
extern char g_str_number_format[];
extern char g_str_time_format[];
extern char g_str_wave_number_format[];
extern char g_str_wave_name_format[];
extern s32 g_arena_wave_kill_targets_a[] SDATA(D_L11_001B14B8);
extern s32 g_arena_wave_kill_targets_b[] SDATA(D_L11_001B14D0);
extern s32 g_arena_wave_kill_targets_c[] SDATA(D_L11_001B14D8);
extern s16 *g_arena_challenge_table[] SDATA(D_L11_001B14F8);
extern s32 g_challenge_hud_text_color __attribute__((sda));

extern s32 g_challenge_hud_f_window_flags __attribute__((sda));
extern s32 g_challenge_hud_f_height __attribute__((sda));
extern s32 g_challenge_hud_f_x __attribute__((sda));
extern s32 g_challenge_hud_f_y[] __attribute__((sda));
extern s32 g_challenge_hud_f_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_f_window_right[] __attribute__((sda));
extern s32 g_challenge_hud_e_window_flags __attribute__((sda));
extern s32 g_challenge_hud_e_height __attribute__((sda));
extern s32 g_challenge_hud_e_x __attribute__((sda));
extern s32 g_challenge_hud_e_y[] __attribute__((sda));
extern s32 g_challenge_hud_e_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_e_window_right[] __attribute__((sda));
extern s32 g_challenge_hud_b_window_flags __attribute__((sda));
extern s32 g_challenge_hud_b_height __attribute__((sda));
extern s32 g_challenge_hud_b_x __attribute__((sda));
extern s32 g_challenge_hud_b_y[] __attribute__((sda));
extern s32 g_challenge_hud_b_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_b_window_right[] __attribute__((sda));
extern s32 g_challenge_hud_a_window_flags __attribute__((sda));
extern s32 g_challenge_hud_a_height __attribute__((sda));
extern s32 g_challenge_hud_a_x __attribute__((sda));
extern s32 g_challenge_hud_a_y[] __attribute__((sda));
extern s32 g_challenge_hud_a_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_a_window_right[] __attribute__((sda));
extern s32 g_challenge_hud_d_window_flags __attribute__((sda));
extern s32 g_challenge_hud_d_height __attribute__((sda));
extern s32 g_challenge_hud_d_x __attribute__((sda));
extern s32 g_challenge_hud_d_y[] __attribute__((sda));
extern s32 g_challenge_hud_d_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_d_window_right[] __attribute__((sda));
extern s32 g_challenge_hud_c_window_flags __attribute__((sda));
extern s32 g_challenge_hud_c_height __attribute__((sda));
extern s32 g_challenge_hud_c_x __attribute__((sda));
extern s32 g_challenge_hud_c_y[] __attribute__((sda));
extern s32 g_challenge_hud_c_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_c_window_right[] __attribute__((sda));

extern s32 g_challenge_icon_color __attribute__((sda));
extern s32 g_challenge_icon_x __attribute__((sda));
extern s32 g_challenge_icon_y __attribute__((sda));
extern s32 g_challenge_label_a_x __attribute__((sda));
extern s32 g_challenge_label_a_y __attribute__((sda));
extern f32 g_challenge_label_scale __attribute__((sda));
extern f32 g_challenge_label_b_x __attribute__((sda));
extern f32 g_challenge_label_b_y __attribute__((sda));
extern f32 g_challenge_label_c_x __attribute__((sda));
extern f32 g_challenge_label_c_y __attribute__((sda));
extern f32 g_challenge_label_d_x __attribute__((sda));
extern f32 g_challenge_label_d_y __attribute__((sda));
extern s32 g_challenge_label_color_a __attribute__((sda));
extern s32 g_challenge_label_color_b __attribute__((sda));

extern void gfx_draw_scaled_object_two_axes(char *, f32, s32, f32, f32, f32, f32);
extern void hud_draw_boss_health_bar(f32);
extern s32 sprintf(char *, char *, ...);

extern s32 g_hud_coord_mode;
#define LBL(id, c, xv, yv, a1, a2, a3, A) { char *ls = (char *)image_table_find(g_help_prompt_table[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)label_y(ls, (yv), g_hud_label_y_param, half, A), a1, a2, a3); }
#define LBL4(id, c, xv, yv, a1, a2, a3, A) { char *ls = (char *)image_table_find(g_help_prompt_table[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)label_y4(ls, (yv), g_hud_label_y_param, half, A), a1, a2, a3); }
#define TITLE(A2, A) \
        LBL(0x4C, g_challenge_label_color_b, g_challenge_label_c_x, g_challenge_label_c_y, -1.0f, g_challenge_label_scale, 0.0f, A2); \
        LBL(0x4D, g_challenge_label_color_a, g_challenge_label_c_x, g_challenge_label_c_y, -1.0f, g_challenge_label_scale, 0.0f, A)
#define LABEL(A2, A) \
        LBL(0x4C, g_challenge_label_color_b, g_challenge_label_b_x, g_challenge_label_b_y, g_challenge_label_scale, 1.0f, 0.0f, A2); \
        LBL(0x4D, g_challenge_label_color_a, g_challenge_label_b_x, g_challenge_label_b_y, g_challenge_label_scale, 1.0f, 0.0f, A)
#define LABEL50(A) \
        LBL4(0x50, g_challenge_label_color_a, g_challenge_label_a_x, g_challenge_label_a_y, g_challenge_label_scale, 1.0f, 0.0f, A)
#define SUM() \
            sum = 0; \
            for (obj = data + 0x100, i = 7; i >= 0; i--, obj += 4) { \
                sum += *(s32 *)obj; \
            }
#define DRAW(fn, r, s) \
            str = (s); \
            fn((r), g_challenge_hud_text_color, str, strlen(str))
#define DRAWBUF(fn, r) \
            { s32 c = g_challenge_hud_text_color; s32 n = strlen(buf); fn((r), c, buf, n); }
#define sprintf_n sprintf

/* Returns value * scale + half truncated to a whole screen coordinate. The handle and the mode
   test have no effect on the result. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_coord_mode;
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

/* label_y4: label_y with the mode test before the rounding and dead stores to value. */
static __inline__ int label_y4(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_coord_mode;
    float scaled = value * scale + half;
    int result;
    void *copy;
    if (mode == active) value = scale;
    result = (int)scaled;
    if (handle != 0) value = scale;
    copy = handle;
    if (copy != 0) value = half;
    return result;
}

/* Converts a layout value to a whole screen coordinate: value * scale + half, truncated toward
   zero. The HUD coordinate mode is read but does not change the result. */
static __inline__ int hud_coord(float value, float scale, float half)
{
    int mode = g_hud_coord_mode;
    float scaled = value * scale + half;
    int coord = (int)scaled;
    int copy;

    if (mode == 1)
        scaled = scale;
    if (coord != 0)
        scaled = scale;
    copy = coord;
    if (copy != 0)
        scaled = half;
    return coord;
}

/* Draws the Joba challenge HUD: the title boxes, the time or score line, and the boss health bar. */
void joba_hud_draw_challenge(Moby *moby)
{
    char buf[0x40];
    FontWindow count_window;
    FontWindow count_label_window;
    FontWindow time_window;
    FontWindow time_label_window;
    FontWindow wave_label_window;
    FontWindow wave_window;
    u8 *data;
    u8 *obj;
    u8 *boss_pvars;
    f32 saved_scale;
    s32 sum;
    s32 i;
    s32 n;
    s32 elapsed_frames;
    s32 x, y, height;
    char *str;
    f32 half;
    f32 scaled;
    s32 one;
    s32 k2;
    s32 k3;
    s32 three;
    s32 three2;
    s32 three3;

    if (g_help_prompt_table[0] == 0) {
        return;
    }
    gfx_append_draw_list_packet_c();
    half = 0.5f;
    data = moby->pvars;
    x = hud_coord((f32)g_challenge_hud_f_x, g_hud_label_y_param, half);
    y = hud_coord((f32)g_challenge_hud_f_y[0], g_hud_label_y_param, half);
    height = hud_coord((f32)g_challenge_hud_f_height, g_hud_label_y_param, half);
    three = 3;
    FontSetWindow(&count_window, x, y, g_challenge_hud_f_window_left[0], g_challenge_hud_f_window_right[0], g_challenge_hud_f_window_flags, height, 0, three);
    x = hud_coord((f32)g_challenge_hud_e_x, g_hud_label_y_param, half);
    do { y = hud_coord((f32)g_challenge_hud_e_y[0], g_hud_label_y_param, half); } while (0);
    height = hud_coord((f32)g_challenge_hud_e_height, g_hud_label_y_param, half);
    FontSetWindow(&count_label_window, x, y, g_challenge_hud_e_window_left[0], g_challenge_hud_e_window_right[0], g_challenge_hud_e_window_flags, height, 0, three);
    x = hud_coord((f32)g_challenge_hud_b_x, g_hud_label_y_param, half);
    do { scaled = (f32)g_challenge_hud_b_y[0] * g_hud_label_y_param + half; y = scaled; } while (0);
    one = 1;
    height = hud_coord((f32)g_challenge_hud_b_height, g_hud_label_y_param, half);
    k3 = 1;
    FontSetWindow(&time_window, x, y, g_challenge_hud_b_window_left[0], g_challenge_hud_b_window_right[0], g_challenge_hud_b_window_flags, height, 0, three);
    three2 = 3;
    x = hud_coord((f32)g_challenge_hud_a_x, g_hud_label_y_param, half);
    do { scaled = (f32)g_challenge_hud_a_y[0] * g_hud_label_y_param + half; y = scaled; } while (0);
    do { height = hud_coord((f32)g_challenge_hud_a_height, g_hud_label_y_param, half); } while (0);
    FontSetWindow(&time_label_window, x, y, g_challenge_hud_a_window_left[0], g_challenge_hud_a_window_right[0], g_challenge_hud_a_window_flags, height, 0, three);
    x = hud_coord((f32)g_challenge_hud_d_x, g_hud_label_y_param, half);
    do { scaled = (f32)g_challenge_hud_d_y[0] * g_hud_label_y_param + half; y = scaled; } while (0);
    FontSetWindow(&wave_window, x, y, g_challenge_hud_d_window_left[0], g_challenge_hud_d_window_right[0], g_challenge_hud_d_window_flags, hud_coord((f32)g_challenge_hud_d_height, g_hud_label_y_param, half), 0, three2);
    x = hud_coord((f32)g_challenge_hud_c_x, g_hud_label_y_param, half);
    do { scaled = (f32)g_challenge_hud_c_y[0] * g_hud_label_y_param + half; y = scaled; } while (0);
    three3 = 3;
    FontSetWindow(&wave_label_window, x, y, g_challenge_hud_c_window_left[0], g_challenge_hud_c_window_right[0], g_challenge_hud_c_window_flags, hud_coord((f32)g_challenge_hud_c_height, g_hud_label_y_param, half), 0, three3);
    saved_scale = ((HudRenderState *)g_hud_l11_render_state)->text_scale;
    ((HudRenderState *)g_hud_l11_render_state)->text_scale = 0.62f;
    UpdateViewContext();
    k2 = 1;
    /* The moby's pvars + 0x1F0 is the challenge number and + 0x1F2 the wave; challenges 5, 8, 9
       and 12 have their own timer layouts. */
    if (*(s16 *)(data + 0x1F0) == 5) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        sprintf_n(buf, g_str_number_format, 0x5A - *(s32 *)(data + 0x188) / 60);
        DRAWBUF(text_draw_window_large, &time_window);
        DRAW(text_draw_window_small, &time_label_window, ((char *)GetLocalizedString(0x2F63)));
        LABEL(k3, one);
        SUM();
        sprintf_n(buf, g_str_number_format, g_arena_wave_kill_targets_a[*(s16 *)(data + 0x1F2)] + sum - *(s32 *)(data + 0x140));
        DRAWBUF(text_draw_window_large, &count_window);
        DRAW(text_draw_window_small, &count_label_window, ((char *)GetLocalizedString(0x2F61)));
    } else if (*(s16 *)(data + 0x1F0) == 9) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        elapsed_frames = *(s32 *)(data + 0x188);
        { s32 minutes_left = 2 - elapsed_frames / 3600; s32 seconds_left = 0x3B - elapsed_frames / 60 % 60; sprintf_n(buf, g_str_time_format, minutes_left, seconds_left); }
        DRAWBUF(text_draw_window_medium, &time_window);
        DRAW(text_draw_window_small, &time_label_window, ((char *)GetLocalizedString(0x2F63)));
        LABEL(k2, k3);
        LABEL50(1);
        boss_pvars = *(u8 **)(*(u8 **)(data + 0x180) + 0x68);
        hud_draw_boss_health_bar(*(f32 *)(boss_pvars + 0x20) / IntToFloat(*(s16 *)(boss_pvars + 0x24)));
        gfx_draw_scaled_object_two_axes(((char *)image_table_find(g_help_prompt_table[0] + ofs, 0xE3)), g_challenge_icon_x, g_challenge_icon_color, g_challenge_icon_y, g_challenge_label_scale, 1.0f, 1.0f);
    } else if (*(s16 *)(data + 0x1F0) == 8) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        sprintf_n(buf, g_str_number_format, 0x3C - *(s32 *)(data + 0x188) / 60);
        DRAWBUF(text_draw_window_large, &time_window);
        DRAW(text_draw_window_small, &time_label_window, ((char *)GetLocalizedString(0x2F63)));
        LABEL(k2, one);
        SUM();
        sprintf_n(buf, g_str_number_format, g_arena_wave_kill_targets_b[*(s16 *)(data + 0x1F2)] + sum - *(s32 *)(data + 0x140));
        DRAWBUF(text_draw_window_large, &count_window);
        DRAW(text_draw_window_small, &count_label_window, ((char *)GetLocalizedString(0x2F61)));
    } else if (*(s16 *)(data + 0x1F0) == 0xC) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        n = 100 - *(s32 *)(data + 0x188) / 60;
        sprintf_n(buf, g_str_number_format, n);
        if (n >= 100) {
            DRAWBUF(text_draw_window_small, &time_window);
        } else {
            do { DRAWBUF(text_draw_window_large, &time_window); } while (0);
        }
        DRAW(text_draw_window_small, &time_label_window, ((char *)GetLocalizedString(0x2F63)));
        if (moby->command != 0) {
            s32 ofs = 0x8710; f32 half = 0.5f;
            LABEL(k2, one);
            SUM();
            if (moby->command < 2) {
                sprintf_n(buf, g_str_number_format, g_arena_wave_kill_targets_c[*(s16 *)(data + 0x1F2)] + sum - *(s32 *)(data + 0x140));
                DRAWBUF(text_draw_window_large, &count_window);
            } else {
                sprintf_n(buf, g_str_number_format, 100);
                DRAWBUF(text_draw_window_small, &count_window);
            }
            DRAW(text_draw_window_small, &count_label_window, ((char *)GetLocalizedString(0x2F61)));
        }
    } else {
        if (*(u8 **)(data + 0x180) != 0) {
            s32 ofs = 0x8710;
            LABEL(1, one);
            LABEL50(1);
            obj = *(u8 **)(data + 0x180);
            switch (((Moby *)obj)->oclass) {
            case 0xD4A /* moby class 3402 */:
                boss_pvars = ((Moby *)obj)->pvars;
                if (*(f32 *)(boss_pvars + 0x20) > 0.0f) {
                    hud_draw_boss_health_bar(*(f32 *)(boss_pvars + 0x20) / IntToFloat(*(s16 *)(boss_pvars + 0x24)));
                }
                gfx_draw_scaled_object_two_axes(((char *)image_table_find(g_help_prompt_table[0] + ofs, 0xE3)), g_challenge_icon_x, g_challenge_icon_color, g_challenge_icon_y, g_challenge_label_scale, 1.0f, 1.0f);
                break;
            case MOBY_CLASS_ARACHNOID:
                boss_pvars = ((Moby *)obj)->pvars;
                hud_draw_boss_health_bar(*(f32 *)(boss_pvars + 0x20) / IntToFloat(*(s16 *)(boss_pvars + 0x24)));
                gfx_draw_scaled_object_two_axes(((char *)image_table_find(g_help_prompt_table[0] + ofs, 0xE3)), g_challenge_icon_x, g_challenge_icon_color, g_challenge_icon_y, g_challenge_label_scale, 1.0f, 2.0f);
                break;
            }
        }
        {
            s32 ofs = 0x8710; f32 half = 0.5f;
            LBL(0x4E, g_challenge_label_color_b, g_challenge_label_d_x, g_challenge_label_d_y, -1.0f, g_challenge_label_scale, 0.0f, 1);
            LBL(0x4F, g_challenge_label_color_a, g_challenge_label_d_x, g_challenge_label_d_y, -1.0f, g_challenge_label_scale, 0.0f, 1);
        }
        if (*(s16 *)(data + 0x1F0) == 0xA) {
            sprintf_n(buf, g_str_wave_number_format, *(s16 *)(data + 0x1F2) + 1);
        } else {
            sprintf_n(buf, g_str_wave_name_format, *(s16 *)(data + 0x1F2) + 1, *g_arena_challenge_table[*(s16 *)(data + 0x1F0)]);
        }
        DRAWBUF(text_draw_window_large, &wave_window);
        DRAW(text_draw_window_small, &wave_label_window, ((char *)GetLocalizedString(0x2F60)));
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    ((HudRenderState *)g_hud_l11_render_state)->text_scale = saved_scale;
    UpdateViewContext();
}
