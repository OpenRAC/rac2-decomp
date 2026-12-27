#include "common.h"
#include "enums/text_id.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "globals/view_params.h"
#include "units.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "globals/race_challenge_entry.h"

extern void VU1_addGSregister(u32 final_word, u64 value);
/* race_draw_results_panel (3,388 bytes; Barlow and Joba): the race results panel. This unit builds with
 * four opt-in switches (config/cflags.txt): -frac2-ga-no-lo-sum-pref (name row),
 * -frac2-ga-divisor-first (time / 60), -frac2-sched2-call-copy-fp-wait (0x96 row) and
 * -frac2-sched2-const-low-reg-first (0x2F79/0x2F99 order); docs/build/compiler-notes.md.
 * Owner standard of 12 November 2026. hud_scale_y_with and hud_label_y_with are the owner-allowed dead-test helpers. */
#include "structs/moby.h"
#include "structs/pad.h"
#include "globals/water_camera.h"
extern int g_screen_width, g_is_pal_video;
extern int g_current_map_index;
extern int g_current_map_index_word __attribute__((sda));
extern unsigned char g_challenge_mode_count;
extern int g_selected_race_index __attribute__((sda));
extern unsigned char *g_race_controller __attribute__((sda));
extern UiState *g_ui_l04;
extern float g_hud_scale_l04;
extern int g_level_frame_count_l04;
extern ViewParams g_view_params_l04;
extern int g_race_best_times_primary[] MACRO_ADDR;
extern int g_race_best_times_other[];
extern RaceChallengeEntry g_race_challenge_table[];
extern char g_str_race_time_format_a[], g_str_race_time_format_b[], g_str_race_time_format_padded[], g_str_race_time_format_plain[];
extern void gfx_draw_scaled_object_two_axes(void *, float, unsigned int, float, float, float, float);
extern int sprintf(char *, const char *, ...);
extern int g_race_hud_mode;
HUD_SCALE_Y(g_hud_scale_l04, g_race_hud_mode)
HUD_LABEL_Y_WITH(g_race_hud_mode)

/* Returns y * scale + rounding truncated to an integer, used as a screen row on the results
   panel. Like hud_label_y_with, with the content tests made before the HUD mode test; neither changes the
   result. */
static __inline__ int label_y3(void *content, float y, float scale, float rounding, int compare_mode)
{
    int hud_mode = g_race_hud_mode;
    float screen_y = y * scale + rounding;
    int row = screen_y;
    void *content_copy;
    if (content != 0) screen_y = scale;
    content_copy = content;
    if (content_copy != 0) screen_y = rounding;
    if (hud_mode == compare_mode) screen_y = scale;
    return row;
}
HUD_SCALE_Y_WITH(g_race_hud_mode)

/* Returns y * scale + rounding truncated to an integer, used as a screen row on the results
   panel. Like hud_scale_y_with, but the HUD mode to test against is a parameter. */
static __inline__ int hud_coord1(float y, float scale, float rounding, int compare_mode)
{
    int hud_mode = g_race_hud_mode;
    float screen_y = y * scale + rounding;
    int row = screen_y;
    int row_copy;
    if (hud_mode == compare_mode) screen_y = scale;
    if (row != 0) screen_y = scale;
    row_copy = row;
    if (row_copy != 0) screen_y = rounding;
    return row;
}
#define Y(v) hud_scale_y_with((float)(v), D_L04_001B2D44, 0.5f, 1)
#define YS(v) Y(v)
#define TEXT(x,y,s) { char *str_ = (s); int row_ = hud_label_y_with(str_, (float)(y), D_L04_001B2D44, 0.5f, 1); int len_ = strlen(str_); text_draw_centered_small(x,row_,0x80f0f0f0UL,str_,len_); }
#define CENTER(y,s) { char *str_ = (s); int row_ = hud_label_y_with(str_, (float)(y), D_L04_001B2D44, 0.5f, 1); int len_ = strlen(str_); text_draw_centered_large(center,row_,0x80f0f0f0UL,str_,len_); }
#define ROW(x,id) { int row_ = Y(286); char *str_ = GetLocalizedString(id); text_draw_medium(x,row_,0x80f0f0f0UL,str_,-1); }
/* Draws the race results panel with the race name, rewards, best time and button prompts. */
int race_draw_results_panel(void)
{
    char buffer[128];
    Moby *controller = g_race_controller;
    unsigned char *vars = controller->pvars;
    int center = (int)((float)g_screen_width * 0.5f);
    float angle = 0.56217057f, tangent;
    unsigned int tint;
    PadState *input;
    int count, shift, reward, time, minutes, x, row;
    void *icon;
    float scale, centerf, py;
    int one;
    float w, v;
    tangent = FastSin(angle);
    tangent /= FastCos(angle);
    centerf = (float)center;
    g_view_params_l04.fov = tangent;
    UpdateViewContext();
    icon = image_table_find(g_ui_l04->images,0x45);
    py = (float)hud_scale_y(200.0f);
    scale = 0.92f;
    if (g_is_pal_video) scale = 0.9f;
    w = 1.0f;
    gfx_draw_scaled_object_two_axes(icon,centerf,0x60442d00,py,w,scale,(float)0);
    icon = image_table_find(g_ui_l04->images,0x44);
    w = (float)hud_scale_y(200.0f);
    v = 1.0f;
    scale = 0.92f;
    if (g_is_pal_video) scale = 0.9f;
    gfx_draw_scaled_object_two_axes(icon,centerf,0x55f0c070,w,v,scale,0.0f);
    x = g_level_frame_count_l04 % 50;
    count = FastTweenColor(0x80ffde8d,0x60442d00, x >= 25 ? 1.0f-(float)(x-25)*0.04f : (float)x*0.04f);
    one = 1;
    input = &g_pad_state;
    tint = 0x80f0f0f0;
    if (!(input->held & PAD_RIGHT)) tint = count;
    icon = image_table_find(g_ui_l04->images,0x4a);
    gfx_draw_scaled_object_two_axes(icon,259.0f,tint,(float)hud_scale_y(283.0f),1.0f,1.0f,0.0f);
    tint = 0x80f0f0f0;
    if (!(input->held & PAD_LEFT)) tint = count;
    icon = image_table_find(g_ui_l04->images,0x4b);
    gfx_draw_scaled_object_two_axes(icon,251.0f,tint,(float)hud_scale_y(283.0f),1.0f,1.0f,0.0f);
    if (controller->state != 3) {
        float projection_angle = *(float *)(vars+0x28c)*DEG_PER_SEC(30);
        float sine = FastSin(projection_angle);
        g_view_params_l04.fov = sine / FastCos(projection_angle);
        UpdateViewContext();
    }
    { int n_ = sprintf(buffer,GetLocalizedString(TEXT_CHALLENGE),g_selected_race_index+1); int row_ = label_y3((void *)n_, 60.0f, g_hud_scale_l04, 0.5f, 1); int len_ = strlen(buffer); text_draw_centered_large(center,row_,0x80f0f0f0UL,buffer,len_); }
    { int row_ = hud_coord1(286.0f, g_hud_scale_l04, 0.5f, one); char *str_ = GetLocalizedString(TEXT_PREV); text_draw_medium(119,row_,0x80f0f0f0UL,str_,-1); }
    ROW(356,0x2f41);
    ROW(181,0x2f3f);
    ROW(279,0x2f42);
    TEXT(center,110,GetLocalizedString(g_race_challenge_table[g_selected_race_index].name));
    shift = g_current_map_index == LEVEL_JOBA ? 10 : 5;
    count = race_get_course_win_count(g_selected_race_index);
    if ((g_race_challenge_table[g_selected_race_index].flags & RACE_IS_OPEN) ||
        (g_selected_race_index > 0 && race_get_course_win_count(g_selected_race_index-1)>0)) {
        int first, second, lang;
        if (g_race_challenge_table[g_selected_race_index].flags & RACE_LONG_COURSE) { lang = g_current_map_index_word; first=TEXT_MAIN_CANYON_AND_CAVES_OPEN; second=TEXT_ALL_ROUTES_OPEN; }
        else { lang = g_current_map_index_word; second=TEXT_MAIN_COURSE_OPEN; first=TEXT_MAIN_CANYON_OPEN; }
        if (lang != LEVEL_JOBA) second = first;
        TEXT(center,150-shift,GetLocalizedString(second));
        { char *label; if (g_race_challenge_table[g_selected_race_index].flags&RACE_HAS_WEAPONS) label=GetLocalizedString(TEXT_WEAPONS_AND_TURBOS_AVAILABLE);
        else label=GetLocalizedString(TEXT_TURBOS_AVAILABLE);
        TEXT(center,170-shift,label);
        if (g_current_map_index==LEVEL_JOBA) {
            if (g_race_challenge_table[g_selected_race_index].flags&RACE_ONE_TURRET) label=GetLocalizedString(TEXT_SINGLE_TURRET_ACTIVE);
            else label=GetLocalizedString(TEXT_ALL_TURRETS_ACTIVE);
            TEXT(center,190-shift,label);
            if(g_race_challenge_table[g_selected_race_index].flags&RACE_RIVALS_ATTACK) { label=GetLocalizedString(TEXT_RACERS_ATTACK_RATCHET); TEXT(center,210-shift,label) }
        } else if(g_race_challenge_table[g_selected_race_index].flags&RACE_RIVALS_ATTACK) { label=GetLocalizedString(TEXT_RACERS_ATTACK_RATCHET); { int row_ = hud_scale_y((float)(190-shift)); int len_ = strlen(label); text_draw_centered_small(center,row_,0x80f0f0f0UL,label,len_); } } }
        if(count>=3) count=2;
        if(g_race_challenge_table[g_selected_race_index].rewards[count]) {
            char *fmt = g_str_race_time_format_a;
            char *str = GetLocalizedString(TEXT_PRIZE_2F7D);
            { unsigned char boost = g_challenge_mode_count;
            reward = g_race_challenge_table[g_selected_race_index].rewards[count];
            if(boost) reward*=10; }
            sprintf(buffer,fmt,str,reward,GetLocalizedString(TEXT_BOLTS));
        } else { char *fmt = g_str_race_time_format_b; sprintf(buffer,fmt,GetLocalizedString(TEXT_PRIZE_2F7D)); }
        TEXT(center,shift+210,buffer);
        { int *times; if (g_current_map_index==LEVEL_BARLOW) { times = g_race_best_times_primary; time = times[g_selected_race_index]; } else { times = g_race_best_times_other; time = times[g_selected_race_index]; } }
        x = 0;
        if(time) {
            x = 110;
            if (time / 60 % 60 < 10) sprintf(buffer,g_str_race_time_format_padded,GetLocalizedString(TEXT_FASTEST_TIME),time/3600%60,time/60%60,time/6%10);
            else sprintf(buffer,g_str_race_time_format_plain,GetLocalizedString(TEXT_FASTEST_TIME),time/3600%60,time/60%60,time/6%10);
            { int col = center+46; TEXT(col,shift+230,buffer); }
        }
            { int col = center-x;
            char *fmt = GetLocalizedString(TEXT_WINS);
            sprintf(buffer,fmt,race_get_course_win_count(g_selected_race_index));
            TEXT(col,shift+230,buffer); }
    } else {
            char *fmt;
            CENTER(150,GetLocalizedString(TEXT_LOCKED));
            fmt = g_str_race_time_format_a;
            { char *str = GetLocalizedString(TEXT_PRIZE_2F7D);
            reward = g_race_challenge_table[g_selected_race_index].rewards[count];
            if(g_challenge_mode_count) reward*=10;
            sprintf(buffer,fmt,str,reward,GetLocalizedString(TEXT_BOLTS)); }
            { int row_ = hud_scale_y((float)(shift+210)); int len_ = strlen(buffer); text_draw_centered_small(center,row_,0x80f0f0f0UL,buffer,len_); }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    return 1;
}
