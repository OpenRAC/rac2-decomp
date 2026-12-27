#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/hero.h"
/* draw_level_status_hud_l08_pal, the PAL copy of draw_level_status_hud_l08: the same C, where template sibling draw_level_status_hud_l19_pal. */
/* draw_level_status_hud_l08_pal, the PAL copy of draw_level_status_hud_l19 (draw_level_status_hud_l19): the same C,
   where the four string ids change, the pickup timer g_mining_vehicle_timer_max_l19 is scaled to 50 Hz, and the
   counter text moves 24 pixels left when the language byte g_pal_region_mode is 3.

   Draws the status bar and its two texture labels, the warning and counter texts, the pickup
   icon and its labels. Built with -fno-gcse (as the HUD units hud_draw_timer_b and
   menu_draw_challenge: `half`, `one`, `entry` and the label floats stay in registers) and -g
   (the nop pair before div.s).

   `hero` is one int local that holds the hero's address and later the counter colour. With two
   sets alias analysis has no base for it, so the palette stores stay behind the hero load. */
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int g_screen_width, g_screen_height;
extern int g_current_map_index;
extern unsigned char g_pal_region_mode;
extern int g_level_frame_count_l19;
extern UiState *g_ui_l19;
extern int g_hud_mode_l19;
extern float g_hud_scale_l19;
extern unsigned char g_hud_gauge_alpha_flag0 __attribute__((sda));
extern unsigned char g_hud_gauge_alpha_flag1 __attribute__((sda));
extern unsigned char g_hud_gauge_alpha_flag2 __attribute__((sda));
extern unsigned char g_hud_gauge_alpha_flag3 __attribute__((sda));
extern unsigned char g_hud_gauge_alpha_high __attribute__((sda));
extern unsigned char g_hud_gauge_test_flag0 __attribute__((sda));
extern unsigned char g_hud_gauge_test_flag1 __attribute__((sda));
extern unsigned char g_hud_gauge_test_flag2 __attribute__((sda));
extern unsigned char g_hud_gauge_test_flag3 __attribute__((sda));
extern unsigned char g_hud_gauge_test_flag4 __attribute__((sda));
extern unsigned char g_hud_gauge_test_flag5 __attribute__((sda));
extern unsigned char g_hud_gauge_test_flag6 __attribute__((sda));
extern unsigned char g_hud_gauge_test_high __attribute__((sda));
extern int g_hud_bar_y_offset_l19 __attribute__((sda));
extern int g_mining_vehicle_timer_max_l19 __attribute__((sda));
extern float g_hud_bar_slide_dx __attribute__((sda));
extern float g_hud_bar_slide_dy __attribute__((sda));
extern float g_hud_bar_top_base __attribute__((sda));
extern float g_hud_bar_right_margin_l19 __attribute__((sda));
extern int g_hud_text_x_inset __attribute__((sda));
extern int g_hud_label_x_inset __attribute__((sda));
extern int g_hud_label_y_inset __attribute__((sda));
extern float g_hud_scale_ease_sub __attribute__((sda));
extern float g_hud_text_scale __attribute__((sda));
extern float g_hud_scale_bias __attribute__((sda));
extern float g_hud_scale_factor __attribute__((sda));
extern float g_hud_scale_start __attribute__((sda));
extern float g_hud_scale_end __attribute__((sda));
extern float g_hud_rect_left __attribute__((sda));
extern float g_hud_bar_height __attribute__((sda));
extern float g_hud_rect_width __attribute__((sda));
extern float g_hud_size_value __attribute__((sda));
extern unsigned int g_hud_color_start __attribute__((sda));
extern unsigned int g_hud_color_end __attribute__((sda));
extern float g_hud_label_y_base __attribute__((sda));
extern float g_hud_bar_threshold_l19 __attribute__((sda));
typedef struct { unsigned char pad[0xA4]; float level; } HudState;
static __inline__ unsigned long PackGaugeFlag(unsigned long flags, unsigned char value, int shift)
{
    return flags | ((unsigned long)value << shift);
}

/* A screen coordinate scaled for the display, offset in display mode `active`. */
static __inline__ int hud_coord(int mode, float value, float half, int active, float offset)
{
    float scaled = value * g_hud_scale_l19 + half;
    if (mode == active)
        return (int)(scaled + offset);
    return (int)scaled;
}

/* The status bar's height (a float) scaled for the display and rounded. scaled_coord's
   display-mode test, on the display mode its caller has already read (as scaled_screen_size(mode,
   ...) in src/game/ui/menus/old_options_page_draw.c takes it), compared with the 1 its caller's own test uses. The test
   has no effect on the result: flow deletes it after allocation. */
static __inline__ int hud_size(int mode, float value, float scale, float half)
{
    float scaled = value * scale + half;
    int result = scaled;

    if (result != 0 && mode == 1)
        scaled = 1.0f;
    return result;
}

/* A coordinate scaled for the display and rounded to a whole pixel (upstream's scaled_coord,
   src/levels/02_maktar_nebula/arena_draw_info_panel.c). The display-mode test has no effect on the
   result: flow deletes it after allocation. */
static __inline__ int scaled_coord(int value, float scale, float half, int active)
{
    int mode = g_hud_mode_l19;
    float scaled = (float)value * scale + half;
    int result = scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* A label's y coordinate (a text line or a sprite) scaled for the display and rounded to a whole
   pixel. Its display-mode and handle tests do not change the result: flow deletes them after
   allocation, as with scaled_coord in src/levels/02_maktar_nebula/arena_draw_info_panel.c. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l19;
    float scaled = value * scale + half;
    int result = scaled;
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

/* Draws one centred texture label. */
static __inline__ void sprite(char *object, int col, float x, int y, float x_scale, float y_scale, float frame)
{
    gfx_draw_scaled_object_two_axes(object, col, x, (float)y, x_scale, y_scale, frame);
}

/* The status bar's bottom edge. */
static __inline__ int hud_bar_bottom(void)
{
    int mode = g_hud_mode_l19;
    int screen_height = g_screen_height;
    float scaled = g_hud_bar_height * g_hud_scale_l19 + 0.5f;
    float scale = g_hud_scale_l19;
    int y;

    if (mode == 1)
        y = (int)(scaled + -4.0f);
    else
        y = scaled;
    return screen_height - y + hud_size(mode, g_hud_size_value, scale, 0.5f);
}

/* Draws the level's heads-up display: the health bar with its labels, the warning and counter text, and the pickup icon (PAL version). */
int draw_level_status_hud_l08_pal(void)
{
    unsigned int colors[4];
    struct Palette { unsigned int a,b; } palette;
    char text[64];
    int hero = (int)((u8 *)&g_hero);
    Moby *hero_moby = *(unsigned char **)(hero + 0x1830);
    HudState *state = hero_moby->pvars;
    int mask = -1;

    if (*(float *)(hero + 0x183C) < *(float *)(hero + 0x1840) * 0.25f)
        if ((g_level_frame_count_l19 / 90) & 1) mask = 0xFF0F0FFF;
    {
        unsigned long test, alpha;
        test = g_hud_gauge_test_flag0;
        test = PackGaugeFlag(test, g_hud_gauge_test_flag1, 1);
        test = PackGaugeFlag(test, g_hud_gauge_test_flag2, 4);
        test = PackGaugeFlag(test, g_hud_gauge_test_flag3, 12);
        test = PackGaugeFlag(test, g_hud_gauge_test_flag4, 14);
        test = PackGaugeFlag(test, g_hud_gauge_test_flag5, 15);
        alpha = g_hud_gauge_alpha_flag0;
        alpha = PackGaugeFlag(alpha, g_hud_gauge_alpha_flag1, 2);
        test = PackGaugeFlag(test, g_hud_gauge_test_flag6, 16);
        alpha = PackGaugeFlag(alpha, g_hud_gauge_alpha_flag2, 4);
        alpha = PackGaugeFlag(alpha, g_hud_gauge_alpha_flag3, 6);
        gfx_append_vectors_to_packet(2, 0x47, test | ((unsigned long)g_hud_gauge_test_high << 17),
            0x42, alpha | ((unsigned long)g_hud_gauge_alpha_high << 32));
    }
    FastDecTimer(((unsigned char *)state) + 0x8E);
    if (g_ui_l19) {
        float delta, ratio;
        unsigned char *str;
        int y;
        float x;
        unsigned int bar_color_low, bar_color_high;
        int entry;
        float fade, z;
        entry = 0x8710;
        hero_begin_saved_float_hold();
        hero_set_saved_float_and_update();
        str = (unsigned char *)image_table_find((unsigned char *)((u8 *)g_ui_l19 + entry),0xA8);
        x = (float)(g_screen_width / 2);
        y = label_y(str, g_hud_label_y_base, g_hud_scale_l19, 0.5f, 1);
        fade = 1.0f;
        z = 0.0f;
        sprite(str, mask & 0x60442D00, x, g_screen_height / 2 + y, fade, fade, z);
        str = (unsigned char *)image_table_find((unsigned char *)((u8 *)g_ui_l19 + entry),0xA9);
        x = (float)(g_screen_width / 2);
        y = label_y(str, g_hud_label_y_base, g_hud_scale_l19, 0.5f, 1);
        sprite(str, mask & 0x55F0C070, x, g_screen_height / 2 + y, fade, fade, z);
        delta = *(float *)(hero + 0x183C) - state->level;
        delta *= 0.2f;
        {
            float magnitude = math_fabs(delta);
            if (magnitude > fade) delta /= magnitude;
        }
        bar_color_low = g_hud_color_start;
        bar_color_high = g_hud_color_end;
        state->level += delta;
        ratio = state->level / *(float *)(hero + 0x1840);
        palette.a = bar_color_low;
        palette.b = bar_color_high;
        *(struct Palette *)colors = palette;
        colors[1] = FastTweenColor(bar_color_low,bar_color_high,ratio);
        gfx_draw_screen_rectangle((int)g_hud_rect_left,
            g_screen_height - hud_coord(g_hud_mode_l19, g_hud_bar_height, 0.5f, 1, -4.0f),
            (int)(g_hud_rect_left + g_hud_rect_width * ratio),
            hud_bar_bottom(),
            0xFFFFF1, colors);
        hero_end_saved_float_hold();
    }
    if (g_current_map_index == LEVEL_TABORA || g_current_map_index == LEVEL_GRELBIN) {
        unsigned char *str;
        if (*(short *)(((unsigned char *)state) + 0x8E)) {
            float ratio, scale, alpha;
            int color;
            if (*(short *)(((unsigned char *)state) + 0x8E) == 1) snd_play_from_class_bank(3,0,hero_moby,0x85C);
            ratio = IntToFloat(180-*(short *)(((unsigned char *)state) + 0x8E)) / IntToFloat(180);
            scale = g_hud_scale_start + (g_hud_scale_end-g_hud_scale_ease_sub)*math_ease_out_quad(ratio);
            alpha = IntegerPower(3,1.0f-ratio)*127.0f;
            color = FloatToInt(alpha*0.5f) << 24;
            str = GetLocalizedString(TEXT_GOT_RARITANIUM_2F59);
            DrawCenteredScaledText(g_screen_width-g_hud_label_x_inset,g_screen_height-hud_coord(g_hud_mode_l19, (float)g_hud_label_y_inset, 0.5f, 1, -6.0f),
                (color|0x80)&mask,str,0x11,scale*0.96f);
            color = FloatToInt(alpha*0.75f) << 24;
            DrawCenteredScaledText(g_screen_width-g_hud_label_x_inset,g_screen_height-hud_coord(g_hud_mode_l19, (float)g_hud_label_y_inset, 0.5f, 1, -6.0f),
                (color|0x800000)&mask,str,0x11,scale*0.98f);
            color = FloatToInt(alpha) << 24;
            DrawCenteredScaledText(g_screen_width-g_hud_label_x_inset,g_screen_height-hud_coord(g_hud_mode_l19, (float)g_hud_label_y_inset, 0.5f, 1, -6.0f),
                (color|0x808080)&mask,str,0x11,scale);
        } else if (*(int *)(((unsigned char *)state) + 0x6C)) {
            if (*(float *)(((unsigned char *)state) + 0x68) > g_hud_bar_threshold_l19) {
                int x, y, pad;
                char *line;
                str = GetLocalizedString(TEXT_RARITANIUM_AT_M);
                thread_call_var_args_worker(text,str,FloatToInt(*(float *)(((unsigned char *)state) + 0x68)));
                line = text;
                pad = g_pal_region_mode == 3 ? 24 : 0;
                x = g_screen_width-g_hud_text_x_inset-pad;
                y = g_screen_height-hud_coord(g_hud_mode_l19, (float)g_hud_label_y_inset, 0.5f, 1, -6.0f);
                hero = 0x80FFDE8D; /* From here on `hero` is the counter'state colour. */
                hero = mask & hero;
                text_draw_medium(x,y,(unsigned int)hero,line,strlen(line));
            } else if (g_pad_state.held & PAD_SQUARE) {
                str = GetLocalizedString(TEXT_RETRIEVING);
                DrawCenteredScaledText(g_screen_width-g_hud_label_x_inset,g_screen_height-hud_coord(g_hud_mode_l19, (float)g_hud_label_y_inset, 0.5f, 1, -6.0f),
                    (unsigned int)(mask&0x80F0F0F0),str,0xD,g_hud_text_scale);
            } else {
                float scale;
                scale = math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l19)*0.1f);
                scale = FastSin(scale);
                scale = g_hud_scale_bias + g_hud_scale_factor*scale;
                str = GetLocalizedString(TEXT_TO_DRILL);
                DrawCenteredScaledText(g_screen_width-g_hud_label_x_inset,g_screen_height-hud_coord(g_hud_mode_l19, (float)g_hud_label_y_inset, 0.5f, 1, -6.0f),
                    (unsigned int)(mask&0x80F0F0F0),str,0x11,scale);
            }
        }
        if (((unsigned char *)state)[0x8A]) {
            float ratio, width, height, dx, dy, top;
            int color, tex, x, y, a, b, alpha;
            ratio = IntToFloat(*(short *)(((unsigned char *)state) + 0x88))/IntToFloat(PAL_FRAMES(g_mining_vehicle_timer_max_l19));
            width = math_square(ratio)*32.0f;
            height = math_square(ratio)*24.0f;
            dx = g_hud_bar_slide_dx*math_ease_out_quad(ratio);
            dy = g_hud_bar_slide_dy*math_ease_out_quad(ratio);
            color = FloatToInt(ratio*128.0f)<<24;
            top = 16.0f-width*0.5f;
            if (g_ui_l19) {
                hero_begin_saved_float_hold();
                hero_set_saved_float_and_update();
                alpha = FloatToInt(IntToFloat(96)*ratio)<<24;
                str = (unsigned char *)image_table_find(g_ui_l19->images,0xAA);
                gfx_draw_scaled_object_two_axes(str,
                    (alpha|0x442D00)&mask,
                    (float)(g_screen_width/2+32)-dx,(float)(g_screen_height/2+g_hud_bar_y_offset_l19),1.0f,1.0f,0.0f);
                alpha = FloatToInt(IntToFloat(85)*ratio)<<24;
                str = (unsigned char *)image_table_find(g_ui_l19->images,0xAB);
                gfx_draw_scaled_object_two_axes(str,
                    (alpha|0xF0C070)&mask,
                    (float)(g_screen_width/2+32)-dx,(float)(g_screen_height/2+g_hud_bar_y_offset_l19),1.0f,1.0f,0.0f);
                hero_end_saved_float_hold();
            }
            if (((unsigned char *)state)[0x8A] < 3) {
                int icon_color=color|0xF0F0B0;
                colors[0]=icon_color;
                colors[1]=icon_color;
                colors[2]=icon_color;
                colors[3]=icon_color;
                tex=GetIconFrame(0xEAA2,3);
                x=FloatToInt((float)g_screen_width-g_hud_bar_right_margin_l19-dy);
                y=FloatToInt(g_hud_bar_top_base+(float)g_hud_bar_y_offset_l19+(float)*(short *)(((unsigned char *)state) + 0x8C)+top);
                y=scaled_coord(y,g_hud_scale_l19,0.5f,1);
                a=FloatToInt(height);
                b=FloatToInt(height);
                hud_draw_sprite_gradient(tex,x,y,a,b,colors);
            }
        }
        radar_draw(hero_moby);
    }
    gfx_append_vectors_to_packet(2,0x47,0x5340B,0x42,0x8000000044ULL);
    *(float *)(((unsigned char *)state) + 0x68)=1000000.0f;
    *(int *)(((unsigned char *)state) + 0x6C)=0;
    return 1;
}
