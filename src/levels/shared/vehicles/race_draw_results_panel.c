#include "names.h"
/* func_L04_0040AD28 (3,388 bytes; Barlow and Joba): the race results panel. This unit builds with
 * four opt-in switches (config/cflags.txt): -frac2-ga-no-lo-sum-pref (name row),
 * -frac2-ga-divisor-first (time / 60), -frac2-sched2-call-copy-fp-wait (0x96 row) and
 * -frac2-sched2-const-low-reg-first (0x2F79/0x2F99 order); docs/build/compiler-notes.md.
 * Owner standard of 12 November 2026. hud_coord and label_y are the owner-allowed dead-test helpers. */
#include "common.h"
extern int g_screen_width, g_is_pal_video;
extern int g_current_map_index;
extern int g_current_map_index_word __attribute__((sda));
extern unsigned char g_pad_state[];
extern unsigned char g_extras_unlocked_flag;
extern int g_selected_race_index __attribute__((sda));
extern unsigned char *g_race_controller __attribute__((sda));
extern unsigned char *g_popup_resource_table;
extern float g_race_hud_layout_scale;
extern int g_game_tick_counter;
extern float g_water_camera[];
extern int g_race_best_times_primary[] MACRO_ADDR;
extern int g_race_best_times_other[];
typedef struct { int name, flags, rewards[3]; unsigned char reserved[44]; } RaceChallenge;
extern RaceChallenge g_race_challenge_table[];
extern char g_str_race_time_format_a[], g_str_race_time_format_b[], g_str_race_time_format_padded[], g_str_race_time_format_plain[];
extern float math_fast_sin_or_cos_b(float), math_fast_sin_or_cos_a(float);
extern void UpdateViewContext(void);
extern void *table_find_by_id(void *, int);
extern void gfx_draw_scaled_object_two_axes(void *, float, unsigned int, float, float, float, float);
extern unsigned int FastTweenColor(unsigned int, unsigned int, float);
extern char *GetLocalizedString(int);
extern int sprintf(char *, const char *, ...);
extern int func_001157AC(const char *);
extern int text_draw_centered_small(int, int, unsigned long, char *, int);
extern int text_draw_centered_large(int, int, unsigned long, char *, int);
extern void text_draw_medium(int, int, unsigned long, char *, int);
extern int race_get_course_win_count(int);
extern void VU1_addGSregister(int, unsigned long);
extern int g_race_hud_mode;
/* Returns y * scale + rounding truncated to an integer, used as a screen row on the results
   panel. The tests on the HUD mode and on the content pointer that follow do not change the
   result. */
static __inline__ int label_y(void *content, float y, float scale, float rounding, int compare_mode)
{
    int hud_mode = g_race_hud_mode;
    float screen_y = y * scale + rounding;
    int row = (int)screen_y;
    void *content_copy;

    if (hud_mode == compare_mode)
        screen_y = scale;
    if (content != 0)
        screen_y = scale;
    content_copy = content;
    if (content_copy != 0)
        screen_y = rounding;
    return row;
}

/* Returns y * scale + rounding truncated to an integer, used as a screen row on the results
   panel. Like label_y, with the content tests made before the HUD mode test; neither changes the
   result. */
static __inline__ int label_y3(void *content, float y, float scale, float rounding, int compare_mode)
{
    int hud_mode = g_race_hud_mode;
    float screen_y = y * scale + rounding;
    int row = (int)screen_y;
    void *content_copy;
    if (content != 0) screen_y = scale;
    content_copy = content;
    if (content_copy != 0) screen_y = rounding;
    if (hud_mode == compare_mode) screen_y = scale;
    return row;
}
/* Returns y * scale + rounding truncated to an integer, used as a screen row on the results
   panel. Like label_y, but the later tests overwrite y; they do not change the result. */
static __inline__ int label_y4(void *content, float y, float scale, float rounding, int compare_mode)
{
    int hud_mode = g_race_hud_mode;
    float screen_y = y * scale + rounding;
    int row;
    void *content_copy;
    if (hud_mode == compare_mode) y = scale;
    row = (int)screen_y;
    if (content != 0) y = scale;
    content_copy = content;
    if (content_copy != 0) y = rounding;
    return row;
}
/* Returns y * scale + rounding truncated to an integer, used as a screen row on the results
   panel. The tests on HUD mode 1 and on a zero row that follow do not change the result. */
static __inline__ int hud_coord(float y, float scale, float rounding)
{
    int hud_mode = g_race_hud_mode;
    float screen_y = y * scale + rounding;
    int row = (int)screen_y;
    int row_copy;

    if (hud_mode == 1)
        screen_y = scale;
    if (row != 0)
        screen_y = scale;
    row_copy = row;
    if (row_copy != 0)
        screen_y = rounding;
    return row;
}
/* Returns y * scale + rounding truncated to an integer, used as a screen row on the results
   panel. Like hud_coord, but the HUD mode to test against is a parameter. */
static __inline__ int hud_coord1(float y, float scale, float rounding, int compare_mode)
{
    int hud_mode = g_race_hud_mode;
    float screen_y = y * scale + rounding;
    int row = (int)screen_y;
    int row_copy;
    if (hud_mode == compare_mode) screen_y = scale;
    if (row != 0) screen_y = scale;
    row_copy = row;
    if (row_copy != 0) screen_y = rounding;
    return row;
}
#define Y(v) hud_coord((float)(v), D_L04_001B2D44, 0.5f)
#define YS(v) Y(v)
#define TEXT(x,y,s) { char *str_ = (s); int row_ = label_y(str_, (float)(y), D_L04_001B2D44, 0.5f, 1); int len_ = func_001157AC(str_); func_0027FAA8(x,row_,0x80f0f0f0UL,str_,len_); }
#define CENTER(y,s) { char *str_ = (s); int row_ = label_y(str_, (float)(y), D_L04_001B2D44, 0.5f, 1); int len_ = func_001157AC(str_); func_0027FBD8(center,row_,0x80f0f0f0UL,str_,len_); }
#define ROW(x,id) { int row_ = Y(286); char *str_ = func_00288FB8(id); func_0027F5B8(x,row_,0x80f0f0f0UL,str_,-1); }
/* Draws the race results panel with the race name, rewards, best time and button prompts. */
int race_draw_results_panel(void)
{
    char buffer[128];
    unsigned char *controller = g_race_controller;
    unsigned char *vars = *(unsigned char **)(controller + 0x68);
    int center = (int)((float)g_screen_width * 0.5f);
    float angle = 0.56217057f, tangent;
    unsigned int tint;
    unsigned char *input;
    int count, shift, reward, time, minutes, x, row;
    void *icon;
    float scale, centerf, py;
    int one;
    float w, v;
    tangent = math_fast_sin_or_cos_b(angle);
    tangent /= math_fast_sin_or_cos_a(angle);
    centerf = (float)center;
    g_water_camera[44] = tangent;
    UpdateViewContext();
    icon = table_find_by_id(g_popup_resource_table + 0x8710,0x45);
    py = (float)label_y(icon, 200.0f, g_race_hud_layout_scale, 0.5f, 1);
    scale = 0.92f;
    if (g_is_pal_video) scale = 0.9f;
    w = 1.0f;
    gfx_draw_scaled_object_two_axes(icon,centerf,0x60442d00,py,w,scale,(float)0);
    icon = table_find_by_id(g_popup_resource_table + 0x8710,0x44);
    w = (float)label_y(icon, 200.0f, g_race_hud_layout_scale, 0.5f, 1);
    v = 1.0f;
    scale = 0.92f;
    if (g_is_pal_video) scale = 0.9f;
    gfx_draw_scaled_object_two_axes(icon,centerf,0x55f0c070,w,v,scale,0.0f);
    x = g_game_tick_counter % 50;
    count = FastTweenColor(0x80ffde8d,0x60442d00, x >= 25 ? 1.0f-(float)(x-25)*0.04f : (float)x*0.04f);
    one = 1;
    input = g_pad_state;
    tint = 0x80f0f0f0;
    if (!(*(int *)(input + 0x1a0) & 0x2000)) tint = count;
    icon = table_find_by_id(g_popup_resource_table+0x8710,0x4a);
    gfx_draw_scaled_object_two_axes(icon,259.0f,tint,(float)label_y(icon, 283.0f, g_race_hud_layout_scale, 0.5f, one),1.0f,1.0f,0.0f);
    tint = 0x80f0f0f0;
    if (!(*(int *)(input + 0x1a0) & 0x8000)) tint = count;
    icon = table_find_by_id(g_popup_resource_table+0x8710,0x4b);
    gfx_draw_scaled_object_two_axes(icon,251.0f,tint,(float)label_y(icon, 283.0f, g_race_hud_layout_scale, 0.5f, one),1.0f,1.0f,0.0f);
    if (controller[0x20] != 3) {
        float projection_angle = *(float *)(vars+0x28c)*0.008726647f;
        float sine = math_fast_sin_or_cos_b(projection_angle);
        g_water_camera[44] = sine / math_fast_sin_or_cos_a(projection_angle);
        UpdateViewContext();
    }
    { int n_ = sprintf(buffer,GetLocalizedString(0x2f72),g_selected_race_index+1); int row_ = label_y3((void *)n_, 60.0f, g_race_hud_layout_scale, 0.5f, 1); int len_ = func_001157AC(buffer); text_draw_centered_large(center,row_,0x80f0f0f0UL,buffer,len_); }
    { int row_ = hud_coord1(286.0f, g_race_hud_layout_scale, 0.5f, one); char *str_ = GetLocalizedString(0x2f40); text_draw_medium(119,row_,0x80f0f0f0UL,str_,-1); }
    ROW(356,0x2f41);
    ROW(181,0x2f3f);
    ROW(279,0x2f42);
    TEXT(center,110,GetLocalizedString(g_race_challenge_table[g_selected_race_index].name));
    shift = g_current_map_index == 11 ? 10 : 5;
    count = race_get_course_win_count(g_selected_race_index);
    if ((g_race_challenge_table[g_selected_race_index].flags & 0x10000000) ||
        (g_selected_race_index > 0 && race_get_course_win_count(g_selected_race_index-1)>0)) {
        int first, second, lang;
        if (g_race_challenge_table[g_selected_race_index].flags & 4) { lang = g_current_map_index_word; first=0x2f7a; second=0x2f9a; }
        else { lang = g_current_map_index_word; second=0x2f99; first=0x2f79; }
        if (lang != 11) second = first;
        TEXT(center,150-shift,GetLocalizedString(second));
        { char *label; if (g_race_challenge_table[g_selected_race_index].flags&1) label=GetLocalizedString(0x2f7c);
        else label=GetLocalizedString(0x2f7b);
        TEXT(center,170-shift,label);
        if (g_current_map_index==11) {
            if (g_race_challenge_table[g_selected_race_index].flags&16) label=GetLocalizedString(0x2f9b);
            else label=GetLocalizedString(0x2f9c);
            TEXT(center,190-shift,label);
            if(g_race_challenge_table[g_selected_race_index].flags&2) { label=GetLocalizedString(0x2fc5); TEXT(center,210-shift,label) }
        } else if(g_race_challenge_table[g_selected_race_index].flags&2) { label=GetLocalizedString(0x2fc5); { int row_ = label_y(label, (float)(190-shift), g_race_hud_layout_scale, 0.5f, 1); int len_ = func_001157AC(label); text_draw_centered_small(center,row_,0x80f0f0f0UL,label,len_); } } }
        if(count>=3) count=2;
        if(g_race_challenge_table[g_selected_race_index].rewards[count]) {
            char *fmt = g_str_race_time_format_a;
            char *str = GetLocalizedString(0x2f7d);
            { unsigned char boost = g_extras_unlocked_flag;
            reward = g_race_challenge_table[g_selected_race_index].rewards[count];
            if(boost) reward*=10; }
            sprintf(buffer,fmt,str,reward,GetLocalizedString(0x2f5e));
        } else { char *fmt = g_str_race_time_format_b; sprintf(buffer,fmt,GetLocalizedString(0x2f7d)); }
        TEXT(center,shift+210,buffer);
        { int *times; if (g_current_map_index==4) { times = g_race_best_times_primary; time = times[g_selected_race_index]; } else { times = g_race_best_times_other; time = times[g_selected_race_index]; } }
        x = 0;
        if(time) {
            x = 110;
            if (time / 60 % 60 < 10) sprintf(buffer,g_str_race_time_format_padded,GetLocalizedString(0x31c8),time/3600%60,time/60%60,time/6%10);
            else sprintf(buffer,g_str_race_time_format_plain,GetLocalizedString(0x31c8),time/3600%60,time/60%60,time/6%10);
            { int col = center+46; TEXT(col,shift+230,buffer); }
        }
            { int col = center-x;
            char *fmt = GetLocalizedString(0x2f7e);
            sprintf(buffer,fmt,race_get_course_win_count(g_selected_race_index));
            TEXT(col,shift+230,buffer); }
    } else {
            char *fmt;
            CENTER(150,GetLocalizedString(0x2f73));
            fmt = g_str_race_time_format_a;
            { char *str = GetLocalizedString(0x2f7d);
            reward = g_race_challenge_table[g_selected_race_index].rewards[count];
            if(g_extras_unlocked_flag) reward*=10;
            sprintf(buffer,fmt,str,reward,GetLocalizedString(0x2f5e)); }
            { int row_ = label_y((void *)center, (float)(shift+210), g_race_hud_layout_scale, 0.5f, 1); int len_ = func_001157AC(buffer); text_draw_centered_small(center,row_,0x80f0f0f0UL,buffer,len_); }
    }
    VU1_addGSregister(71,0x5360b);
    return 1;
}
