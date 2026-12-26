#include "common.h"
#include "structs/gs_packet.h"
#include "structs/font_window.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void VU1_addGSregister(u32 final_word, u64 value);
extern void gfx_append_draw_list_packet_c(void);
/* DrawMaktarChallengeHud: draws the level's six HUD text boxes (layout table scaled by g_hud_label_scale
 * and rounded), then per mode (data + 0x120 == 3, 5, 12, else) the titles, the time or count
 * through sprintf (sprintf), and the boss bar (hud_draw_boss_health_bar). Twin of
 * joba_hud_draw_challenge.
 * one/k2/k3 are set-once label_y actives and three/three2/three3 set-once box constants; plain
 * &r90 lets gcse keep the rectangle in $s5. -frac2-frame-pointer-liveness lets flow2 drop the
 * dead `one` set in $fp. The label_y/label_y4/hud_coord dead-test helpers, set-once constant
 * locals, the nonempty do-while(0) groups and gfx_draw_scaled_object_two_axes's bank-preserving argument order are
 * allowed by owner rulings (2026-11-08/09). */
#include "structs/moby.h"


extern s32 g_arena_menu_base[] __attribute__((sda));
extern f32 g_hud_label_scale;
typedef struct {
    u8 pad[0xB0];
    f32 text_scale;
} HudRenderState;
extern u8 g_hud_l02_render_state[];
extern char g_str_hud_number_format[];
extern char g_str_hud_round_name_format[];
extern s16 *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);
extern s32 g_hud_text_color __attribute__((sda));

extern s32 g_hud_panel_d_window_height __attribute__((sda));
extern s32 g_hud_panel_d_height __attribute__((sda));
extern s32 g_hud_panel_d_pos_x __attribute__((sda));
extern s32 g_hud_panel_d_pos_y[] __attribute__((sda));
extern s32 g_hud_panel_d_window_left[] __attribute__((sda));
extern s32 g_hud_panel_d_window_right[] __attribute__((sda));
extern s32 g_hud_panel_c_window_height __attribute__((sda));
extern s32 g_hud_panel_c_height __attribute__((sda));
extern s32 g_hud_panel_c_pos_x __attribute__((sda));
extern s32 g_hud_panel_c_pos_y[] __attribute__((sda));
extern s32 g_hud_panel_c_window_left[] __attribute__((sda));
extern s32 g_hud_panel_c_window_right[] __attribute__((sda));
extern s32 g_hud_window_b_height __attribute__((sda));
extern s32 g_hud_window_b_box_height __attribute__((sda));
extern s32 g_hud_window_b_x __attribute__((sda));
extern s32 g_hud_window_b_y[] __attribute__((sda));
extern s32 g_hud_window_b_left[] __attribute__((sda));
extern s32 g_hud_window_b_top[] __attribute__((sda));
extern s32 g_hud_window_a_height __attribute__((sda));
extern s32 g_hud_window_a_box_height __attribute__((sda));
extern s32 g_hud_window_a_x __attribute__((sda));
extern s32 g_hud_window_a_y[] __attribute__((sda));
extern s32 g_hud_window_a_left[] __attribute__((sda));
extern s32 g_hud_window_a_top[] __attribute__((sda));
extern s32 g_hud_panel_b_window_height __attribute__((sda));
extern s32 g_hud_panel_b_text_y __attribute__((sda));
extern s32 g_hud_panel_b_pos_x __attribute__((sda));
extern s32 g_hud_panel_b_pos_y[] __attribute__((sda));
extern s32 g_hud_panel_b_window_left[] __attribute__((sda));
extern s32 g_hud_panel_b_window_right[] __attribute__((sda));
extern s32 g_hud_window_c_height __attribute__((sda));
extern s32 g_hud_window_c_box_height __attribute__((sda));
extern s32 g_hud_window_c_x __attribute__((sda));
extern s32 g_hud_window_c_y[] __attribute__((sda));
extern s32 g_hud_panel_a_window_left[] __attribute__((sda));
extern s32 g_hud_panel_a_window_right[] __attribute__((sda));

extern s32 g_hud_label_a_word0 __attribute__((sda));
extern s32 g_hud_label_a_word1 __attribute__((sda));
extern s32 g_hud_label_a_word2 __attribute__((sda));
extern s32 g_hud_label_b_word0 __attribute__((sda));
extern s32 g_hud_label_b_word1 __attribute__((sda));
extern f32 g_hud_label_unit_float __attribute__((sda));
extern f32 g_hud_label_c_float0 __attribute__((sda));
extern f32 g_hud_label_c_float1 __attribute__((sda));
extern f32 g_hud_label_d_float0 __attribute__((sda));
extern f32 g_hud_label_d_float1 __attribute__((sda));
extern f32 g_hud_label_e_float0 __attribute__((sda));
extern f32 g_hud_label_e_float1 __attribute__((sda));
extern s32 g_hud_label_color_a __attribute__((sda));
extern s32 g_hud_label_color_b __attribute__((sda));

extern void gfx_draw_scaled_object_two_axes(char *, f32, s32, f32, f32, f32, f32);
extern void hud_draw_boss_health_bar(f32);
extern s32 sprintf(char *, char *, ...);


#define LBL0(id, c, xv, yv, a1, a2, a3, H, A) { char *ls = image_table_find(g_arena_menu_base[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)label_y(ls, (f32)(yv), g_hud_label_scale, H, A), a1, a2, a3); }
#define LBL4(id, c, xv, yv, a1, a2, a3, H, A) { char *ls = image_table_find(g_arena_menu_base[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)label_y4(ls, (f32)(yv), g_hud_label_scale, H, A), a1, a2, a3); }
#define TITLE(B, A) \
        LBL0(0x4C, g_hud_label_color_b, g_hud_label_d_float0, g_hud_label_d_float1, -1.0f, g_hud_label_unit_float, 0.0f, half, B); \
        LBL0(0x4D, g_hud_label_color_a, g_hud_label_d_float0, g_hud_label_d_float1, -1.0f, g_hud_label_unit_float, 0.0f, half, A)
#define LABEL(B, A) \
        LBL0(0x4C, g_hud_label_color_b, g_hud_label_c_float0, g_hud_label_c_float1, g_hud_label_unit_float, 1.0f, 0.0f, half, B); \
        LBL0(0x4D, g_hud_label_color_a, g_hud_label_c_float0, g_hud_label_c_float1, g_hud_label_unit_float, 1.0f, 0.0f, half, A)
#define LABEL50(A) \
        LBL4(0x50, g_hud_label_color_a, g_hud_label_b_word0, g_hud_label_b_word1, g_hud_label_unit_float, 1.0f, 0.0f, half, A)
#define SUM() \
            sum = 0; \
            for (obj = data + 0x90, i = 5; i >= 0; i--, obj += 4) { \
                sum += *(s32 *)obj; \
            }
#define DRAW(fn, r, s) \
            str = (s); \
            fn((r), g_hud_text_color, str, strlen(str))
#define DRAWBUF(fn, r) \
            { s32 c = g_hud_text_color; s32 n = strlen(buf); fn((r), c, buf, n); }
#define sprintf_n sprintf

extern int g_hud_l02_mode;
/* Returns a label's vertical position, value * scale + half rounded down to an int; the handle
   and mode checks do not change the result. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_l02_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return result;
}

/* label_y4: label_y with the mode test before the rounding and dead stores to value. */
static __inline__ int label_y4(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_l02_mode;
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

/* Scales a layout coordinate by the HUD scale, adds the rounding half and returns it as an int;
   the mode check does not change the result. */
static __inline__ int hud_coord(float value, float scale, float half)
{
    int mode = g_hud_l02_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
    int copy;

    if (mode == 1)
        scaled = scale;
    if (result != 0)
        scaled = scale;
    copy = result;
    if (copy != 0)
        scaled = half;
    return result;
}

/* Draws the heads-up display during a challenge: the time left or the score, the wave number and the boss health bar. */
void DrawMaktarChallengeHud(Moby *moby)
{
    char buf[0x40];
    FontWindow score_window;
    FontWindow score_label_window;
    FontWindow timer_window;
    FontWindow timer_label_window;
    FontWindow round_label_window;
    FontWindow round_window;
    u8 *data;
    u8 *obj;
    u8 *pvars;
    f32 saved_text_scale;
    s32 sum;
    s32 i;
    s32 n;
    f32 t;
    f32 half;
    s32 one;
    s32 k2;
    s32 k3;
    s32 x, y, h;
    char *str;
    s32 three;
    s32 three2;
    s32 three3;

    if (g_arena_menu_base[0] == 0) {
        return;
    }
    gfx_append_draw_list_packet_c();
    one = 1;
    half = 0.5f;
    data = moby->pvars;
    x = hud_coord((f32)g_hud_panel_d_pos_x, g_hud_label_scale, half);
    y = hud_coord((f32)g_hud_panel_d_pos_y[0], g_hud_label_scale, half);
    h = hud_coord((f32)g_hud_panel_d_height, g_hud_label_scale, half);
    three = 3;
    FontSetWindow(&score_window, x, y, g_hud_panel_d_window_left[0], g_hud_panel_d_window_right[0], g_hud_panel_d_window_height, h, 0, three);
    x = hud_coord((f32)g_hud_panel_c_pos_x, g_hud_label_scale, half);
    do { y = hud_coord((f32)g_hud_panel_c_pos_y[0], g_hud_label_scale, half); } while (0);
    h = hud_coord((f32)g_hud_panel_c_height, g_hud_label_scale, half);
    FontSetWindow(&score_label_window, x, y, g_hud_panel_c_window_left[0], g_hud_panel_c_window_right[0], g_hud_panel_c_window_height, h, 0, three);
    x = hud_coord((f32)g_hud_window_b_x, g_hud_label_scale, half);
    k2 = 1;
    k3 = 1;
    do { t = (f32)g_hud_window_b_y[0] * g_hud_label_scale + half; y = t; } while (0);
    h = hud_coord((f32)g_hud_window_b_box_height, g_hud_label_scale, half);
    FontSetWindow(&timer_window, x, y, g_hud_window_b_left[0], g_hud_window_b_top[0], g_hud_window_b_height, h, 0, three);
    three2 = 3;
    x = hud_coord((f32)g_hud_window_a_x, g_hud_label_scale, half);
    do { t = (f32)g_hud_window_a_y[0] * g_hud_label_scale + half; y = t; } while (0);
    do { h = hud_coord((f32)g_hud_window_a_box_height, g_hud_label_scale, half); } while (0);
    FontSetWindow(&timer_label_window, x, y, g_hud_window_a_left[0], g_hud_window_a_top[0], g_hud_window_a_height, h, 0, three);
    x = hud_coord((f32)g_hud_panel_b_pos_x, g_hud_label_scale, half);
    do { t = (f32)g_hud_panel_b_pos_y[0] * g_hud_label_scale + half; y = t; } while (0);
    three3 = 3;
    FontSetWindow(&round_window, x, y, g_hud_panel_b_window_left[0], g_hud_panel_b_window_right[0], g_hud_panel_b_window_height, hud_coord((f32)g_hud_panel_b_text_y, g_hud_label_scale, half), 0, three3);
    x = hud_coord((f32)g_hud_window_c_x, g_hud_label_scale, half);
    do { t = (f32)g_hud_window_c_y[0] * g_hud_label_scale + half; y = t; } while (0);
    FontSetWindow(&round_label_window, x, y, g_hud_panel_a_window_left[0], g_hud_panel_a_window_right[0], g_hud_window_c_height, hud_coord((f32)g_hud_window_c_box_height, g_hud_label_scale, half), 0, three2);
    saved_text_scale = ((HudRenderState *)g_hud_l02_render_state)->text_scale;
    ((HudRenderState *)g_hud_l02_render_state)->text_scale = 0.62f;
    UpdateViewContext();
    if (*(s16 *)(data + 0x120) == three2) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        /* Seconds left of 30; +0xD4 counts frames. */
        sprintf_n(buf, g_str_hud_number_format, 0x1E - *(s32 *)(data + 0xD4) / 60);
        DRAWBUF(text_draw_window_large, &timer_window);
        DRAW(text_draw_window_small, &timer_label_window, GetLocalizedString(0x2F63));
        LABEL(k2, one);
        SUM();
        sprintf(buf, g_str_hud_number_format, 15 * *(s16 *)(data + 0x122) + sum - *(s32 *)(data + 0x60));
        DRAWBUF(text_draw_window_large, &score_window);
        DRAW(text_draw_window_small, &score_label_window, GetLocalizedString(0x2F61));
    } else if (*(s16 *)(data + 0x120) == 5) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        sprintf_n(buf, g_str_hud_number_format, 0x3C - *(s32 *)(data + 0xD4) / 60);
        DRAWBUF(text_draw_window_large, &timer_window);
        DRAW(text_draw_window_small, &timer_label_window, GetLocalizedString(0x2F63));
        LABEL(k2, one);
        SUM();
        sprintf(buf, g_str_hud_number_format, 15 * *(s16 *)(data + 0x122) + sum - *(s32 *)(data + 0x60));
        DRAWBUF(text_draw_window_large, &score_window);
        DRAW(text_draw_window_small, &score_label_window, GetLocalizedString(0x2F61));
    } else if (*(s16 *)(data + 0x120) == 0xC) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        n = 120 - *(s32 *)(data + 0xD4) / 60;
        sprintf(buf, g_str_hud_number_format, n);
        if (n >= 100) {
            DRAWBUF(text_draw_window_small, &timer_window);
        } else {
            do { DRAWBUF(text_draw_window_large, &timer_window); } while (0);
        }
        DRAW(text_draw_window_small, &timer_label_window, GetLocalizedString(0x2F63));
    } else {
        if (*(u8 **)(data + 0xD0) != 0) {
            s32 ofs = 0x8710;
            LABEL(k2, 1);
            LABEL50(1);
            obj = *(u8 **)(data + 0xD0);
            switch (((Moby *)obj)->oclass) {
            case MOBY_CLASS_CHAINBLADE:
                pvars = ((Moby *)obj)->pvars;
                hud_draw_boss_health_bar(*(f32 *)(pvars + 0x20) / IntToFloat(*(s16 *)(pvars + 0x24)));
                LBL4(0x51, g_hud_label_a_word0, g_hud_label_a_word1, g_hud_label_a_word2, g_hud_label_unit_float, 1.0f, 2.0f, half, k3);
                break;
            case MOBY_CLASS_B2_BRAWLER_LEGS:
                pvars = ((Moby *)obj)->pvars;
                hud_draw_boss_health_bar(*(f32 *)(pvars + 0x20) / IntToFloat(*(s16 *)(pvars + 0x24)));
                LBL4(0x51, g_hud_label_a_word0, g_hud_label_a_word1, g_hud_label_a_word2, g_hud_label_unit_float, 1.0f, 1.0f, half, k2);
                break;
            }
        }
        {
        s32 ofs = 0x8710;
        LBL0(0x4E, g_hud_label_color_b, g_hud_label_e_float0, g_hud_label_e_float1, -1.0f, g_hud_label_unit_float, 0.0f, 0.5f, 1);
        LBL0(0x4F, g_hud_label_color_a, g_hud_label_e_float0, g_hud_label_e_float1, -1.0f, g_hud_label_unit_float, 0.0f, 0.5f, 1);
        }
        sprintf(buf, g_str_hud_round_name_format, *(s16 *)(data + 0x122) + 1, *g_arena_challenge_table_2[*(s16 *)(data + 0x120)]);
        DRAWBUF(text_draw_window_large, &round_window);
        DRAW(text_draw_window_small, &round_label_window, GetLocalizedString(0x2F60));
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    ((HudRenderState *)g_hud_l02_render_state)->text_scale = saved_text_scale;
    UpdateViewContext();
}
