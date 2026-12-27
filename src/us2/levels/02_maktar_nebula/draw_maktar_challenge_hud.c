#include "common.h"
#include "structs/arena.h"
#include "enums/text_id_us2.h"
#include "hud_scale.h"
#include "moby_classes.h"
#include "globals/view_params.h"
#include "structs/gs_packet.h"
#include "structs/font_window.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void VU1_addGSregister(u32 final_word, u64 value);
extern void gfx_append_draw_list_packet_c(void);
/* DrawMaktarChallengeHud_us2: v2.00's copy of DrawMaktarChallengeHud (src/levels/02_maktar_nebula/
 * draw_maktar_challenge_hud.c), the level's six-box HUD, with the same flags and helpers. v2.00 lowers the
 * text ids by 0x16A, draws the rB0 title with text_draw_window_medium, picks text_draw_window_medium or text_draw_window_small
 * for the r70 title by language_at_least_two_us2, and takes the r70 and rB0 boxes' position and size
 * from two-row tables indexed by language_at_least_two_us2 (0 or 1). Each table starts where v1.01
 * kept that box's x and keeps its name; the data after each table moved by its 0x10 bytes. */
#include "structs/moby.h"
#include "game/ui.h"

extern s32 g_ui_l02[] __attribute__((sda));
extern f32 g_hud_scale_l02;
extern ViewParams g_view_params_l02;
extern char g_str_hud_number_format[];
extern char g_str_hud_round_name_format[];
extern MaktarChallenge *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);
extern s32 g_hud_text_color __attribute__((sda));

extern s32 g_hud_panel_d_window_height __attribute__((sda));
extern s32 g_hud_panel_d_height __attribute__((sda));
extern s32 g_hud_panel_d_pos_x __attribute__((sda));
extern s32 g_hud_panel_d_pos_y[] __attribute__((sda));
extern s32 g_hud_panel_d_window_left[] __attribute__((sda));
extern s32 g_hud_panel_d_window_right[] __attribute__((sda));
extern s32 g_hud_panel_c_window_height __attribute__((sda));
extern s32 g_hud_panel_c_height __attribute__((sda));
extern s32 g_hud_panel_c_pos_x[][4] SDATA(D_L02_001B13C8);
extern s32 g_hud_panel_c_pos_y[][4] __attribute__((sda));
extern s32 g_hud_panel_c_window_left[][4] __attribute__((sda));
extern s32 g_hud_panel_c_window_right[][4] __attribute__((sda));
extern s32 g_hud_window_b_height __attribute__((sda));
extern s32 g_hud_window_b_box_height __attribute__((sda));
extern s32 g_hud_window_b_x __attribute__((sda));
extern s32 g_hud_window_b_y[] __attribute__((sda));
extern s32 g_hud_window_b_left[] __attribute__((sda));
extern s32 g_hud_window_b_top[] __attribute__((sda));
extern s32 g_hud_window_a_height __attribute__((sda));
extern s32 g_hud_window_a_box_height __attribute__((sda));
extern s32 g_hud_window_a_x[][4] SDATA(D_L02_001B1368);
extern s32 g_hud_window_a_y[][4] __attribute__((sda));
extern s32 g_hud_window_a_left[][4] __attribute__((sda));
extern s32 g_hud_window_a_top[][4] __attribute__((sda));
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

extern int language_at_least_two_us2(void);
extern void gfx_draw_scaled_object_two_axes(char *, f32, s32, f32, f32, f32, f32);
extern s32 sprintf(char *, char *, ...);

#define LBL0(id, c, xv, yv, a1, a2, a3, H, A) { char *ls = image_table_find(D_L02_001A904C[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)hud_label_y_with(ls, (f32)(yv), D_L02_001B3E04, H, A), a1, a2, a3); }
#define LBL4(id, c, xv, yv, a1, a2, a3, H, A) { char *ls = image_table_find(D_L02_001A904C[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)label_y4(ls, (f32)(yv), D_L02_001B3E04, H, A), a1, a2, a3); }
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

extern int g_hud_mode_l02;
HUD_SCALE_Y(g_hud_scale_l02, g_hud_mode_l02)
HUD_LABEL_Y(g_hud_scale_l02, g_hud_mode_l02)
HUD_LABEL_Y_WITH(g_hud_mode_l02)

/* label_y4: hud_label_y_with with the mode test before the rounding and dead stores to value. */
static __inline__ int label_y4(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l02;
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

HUD_SCALE_Y_WITH(g_hud_mode_l02)

typedef struct {
    /* 0x000 */ u8 pad_000[0x60];
    /* 0x060 */ s32 unk_060;
    /* 0x064 */ u8 pad_064[0x6C];
    /* 0x0D0 */ u8 *unk_0D0;
    /* 0x0D4 */ s32 unk_0D4;
    /* 0x0D8 */ u8 pad_0D8[0x48];
    /* 0x120 */ s16 unk_120;
    /* 0x122 */ s16 unk_122;
} DrawMaktarChallengeHudVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
} DrawMaktarChallengeHudVars2;

/* Draws the Maktar challenge HUD: its title, score and status boxes. */
void DrawMaktarChallengeHud_us2(Moby *moby)
{
    char buf[0x40];
    FontWindow r50;
    FontWindow r70;
    FontWindow r90;
    FontWindow rB0;
    FontWindow rD0;
    FontWindow rF0;
    u8 *data;
    u8 *obj;
    DrawMaktarChallengeHudVars2 *pv;
    f32 save;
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

    if (g_ui_l02[0] == 0) {
        return;
    }
    gfx_append_draw_list_packet_c();
    half = 0.5f;
    data = moby->pvars;
    x = hud_scale_y((f32)g_hud_panel_d_pos_x);
    y = hud_scale_y((f32)g_hud_panel_d_pos_y[0]);
    h = hud_scale_y((f32)g_hud_panel_d_height);
    three = 3;
    FontSetWindow(&r50, x, y, g_hud_panel_d_window_left[0], g_hud_panel_d_window_right[0], g_hud_panel_d_window_height, h, 0, three);
    {
    s32 x, y;
    x = (f32)g_hud_panel_c_pos_x[language_at_least_two_us2()][0] * g_hud_scale_l02 + half;
    y = hud_label_y(moby, (f32)g_hud_panel_c_pos_y[language_at_least_two_us2()][0]);
    FontSetWindow(&r70, x, y, g_hud_panel_c_window_left[language_at_least_two_us2()][0], g_hud_panel_c_window_right[language_at_least_two_us2()][0], g_hud_panel_c_window_height, hud_scale_y((f32)g_hud_panel_c_height), 0, three);
    three2 = 3;
    }
    k2 = 1;
    x = hud_scale_y((f32)g_hud_window_b_x);
    do { t = (f32)g_hud_window_b_y[0] * g_hud_scale_l02 + half; y = t; } while (0);
    h = hud_scale_y_with((f32)g_hud_window_b_box_height, g_hud_scale_l02, half, k2);
    FontSetWindow(&r90, x, y, g_hud_window_b_left[0], g_hud_window_b_top[0], g_hud_window_b_height, h, 0, three);
    {
    s32 x, y;
    x = hud_label_y_with(&rB0, (f32)g_hud_window_a_x[language_at_least_two_us2()][0], g_hud_scale_l02, half, 1);
    do { k3 = 1; } while (0);
    y = (f32)g_hud_window_a_y[language_at_least_two_us2()][0] * g_hud_scale_l02 + half;
    FontSetWindow(&rB0, x, y, g_hud_window_a_left[language_at_least_two_us2()][0], g_hud_window_a_top[language_at_least_two_us2()][0], g_hud_window_a_height, hud_scale_y_with((f32)g_hud_window_a_box_height, g_hud_scale_l02, half, k3), 0, three);
    }
    one = 1;
    x = hud_scale_y_with((f32)g_hud_panel_b_pos_x, g_hud_scale_l02, half, k2);
    do { t = (f32)g_hud_panel_b_pos_y[0] * g_hud_scale_l02 + half; y = t; } while (0);
    FontSetWindow(&rF0, x, y, g_hud_panel_b_window_left[0], g_hud_panel_b_window_right[0], g_hud_panel_b_window_height, hud_scale_y_with((f32)g_hud_panel_b_text_y, g_hud_scale_l02, half, one), 0, 3);
    x = hud_scale_y_with((f32)g_hud_window_c_x, g_hud_scale_l02, half, one);
    do { t = (f32)g_hud_window_c_y[0] * g_hud_scale_l02 + half; y = t; } while (0);
    FontSetWindow(&rD0, x, y, g_hud_panel_a_window_left[0], g_hud_panel_a_window_right[0], g_hud_window_c_height, hud_scale_y_with((f32)g_hud_window_c_box_height, g_hud_scale_l02, half, 1), 0, three2);
    save = g_view_params_l02.fov;
    g_view_params_l02.fov = 0.62f;
    UpdateViewContext();
    if (((DrawMaktarChallengeHudVars *)data)->unk_120 == three2) {
        s32 ofs = 0x8710;
        TITLE( k2, 1);
        sprintf_n(buf, g_str_hud_number_format, 0x1E - ((DrawMaktarChallengeHudVars *)data)->unk_0D4 / 60);
        DRAWBUF(text_draw_window_large, &r90);
        DRAW(text_draw_window_medium, &rB0, GetLocalizedString(TEXT_TIME_LEFT));
        LABEL( k2, 1);
        SUM();
        sprintf(buf, g_str_hud_number_format, 15 * ((DrawMaktarChallengeHudVars *)data)->unk_122 + sum - ((DrawMaktarChallengeHudVars *)data)->unk_060);
        DRAWBUF(text_draw_window_large, &r50);
        str = GetLocalizedString(TEXT_ENEMIES_KILLED);
        if (language_at_least_two_us2()) {
            text_draw_window_medium(&r70, g_hud_text_color, str, strlen(str));
        } else {
            text_draw_window_small(&r70, g_hud_text_color, str, strlen(str));
        }
    } else if (((DrawMaktarChallengeHudVars *)data)->unk_120 == 5) {
        s32 ofs = 0x8710;
        TITLE( 1, 1);
        sprintf_n(buf, g_str_hud_number_format, 0x3C - ((DrawMaktarChallengeHudVars *)data)->unk_0D4 / 60);
        DRAWBUF(text_draw_window_large, &r90);
        DRAW(text_draw_window_medium, &rB0, GetLocalizedString(TEXT_TIME_LEFT));
        LABEL( one, one);
        SUM();
        sprintf(buf, g_str_hud_number_format, 15 * ((DrawMaktarChallengeHudVars *)data)->unk_122 + sum - ((DrawMaktarChallengeHudVars *)data)->unk_060);
        DRAWBUF(text_draw_window_large, &r50);
        str = GetLocalizedString(TEXT_ENEMIES_KILLED);
        if (language_at_least_two_us2()) {
            text_draw_window_medium(&r70, g_hud_text_color, str, strlen(str));
        } else {
            text_draw_window_small(&r70, g_hud_text_color, str, strlen(str));
        }
    } else if (((DrawMaktarChallengeHudVars *)data)->unk_120 == 0xC) {
        s32 ofs = 0x8710;
        TITLE( one, one);
        n = 120 - ((DrawMaktarChallengeHudVars *)data)->unk_0D4 / 60;
        sprintf(buf, g_str_hud_number_format, n);
        if (n >= 100) {
            DRAWBUF(text_draw_window_small, &r90);
        } else {
            do { DRAWBUF(text_draw_window_large, &r90); } while (0);
        }
        DRAW(text_draw_window_medium, &rB0, GetLocalizedString(TEXT_TIME_LEFT));
    } else {
        if (((DrawMaktarChallengeHudVars *)data)->unk_0D0 != 0) {
            s32 ofs = 0x8710;
            LABEL( k2, 1);
            LABEL50( 1);
            obj = ((DrawMaktarChallengeHudVars *)data)->unk_0D0;
            switch (((Moby *)obj)->oclass) {
            case MOBY_CLASS_CHAINBLADE:
                pv = ((Moby *)obj)->pvars;
                hud_draw_boss_health_bar(pv->unk_20 / IntToFloat(pv->unk_24));
                LBL4(0x51, g_hud_label_a_word0, g_hud_label_a_word1, g_hud_label_a_word2, g_hud_label_unit_float, 1.0f, 2.0f, half, k2);
                break;
            case MOBY_CLASS_B2_BRAWLER_LEGS:
                pv = ((Moby *)obj)->pvars;
                hud_draw_boss_health_bar(pv->unk_20 / IntToFloat(pv->unk_24));
                LBL4(0x51, g_hud_label_a_word0, g_hud_label_a_word1, g_hud_label_a_word2, g_hud_label_unit_float, 1.0f, 1.0f, half, 1);
                break;
            }
        }
        {
        s32 ofs = 0x8710;
        LBL0(0x4E, g_hud_label_color_b, g_hud_label_e_float0, g_hud_label_e_float1, -1.0f, g_hud_label_unit_float, 0.0f, 0.5f, 1);
        LBL0(0x4F, g_hud_label_color_a, g_hud_label_e_float0, g_hud_label_e_float1, -1.0f, g_hud_label_unit_float, 0.0f, 0.5f, 1);
        }
        sprintf(buf, g_str_hud_round_name_format, ((DrawMaktarChallengeHudVars *)data)->unk_122 + 1, g_arena_challenge_table_2[((DrawMaktarChallengeHudVars *)data)->unk_120]->wave_count);
        DRAWBUF(text_draw_window_large, &rF0);
        DRAW(text_draw_window_small, &rD0, GetLocalizedString(TEXT_ROUND));
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    g_view_params_l02.fov = save;
    UpdateViewContext();
}
