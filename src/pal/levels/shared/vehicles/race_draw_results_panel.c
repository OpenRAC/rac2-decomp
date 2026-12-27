#include "common.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"
#include "globals/view_params.h"
#include "units.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "globals/race_challenge_entry.h"

extern void VU1_addGSregister(u32 final_word, u64 value);
/* race_draw_results_panel_pal (placed in levels 04 and 11): the PAL race-challenge panel, the copy of
   v1.01's race_draw_results_panel. Plain C, built with -O2 -G8 -ffunction-sections -g in a unit of its
   own and no compiler switches. label_y and hud_coord are the owner-allowed dead-test helpers that
   keep retail's block boundaries after each conversion. Each title arm looks up its own string
   (jump2 cross-jumps the identical tails), one `label` carries every looked-up string the panel
   draws, and `count` carries the pulsing tint from FastTweenColor, then the clear count, then the
   time (reused locals).

   Against v1.01: the text ids are PAL's; the 181 and 279 rows are drawn scaled to 0.85 by
   text_draw_scaled_medium_pal; the clear count is clamped right after race_get_course_win_count returns; the time
   is in 50 Hz frames (/50, /3000, /5); and both time-row texts use text_draw_centered_medium, the first at
   center + 50. */
#include "structs/moby.h"
#include "globals/water_camera.h"

extern int g_screen_width, g_is_pal_video;
extern int g_current_map_index;
extern int g_current_map_index_word __attribute__((sda));
extern unsigned char g_extras_unlocked_flag;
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
extern void text_draw_scaled_medium_pal(float, float, unsigned long, char *, int, float);
extern int g_race_hud_mode;
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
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

static __inline__ int label_y3(void *handle, float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = scaled;
    void *copy;
    if (handle != 0) scaled = scale;
    copy = handle;
    if (copy != 0) scaled = half;
    if (mode == active) scaled = scale;
    return result;
}
static __inline__ int hud_coord(float value, float scale, float half)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = scaled;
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
static __inline__ int hud_coord1(float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = scaled;
    int copy;
    if (mode == active) scaled = scale;
    if (result != 0) scaled = scale;
    copy = result;
    if (copy != 0) scaled = half;
    return result;
}
#define Y(v) hud_coord((float)(v), D_L04_001B2D44, 0.5f)
#define TEXT(x,y,s) { char *str_ = (s); int row_ = label_y(str_, (float)(y), D_L04_001B2D44, 0.5f, 1); int len_ = strlen(str_); text_draw_centered_small(x,row_,0x80f0f0f0UL,str_,len_); }
#define TEXTY(x,y,s) { char *str_ = (s); int row_ = hud_coord((float)(y), D_L04_001B2D44, 0.5f); int len_ = strlen(str_); text_draw_centered_small(x,row_,0x80f0f0f0UL,str_,len_); }
#define TEXTR(x,y,s) { char *str_ = (s); int row_ = label_y(str_, (float)(y), D_L04_001B2D44, 0.5f, 1); int len_ = strlen(str_); text_draw_centered_medium(x,row_,0x80f0f0f0UL,str_,len_); }
#define CENTER(y,s) { char *str_ = (s); int row_ = label_y(str_, (float)(y), D_L04_001B2D44, 0.5f, 1); int len_ = strlen(str_); text_draw_centered_large(center,row_,0x80f0f0f0UL,str_,len_); }
#define ROWF(x,id) { float row_ = (float)Y(286); char *str_ = GetLocalizedString(id); text_draw_scaled_medium_pal(x,row_,0x80f0f0f0UL,str_,-1,0.85f); }
#define ROW(x,id) { int row_ = Y(286); char *str_ = GetLocalizedString(id); text_draw_medium(x,row_,0x80f0f0f0UL,str_,-1); }
/* Draws the race challenge panel: course name, rules, reward, best time and win count (PAL). */
int race_draw_results_panel_pal(void)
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
    char *label;
    float w, v;
    tangent = FastSin(angle);
    tangent /= FastCos(angle);
    centerf = (float)center;
    g_view_params_l04.fov = tangent;
    UpdateViewContext();
    icon = image_table_find(g_ui_l04->images,0x45);
    py = (float)label_y(icon, 200.0f, g_hud_scale_l04, 0.5f, 1);
    scale = 0.92f;
    if (g_is_pal_video) scale = 0.9f;
    w = 1.0f;
    gfx_draw_scaled_object_two_axes(icon,centerf,0x60442d00,py,w,scale,(float)0);
    icon = image_table_find(g_ui_l04->images,0x44);
    w = (float)label_y(icon, 200.0f, g_hud_scale_l04, 0.5f, 1);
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
    gfx_draw_scaled_object_two_axes(icon,259.0f,tint,(float)label_y(icon, 283.0f, g_hud_scale_l04, 0.5f, one),1.0f,1.0f,0.0f);
    tint = 0x80f0f0f0;
    if (!(input->held & PAD_LEFT)) tint = count;
    icon = image_table_find(g_ui_l04->images,0x4b);
    gfx_draw_scaled_object_two_axes(icon,251.0f,tint,(float)label_y(icon, 283.0f, g_hud_scale_l04, 0.5f, one),1.0f,1.0f,0.0f);
    if (controller->state != 3) {
        float projection_angle = *(float *)(vars+0x28c)*DEG_PER_SEC(30);
        float sine = FastSin(projection_angle);
        g_view_params_l04.fov = sine / FastCos(projection_angle);
        UpdateViewContext();
    }
    { int n_ = sprintf(buffer,GetLocalizedString(0xe97),g_selected_race_index+1); int row_ = label_y3((void *)n_, 60.0f, g_hud_scale_l04, 0.5f, 1); int len_ = strlen(buffer); text_draw_centered_large(center,row_,0x80f0f0f0UL,buffer,len_); }
    { int row_ = hud_coord1(286.0f, g_hud_scale_l04, 0.5f, one); char *str_ = GetLocalizedString(0xe65); text_draw_medium(119,row_,0x80f0f0f0UL,str_,-1); }
    ROW(356,0xe66);
    ROWF(181.0f,0xe64);
    ROWF(279.0f,0xe67);
    { label = GetLocalizedString(g_race_challenge_table[g_selected_race_index].name); { int row_ = Y(110); int len_ = strlen(label); text_draw_centered_small(center,row_,0x80f0f0f0UL,label,len_); } }
    shift = g_current_map_index == LEVEL_JOBA ? 10 : 5;
    count = race_get_course_win_count(g_selected_race_index);
    if(count>=3) count=2;
    if ((g_race_challenge_table[g_selected_race_index].flags & 0x10000000) ||
        (g_selected_race_index > 0 && race_get_course_win_count(g_selected_race_index-1)>0)) {
        if (g_race_challenge_table[g_selected_race_index].flags & 4) label = GetLocalizedString(g_current_map_index_word == LEVEL_JOBA ? 0xebf : 0xe9f);
        else label = GetLocalizedString(g_current_map_index_word == LEVEL_JOBA ? 0xebe : 0xe9e);
        TEXTY(center,150-shift,label);
        { if (g_race_challenge_table[g_selected_race_index].flags&1) label=GetLocalizedString(0xea1);
        else label=GetLocalizedString(0xea0);
        TEXT(center,170-shift,label);
        if (g_current_map_index==LEVEL_JOBA) {
            if (g_race_challenge_table[g_selected_race_index].flags&16) label=GetLocalizedString(0xec0);
            else label=GetLocalizedString(0xec1);
            TEXT(center,190-shift,label);
            if(g_race_challenge_table[g_selected_race_index].flags&2) { label=GetLocalizedString(0xeea); TEXT(center,210-shift,label) }
        } else if(g_race_challenge_table[g_selected_race_index].flags&2) { label=GetLocalizedString(0xeea); { int row_ = label_y(label, (float)(190-shift), g_hud_scale_l04, 0.5f, 1); int len_ = strlen(label); text_draw_centered_small(center,row_,0x80f0f0f0UL,label,len_); } } }
        if(g_race_challenge_table[g_selected_race_index].rewards[count]) {
            char *fmt = g_str_race_time_format_a;
            char *str = GetLocalizedString(0xea2);
            { unsigned char boost = g_extras_unlocked_flag;
            reward = g_race_challenge_table[g_selected_race_index].rewards[count];
            if(boost) reward*=10; }
            sprintf(buffer,fmt,str,reward,GetLocalizedString(0xe83));
        } else { char *fmt = g_str_race_time_format_b; sprintf(buffer,fmt,GetLocalizedString(0xea2)); }
        TEXT(center,shift+210,buffer);
        { int *times; if (g_current_map_index==LEVEL_BARLOW) { times = g_race_best_times_primary; count = times[g_selected_race_index]; } else { times = g_race_best_times_other; count = times[g_selected_race_index]; } }
        x = 0;
        if(count) {
            x = 110;
            if (count / 50 % 60 < 10) sprintf(buffer,g_str_race_time_format_padded,GetLocalizedString(0x10e0),count/3000%60,count/50%60,count/5%10);
            else sprintf(buffer,g_str_race_time_format_plain,GetLocalizedString(0x10e0),count/3000%60,count/50%60,count/5%10);
            { int col = center+50; TEXTR(col,shift+230,buffer); }
        }
            { int col = center-x;
            char *fmt = GetLocalizedString(0xea3);
            sprintf(buffer,fmt,race_get_course_win_count(g_selected_race_index));
            TEXTR(col,shift+230,buffer); }
    } else {
            char *fmt;
            CENTER(150,GetLocalizedString(0xe98));
            fmt = g_str_race_time_format_a;
            { char *str = GetLocalizedString(0xea2);
            reward = g_race_challenge_table[g_selected_race_index].rewards[count];
            if(g_extras_unlocked_flag) reward*=10;
            sprintf(buffer,fmt,str,reward,GetLocalizedString(0xe83)); }
            { int row_ = label_y((void *)center, (float)(shift+210), g_hud_scale_l04, 0.5f, 1); int len_ = strlen(buffer); text_draw_centered_small(center,row_,0x80f0f0f0UL,buffer,len_); }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    return 1;
}
