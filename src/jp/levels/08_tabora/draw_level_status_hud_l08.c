#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_kr.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/text.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/hero.h"
/* draw_level_status_hud_l08_jp, the Japanese copy of draw_level_status_hud_l08
   (src/levels/08_tabora/draw_level_status_hud_l08.c): draws the status bar and its two texture labels, the
   warning and counter texts, the pickup icon and its labels. The same C, with the text ids of this release,
   and the counter text moved 24 pixels left when the language byte g_display_mode_index_jp is 3.

   Built with -fno-gcse (as the HUD units hud_draw_timer_b and menu_draw_challenge: `half`, `one`,
   `entry` and the label floats stay in registers) and -g (the nop pair before div.s).

   `hero` is one int local that holds the hero's address and later the counter colour. With two
   sets alias analysis has no base for it, so the palette stores stay behind the hero load. */
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void text_draw_small_l00_jp(int, int y, u64 style, void *text, int length);

typedef struct { unsigned char pad[0xA4]; float level; } HudState;

extern int g_screen_width, g_screen_height;
extern int g_current_map_index;
extern unsigned char g_display_mode_index_jp;
extern int g_level_frame_count_l08;
extern UiState *g_ui_l08;
extern int g_hud_mode_l08;
extern float g_hud_scale_l08;
extern unsigned char g_hud_bar_alpha_flag_a __attribute__((sda));
extern unsigned char g_hud_bar_alpha_flag_b __attribute__((sda));
extern unsigned char g_hud_bar_alpha_flag_c __attribute__((sda));
extern unsigned char g_hud_bar_alpha_flag_d __attribute__((sda));
extern unsigned char g_hud_bar_alpha_high_flag __attribute__((sda));
extern unsigned char g_hud_bar_test_flag_a __attribute__((sda));
extern unsigned char g_hud_bar_test_flag_b __attribute__((sda));
extern unsigned char g_hud_bar_test_flag_c __attribute__((sda));
extern unsigned char g_hud_bar_test_flag_d __attribute__((sda));
extern unsigned char g_hud_bar_test_flag_e __attribute__((sda));
extern unsigned char g_hud_bar_test_flag_f __attribute__((sda));
extern unsigned char g_hud_bar_test_flag_g __attribute__((sda));
extern unsigned char g_hud_bar_test_high_flag __attribute__((sda));
extern int g_hud_bar_y_offset_l08 __attribute__((sda));
extern int g_mining_vehicle_timer_max __attribute__((sda));
extern float g_hud_bar_slide_x __attribute__((sda));
extern float g_hud_bar_slide_y __attribute__((sda));
extern float g_hud_bar_top_offset __attribute__((sda));
extern float g_hud_bar_right_margin_l08 __attribute__((sda));
extern int g_hud_bar_text_x_margin __attribute__((sda));
extern int g_hud_bar_label_x_margin __attribute__((sda));
extern int g_hud_bar_label_y_offset __attribute__((sda));
extern float g_hud_bar_scale_from __attribute__((sda));
extern float g_hud_bar_text_param __attribute__((sda));
extern float g_hud_bar_scale_base __attribute__((sda));
extern float g_hud_bar_scale_mult __attribute__((sda));
extern float g_hud_bar_scale_start __attribute__((sda));
extern float g_hud_bar_scale_end __attribute__((sda));
extern float g_hud_bar_rect_x __attribute__((sda));
extern float g_hud_bar_rect_y __attribute__((sda));
extern float g_hud_bar_rect_width __attribute__((sda));
extern float g_hud_bar_size_param __attribute__((sda));
extern unsigned int g_hud_bar_color_a __attribute__((sda));
extern unsigned int g_hud_bar_color_b __attribute__((sda));
extern float g_hud_bar_label_y __attribute__((sda));
extern float g_hud_bar_threshold_l08 __attribute__((sda));
static __inline__ unsigned long PackGaugeFlag(unsigned long flags, unsigned char value, int shift)
{
    return flags | ((unsigned long)value << shift);
}

/* A screen coordinate scaled for the display, offset in display mode `active`. */
static __inline__ int hud_coord(int mode, float value, float half, int active, float offset)
{
    float scaled = value * g_hud_scale_l08 + half;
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
    int mode = g_hud_mode_l08;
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
    int mode = g_hud_mode_l08;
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
    int mode = g_hud_mode_l08;
    int screen_height = g_screen_height;
    float scaled = g_hud_bar_rect_y * g_hud_scale_l08 + 0.5f;
    float scale = g_hud_scale_l08;
    int y;

    if (mode == 1)
        y = (int)(scaled + -4.0f);
    else
        y = scaled;
    return screen_height - y + hud_size(mode, g_hud_bar_size_param, scale, 0.5f);
}

/* Draws the level status HUD: the status bar and its labels, warning and counter texts and the pickup icon. */
int draw_level_status_hud_l08_jp(void)
{
    unsigned int colors[4];
    struct Palette { unsigned int a,b; } palette;
    char text[64];
    int hero = (int)((u8 *)&g_hero);
    Moby *hero_moby = *(unsigned char **)(hero + 0x1830);
    HudState *s = hero_moby->pvars;
    int mask = -1;

    if (((Hero *)hero)->ship_hp < ((Hero *)hero)->ship_hp_max * 0.25f)
        if ((g_level_frame_count_l08 / 90) & 1) mask = 0xFF0F0FFF;
    {
        unsigned long test, alpha;
        test = g_hud_bar_test_flag_a;
        test = PackGaugeFlag(test, g_hud_bar_test_flag_b, 1);
        test = PackGaugeFlag(test, g_hud_bar_test_flag_c, 4);
        test = PackGaugeFlag(test, g_hud_bar_test_flag_d, 12);
        test = PackGaugeFlag(test, g_hud_bar_test_flag_e, 14);
        test = PackGaugeFlag(test, g_hud_bar_test_flag_f, 15);
        alpha = g_hud_bar_alpha_flag_a;
        alpha = PackGaugeFlag(alpha, g_hud_bar_alpha_flag_b, 2);
        test = PackGaugeFlag(test, g_hud_bar_test_flag_g, 16);
        alpha = PackGaugeFlag(alpha, g_hud_bar_alpha_flag_c, 4);
        alpha = PackGaugeFlag(alpha, g_hud_bar_alpha_flag_d, 6);
        gfx_append_vectors_to_packet(2, 0x47, test | ((unsigned long)g_hud_bar_test_high_flag << 17),
            0x42, alpha | ((unsigned long)g_hud_bar_alpha_high_flag << 32));
    }
    FastDecTimer(((unsigned char *)s) + 0x8E);
    if (g_ui_l08) {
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
        str = (unsigned char *)image_table_find((unsigned char *)((u8 *)g_ui_l08 + entry),0xA8);
        x = (float)(g_screen_width / 2);
        y = label_y(str, g_hud_bar_label_y, g_hud_scale_l08, 0.5f, 1);
        fade = 1.0f;
        z = 0.0f;
        sprite(str, mask & 0x60442D00, x, g_screen_height / 2 + y, fade, fade, z);
        str = (unsigned char *)image_table_find((unsigned char *)((u8 *)g_ui_l08 + entry),0xA9);
        x = (float)(g_screen_width / 2);
        y = label_y(str, g_hud_bar_label_y, g_hud_scale_l08, 0.5f, 1);
        sprite(str, mask & 0x55F0C070, x, g_screen_height / 2 + y, fade, fade, z);
        delta = *(float *)(hero + 0x183C) - s->level;
        delta *= 0.2f;
        {
            float magnitude = math_fabs(delta);
            if (magnitude > fade) delta /= magnitude;
        }
        bar_color_low = g_hud_bar_color_a;
        bar_color_high = g_hud_bar_color_b;
        s->level += delta;
        ratio = s->level / *(float *)(hero + 0x1840);
        palette.a = bar_color_low;
        palette.b = bar_color_high;
        *(struct Palette *)colors = palette;
        colors[1] = FastTweenColor(bar_color_low,bar_color_high,ratio);
        gfx_draw_screen_rectangle((int)g_hud_bar_rect_x,
            g_screen_height - hud_coord(g_hud_mode_l08, g_hud_bar_rect_y, 0.5f, 1, -4.0f),
            (int)(g_hud_bar_rect_x + g_hud_bar_rect_width * ratio),
            hud_bar_bottom(),
            0xFFFFF1, colors);
        hero_end_saved_float_hold();
    }
    if (g_current_map_index == LEVEL_TABORA || g_current_map_index == LEVEL_GRELBIN) {
        unsigned char *str;
        if (*(short *)(((unsigned char *)s) + 0x8E)) {
            float ratio, scale, alpha;
            int color;
            if (*(short *)(((unsigned char *)s) + 0x8E) == 1) snd_play_from_class_bank(3,0,hero_moby,0x85C);
            ratio = IntToFloat(180-*(short *)(((unsigned char *)s) + 0x8E)) / IntToFloat(180);
            scale = g_hud_bar_scale_start + (g_hud_bar_scale_end-g_hud_bar_scale_from)*math_ease_out_quad(ratio);
            alpha = IntegerPower(3,1.0f-ratio)*127.0f;
            color = FloatToInt(alpha*0.5f) << 24;
            str = GetLocalizedString(TEXT_GOT_RARITANIUM_2F59);
            DrawCenteredScaledText(g_screen_width-g_hud_bar_label_x_margin,g_screen_height-hud_coord(g_hud_mode_l08, (float)g_hud_bar_label_y_offset, 0.5f, 1, -6.0f),
                (color|0x80)&mask,str,0x11,scale*0.96f);
            color = FloatToInt(alpha*0.75f) << 24;
            DrawCenteredScaledText(g_screen_width-g_hud_bar_label_x_margin,g_screen_height-hud_coord(g_hud_mode_l08, (float)g_hud_bar_label_y_offset, 0.5f, 1, -6.0f),
                (color|0x800000)&mask,str,0x11,scale*0.98f);
            color = FloatToInt(alpha) << 24;
            DrawCenteredScaledText(g_screen_width-g_hud_bar_label_x_margin,g_screen_height-hud_coord(g_hud_mode_l08, (float)g_hud_bar_label_y_offset, 0.5f, 1, -6.0f),
                (color|0x808080)&mask,str,0x11,scale);
        } else if (*(int *)(((unsigned char *)s) + 0x6C)) {
            if (*(float *)(((unsigned char *)s) + 0x68) > g_hud_bar_threshold_l08) {
                int x, y, pad;
                char *line;
                str = GetLocalizedString(TEXT_RARITANIUM_AT_M);
                thread_call_var_args_worker(text,str,FloatToInt(*(float *)(((unsigned char *)s) + 0x68)));
                line = text;
                pad = 0; /* 24 pixels further left in language 3 */
                if (g_display_mode_index_jp == 3)
                    pad = 24;
                x = g_screen_width-g_hud_bar_text_x_margin-pad;
                y = g_screen_height-hud_coord(g_hud_mode_l08, (float)g_hud_bar_label_y_offset, 0.5f, 1, -6.0f);
                hero = 0x80FFDE8D; /* From here on `hero` is the counter'vars colour. */
                hero = mask & hero;
                text_draw_small_l00_jp(x,y,(unsigned int)hero,line,strlen(line));
            } else if (g_pad_state.held & PAD_SQUARE) {
                str = GetLocalizedString(TEXT_RETRIEVING);
                DrawCenteredScaledText(g_screen_width-g_hud_bar_label_x_margin,g_screen_height-hud_coord(g_hud_mode_l08, (float)g_hud_bar_label_y_offset, 0.5f, 1, -6.0f),
                    (unsigned int)(mask&0x80F0F0F0),str,0xD,g_hud_bar_text_param);
            } else {
                float scale;
                scale = math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l08)*0.1f);
                scale = FastSin(scale);
                scale = g_hud_bar_scale_base + g_hud_bar_scale_mult*scale;
                str = GetLocalizedString(TEXT_TO_DRILL);
                DrawCenteredScaledText(g_screen_width-g_hud_bar_label_x_margin,g_screen_height-hud_coord(g_hud_mode_l08, (float)g_hud_bar_label_y_offset, 0.5f, 1, -6.0f),
                    (unsigned int)(mask&0x80F0F0F0),str,0x11,scale);
            }
        }
        if (((unsigned char *)s)[0x8A]) {
            float ratio, width, height, dx, dy, top;
            int color, tex, x, y, a, b, alpha;
            ratio = IntToFloat(*(short *)(((unsigned char *)s) + 0x88))/IntToFloat(g_mining_vehicle_timer_max);
            width = math_square(ratio)*32.0f;
            height = math_square(ratio)*24.0f;
            dx = g_hud_bar_slide_x*math_ease_out_quad(ratio);
            dy = g_hud_bar_slide_y*math_ease_out_quad(ratio);
            color = FloatToInt(ratio*128.0f)<<24;
            top = 16.0f-width*0.5f;
            if (g_ui_l08) {
                hero_begin_saved_float_hold();
                hero_set_saved_float_and_update();
                alpha = FloatToInt(IntToFloat(96)*ratio)<<24;
                str = (unsigned char *)image_table_find(g_ui_l08->images,0xAA);
                gfx_draw_scaled_object_two_axes(str,
                    (alpha|0x442D00)&mask,
                    (float)(g_screen_width/2+32)-dx,(float)(g_screen_height/2+g_hud_bar_y_offset_l08),1.0f,1.0f,0.0f);
                alpha = FloatToInt(IntToFloat(85)*ratio)<<24;
                str = (unsigned char *)image_table_find(g_ui_l08->images,0xAB);
                gfx_draw_scaled_object_two_axes(str,
                    (alpha|0xF0C070)&mask,
                    (float)(g_screen_width/2+32)-dx,(float)(g_screen_height/2+g_hud_bar_y_offset_l08),1.0f,1.0f,0.0f);
                hero_end_saved_float_hold();
            }
            if (((unsigned char *)s)[0x8A] < 3) {
                int icon_color=color|0xF0F0B0;
                colors[0]=icon_color;
                colors[1]=icon_color;
                colors[2]=icon_color;
                colors[3]=icon_color;
                tex=GetIconFrame(0xEAA2,3);
                x=FloatToInt((float)g_screen_width-g_hud_bar_right_margin_l08-dy);
                y=FloatToInt(g_hud_bar_top_offset+(float)g_hud_bar_y_offset_l08+(float)*(short *)(((unsigned char *)s) + 0x8C)+top);
                y=scaled_coord(y,g_hud_scale_l08,0.5f,1);
                a=FloatToInt(height);
                b=FloatToInt(height);
                hud_draw_sprite_gradient(tex,x,y,a,b,colors);
            }
        }
        radar_draw(hero_moby);
    }
    gfx_append_vectors_to_packet(2,0x47,0x5340B,0x42,0x8000000044ULL);
    *(float *)(((unsigned char *)s) + 0x68)=1000000.0f;
    *(int *)(((unsigned char *)s) + 0x6C)=0;
    return 1;
}
