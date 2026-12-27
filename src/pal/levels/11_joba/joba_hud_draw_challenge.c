#include "common.h"
#include "globals/view_params.h"
#include "structs/gs_packet.h"
#include "structs/font_window.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/gameplay.h"

extern void VU1_addGSregister(u32 final_word, u64 value);
extern void gfx_append_draw_list_packet_c(void);
/* joba_hud_draw_challenge_pal: the PAL copy of v2.00's joba_hud_draw_challenge_us2
 * (src/us2/levels/11_joba/joba_hud_draw_challenge.c), itself the v2.00 copy of joba_hud_draw_challenge, the Joba
 * six-box HUD. The same C, flags and helpers, with PAL's text ids, and its countdowns and clock read
 * the 50 Hz frame counter: seconds are frames / 50 and minutes frames / 3000 (v2.00: / 60, / 3600).
 * Built with -frac2-frame-pointer-liveness, as in v2.00: the flag lets flow2 drop a dead set-once
 * store left in $fp. */
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "game/ui.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaHudDraw2Vars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0x3C];
    /* 0x180 */ void *unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ s32 elapsed_frames;
    /* 0x18C */ u8 pad_18C[0x64];
    /* 0x1F0 */ s16 unk_1F0;
    /* 0x1F2 */ s16 unk_1F2;
} JobaHudDraw2Vars;

extern s32 g_ui_l11[] __attribute__((sda));
extern f32 g_hud_scale_l11;
extern ViewParams g_view_params_l11;
extern char g_str_number_format[];
extern char g_str_time_format[];
extern char g_str_wave_number_format[];
extern char g_str_wave_name_format[];
extern s32 g_arena_wave_kill_targets_a[] SDATA(D_L11_001B14B8);
extern s32 g_arena_wave_kill_targets_b[] SDATA(D_L11_001B14D0);
extern s32 g_arena_wave_kill_targets_c[] SDATA(D_L11_001B14D8);
extern s16 *g_arena_challenge_table_2_l11[] SDATA(D_L11_001B14F8);
extern s32 g_challenge_hud_text_color __attribute__((sda));

extern s32 g_challenge_hud_f_window_flags __attribute__((sda));
extern s32 g_challenge_hud_f_height __attribute__((sda));
extern s32 g_challenge_hud_f_x __attribute__((sda));
extern s32 g_challenge_hud_f_y[] __attribute__((sda));
extern s32 g_challenge_hud_f_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_f_window_right[] __attribute__((sda));
extern s32 g_challenge_hud_e_window_flags __attribute__((sda));
extern s32 g_challenge_hud_e_height __attribute__((sda));
extern s32 g_challenge_hud_e_x[][4] SDATA(D_L11_001B1788);
extern s32 g_challenge_hud_e_y[][4] __attribute__((sda));
extern s32 g_challenge_hud_e_window_left[][4] __attribute__((sda));
extern s32 g_challenge_hud_e_window_right[][4] __attribute__((sda));
extern s32 g_challenge_hud_b_window_flags __attribute__((sda));
extern s32 g_challenge_hud_b_height __attribute__((sda));
extern s32 g_challenge_hud_b_x __attribute__((sda));
extern s32 g_challenge_hud_b_y[] __attribute__((sda));
extern s32 g_challenge_hud_b_window_left[] __attribute__((sda));
extern s32 g_challenge_hud_b_window_right[] __attribute__((sda));
extern s32 g_challenge_hud_a_window_flags __attribute__((sda));
extern s32 g_challenge_hud_a_height __attribute__((sda));
extern s32 g_challenge_hud_a_x[][4] SDATA(D_L11_001B1728);
extern s32 g_challenge_hud_a_y[][4] __attribute__((sda));
extern s32 g_challenge_hud_a_window_left[][4] __attribute__((sda));
extern s32 g_challenge_hud_a_window_right[][4] __attribute__((sda));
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

extern int pal_language_at_least_two(void);
extern void gfx_draw_scaled_object_two_axes(char *, f32, s32, f32, f32, f32, f32);
extern s32 sprintf(char *, char *, ...);

extern s32 g_hud_coord_mode;
#define LBL(id, c, xv, yv, a1, a2, a3, A) { char *ls = (char *)image_table_find(D_L11_001A904C[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)label_y(ls, (yv), D_L11_001B3E04, half, A), a1, a2, a3); }
#define LBL4(id, c, xv, yv, a1, a2, a3, A) { char *ls = (char *)image_table_find(D_L11_001A904C[0] + ofs, id); gfx_draw_scaled_object_two_axes(ls, xv, c, (f32)label_y4(ls, (yv), D_L11_001B3E04, half, A), a1, a2, a3); }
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

static __inline__ int label_y(JobaHudDraw2Vars *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_coord_mode;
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

static __inline__ int hud_coord(float value, float scale, float half, int active)
{
    int mode = g_hud_coord_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
    int copy;

    if (mode == active)
        scaled = scale;
    if (result != 0)
        scaled = scale;
    copy = result;
    if (copy != 0)
        scaled = half;
    return result;
}

/* Draws the Joba arena challenge HUD for the running challenge: timers or kill counters, the
   wave label and the boss health bar (PAL: 50 Hz frame counter; PAL copy of joba_hud_draw_challenge). */
void joba_hud_draw_challenge_pal(Moby *moby)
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
    EnemyVars *boss_vars;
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

    if (g_ui_l11[0] == 0) {
        return;
    }
    gfx_append_draw_list_packet_c();
    half = 0.5f;
    data = moby->pvars;
    x = hud_coord((f32)g_challenge_hud_f_x, g_hud_scale_l11, half, 1);
    y = hud_coord((f32)g_challenge_hud_f_y[0], g_hud_scale_l11, half, 1);
    height = hud_coord((f32)g_challenge_hud_f_height, g_hud_scale_l11, half, 1);
    three = 3;
    FontSetWindow(&count_window, x, y, g_challenge_hud_f_window_left[0], g_challenge_hud_f_window_right[0], g_challenge_hud_f_window_flags, height, 0, three);
    {
    s32 x, y;
    x = label_y(&count_label_window, (f32)g_challenge_hud_e_x[pal_language_at_least_two()][0], g_hud_scale_l11, half, 1);
    y = label_y(data, (f32)g_challenge_hud_e_y[pal_language_at_least_two()][0], g_hud_scale_l11, half, 1);
    FontSetWindow(&count_label_window, x, y, g_challenge_hud_e_window_left[pal_language_at_least_two()][0], g_challenge_hud_e_window_right[pal_language_at_least_two()][0], g_challenge_hud_e_window_flags, hud_coord((f32)g_challenge_hud_e_height, g_hud_scale_l11, half, 1), 0, three);
    }
    x = hud_coord((f32)g_challenge_hud_b_x, g_hud_scale_l11, half, 1);
    do { scaled = (f32)g_challenge_hud_b_y[0] * g_hud_scale_l11 + half; y = scaled; } while (0);
    height = hud_coord((f32)g_challenge_hud_b_height, g_hud_scale_l11, half, 1);
    FontSetWindow(&time_window, x, y, g_challenge_hud_b_window_left[0], g_challenge_hud_b_window_right[0], g_challenge_hud_b_window_flags, height, 0, three);
    three2 = 3;
    {
    s32 x, y;
    x = label_y(moby, (f32)g_challenge_hud_a_x[pal_language_at_least_two()][0], g_hud_scale_l11, half, 1);
    k3 = 1;
    y = label_y(&time_label_window, (f32)g_challenge_hud_a_y[pal_language_at_least_two()][0], g_hud_scale_l11, half, k3);
    FontSetWindow(&time_label_window, x, y, g_challenge_hud_a_window_left[pal_language_at_least_two()][0], g_challenge_hud_a_window_right[pal_language_at_least_two()][0], g_challenge_hud_a_window_flags, hud_coord((f32)g_challenge_hud_a_height, g_hud_scale_l11, half, k3), 0, three);
    }
    x = hud_coord((f32)g_challenge_hud_d_x, g_hud_scale_l11, half, 1);
    y = hud_coord((f32)g_challenge_hud_d_y[0], g_hud_scale_l11, half, 1);
    FontSetWindow(&wave_window, x, y, g_challenge_hud_d_window_left[0], g_challenge_hud_d_window_right[0], g_challenge_hud_d_window_flags, hud_coord((f32)g_challenge_hud_d_height, g_hud_scale_l11, half, 1), 0, three2);
    x = hud_coord((f32)g_challenge_hud_c_x, g_hud_scale_l11, half, k3);
    do { scaled = (f32)g_challenge_hud_c_y[0] * g_hud_scale_l11 + half; y = scaled; } while (0);
    three3 = 3;
    FontSetWindow(&wave_label_window, x, y, g_challenge_hud_c_window_left[0], g_challenge_hud_c_window_right[0], g_challenge_hud_c_window_flags, hud_coord((f32)g_challenge_hud_c_height, g_hud_scale_l11, half, k3), 0, three3);
    one = 1;
    k2 = 1;
    saved_scale = g_view_params_l11.fov;
    g_view_params_l11.fov = 0.62f;
    UpdateViewContext();
    k2 = 1;
    /* The moby's pvars + 0x1F0 is the challenge number and + 0x1F2 the wave; challenges 5, 8, 9
       and 12 have their own timer layouts. */
    if (*(s16 *)(data + 0x1F0) == 5) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        sprintf_n(buf, g_str_number_format, 0x5A - *(s32 *)(data + 0x188) / 50);
        DRAWBUF(text_draw_window_large, &time_window);
        DRAW(text_draw_window_medium, &time_label_window, ((char *)GetLocalizedString(0xE88)));
        LABEL( k3, k2);
        SUM();
        sprintf_n(buf, g_str_number_format, g_arena_wave_kill_targets_a[*(s16 *)(data + 0x1F2)] + sum - *(s32 *)(data + 0x140));
        DRAWBUF(text_draw_window_large, &count_window);
        str = (char *)GetLocalizedString(0xE86);
        if (pal_language_at_least_two()) {
            text_draw_window_medium(&count_label_window, g_challenge_hud_text_color, str, strlen(str));
        } else {
            text_draw_window_small(&count_label_window, g_challenge_hud_text_color, str, strlen(str));
        }
    } else if (*(s16 *)(data + 0x1F0) == 9) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        elapsed_frames = *(s32 *)(data + 0x188);
        { s32 minutes_left = 2 - elapsed_frames / 3000; s32 seconds_left = 0x3B - elapsed_frames / 50 % 60; sprintf_n(buf, g_str_time_format, minutes_left, seconds_left); }
        DRAWBUF(text_draw_window_medium, &time_window);
        DRAW(text_draw_window_medium, &time_label_window, ((char *)GetLocalizedString(0xE88)));
        LABEL( k3, one);
        LABEL50( one);
        boss_vars = *(u8 **)(*(u8 **)(data + 0x180) + 0x68);
        hud_draw_boss_health_bar(boss_vars->info.health / IntToFloat(boss_vars->info.max_health));
        LBL4(0xE3, g_challenge_icon_color, g_challenge_icon_x, g_challenge_icon_y, g_challenge_label_scale, 1.0f, 1.0f, k2);
    } else if (*(s16 *)(data + 0x1F0) == 8) {
        s32 ofs = 0x8710;
        TITLE( k3, 1);
        sprintf_n(buf, g_str_number_format, 60 - *(s32 *)(data + 0x188) / 50);
        DRAWBUF(text_draw_window_large, &time_window);
        DRAW(text_draw_window_medium, &time_label_window, ((char *)GetLocalizedString(0xE88)));
        LABEL( k2, 1);
        SUM();
        sprintf_n(buf, g_str_number_format, g_arena_wave_kill_targets_b[*(s16 *)(data + 0x1F2)] + sum - *(s32 *)(data + 0x140));
        DRAWBUF(text_draw_window_large, &count_window);
        str = (char *)GetLocalizedString(0xE86);
        if (pal_language_at_least_two()) {
            text_draw_window_medium(&count_label_window, g_challenge_hud_text_color, str, strlen(str));
        } else {
            text_draw_window_small(&count_label_window, g_challenge_hud_text_color, str, strlen(str));
        }
    } else if (*(s16 *)(data + 0x1F0) == 0xC) {
        s32 ofs = 0x8710;
        TITLE(1, 1);
        n = 100 - *(s32 *)(data + 0x188) / 50;
        sprintf_n(buf, g_str_number_format, n);
        if (n >= 100) {
            DRAWBUF(text_draw_window_small, &time_window);
        } else {
            do { DRAWBUF(text_draw_window_large, &time_window); } while (0);
        }
        DRAW(text_draw_window_medium, &time_label_window, ((char *)GetLocalizedString(0xE88)));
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
            str = (char *)GetLocalizedString(0xE86);
        if (pal_language_at_least_two()) {
            text_draw_window_medium(&count_label_window, g_challenge_hud_text_color, str, strlen(str));
        } else {
            text_draw_window_small(&count_label_window, g_challenge_hud_text_color, str, strlen(str));
        }
        }
    } else {
        if (*(u8 **)(data + 0x180) != 0) {
            s32 ofs = 0x8710;
            LABEL( one, k3);
            LABEL50( 1);
            obj = *(u8 **)(data + 0x180);
            switch (((Moby *)obj)->oclass) {
            case MOBY_CLASS_ROTOR_GROUP_STATE:
                boss_vars = ((Moby *)obj)->pvars;
                if (boss_vars->info.health > 0.0f) {
                    hud_draw_boss_health_bar(boss_vars->info.health / IntToFloat(boss_vars->info.max_health));
                }
                LBL4(0xE3, g_challenge_icon_color, g_challenge_icon_x, g_challenge_icon_y, g_challenge_label_scale, 1.0f, 1.0f, 1);
                break;
            case MOBY_CLASS_ARACHNOID:
                boss_vars = ((Moby *)obj)->pvars;
                hud_draw_boss_health_bar(boss_vars->info.health / IntToFloat(boss_vars->info.max_health));
                LBL4(0xE3, g_challenge_icon_color, g_challenge_icon_x, g_challenge_icon_y, g_challenge_label_scale, 1.0f, 2.0f, one);
                break;
            }
        }
        {
            s32 ofs = 0x8710; f32 half = 0.5f;
            LBL(0x4E, g_challenge_label_color_b, g_challenge_label_d_x, g_challenge_label_d_y, -1.0f, g_challenge_label_scale, 0.0f, k2);
            LBL(0x4F, g_challenge_label_color_a, g_challenge_label_d_x, g_challenge_label_d_y, -1.0f, g_challenge_label_scale, 0.0f, k3);
        }
        if (*(s16 *)(data + 0x1F0) == 0xA) {
            sprintf_n(buf, g_str_wave_number_format, *(s16 *)(data + 0x1F2) + 1);
        } else {
            sprintf_n(buf, g_str_wave_name_format, *(s16 *)(data + 0x1F2) + 1, *g_arena_challenge_table_2_l11[*(s16 *)(data + 0x1F0)]);
        }
        DRAWBUF(text_draw_window_large, &wave_window);
        DRAW(text_draw_window_small, &wave_label_window, ((char *)GetLocalizedString(0xE85)));
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    g_view_params_l11.fov = saved_scale;
    UpdateViewContext();
}
