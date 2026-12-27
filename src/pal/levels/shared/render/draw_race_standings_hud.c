#include "common.h"
#include "enums/text_id_pal.h"
#include "hud_scale.h"
#include "globals/race_challenge_entry.h"
#include "structs/ui_pal.h"
#include "globals/view_params.h"
#include "moby_classes.h"
#include "structs/gs_packet.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/render.h"
#include "globals/water_camera.h"
/* draw_race_standings_hud_pal, the PAL copy of DrawRaceStandingsHud (the race HUD: lap panels, record time
 * and the ranking list): the same C with PAL string ids and the 50 Hz timings (times / 50, 3000 and
 * 180000, a % 12 blink, 0.5f steps), where language 2 (g_language_settings[4], the byte draw_bolt_counter_panel_pal
 * reads) draws string 0x1233 with text_draw_centered_medium instead of text_draw_centered_small, text_draw_right_aligned_medium draws the
 * 0xE67 label at x 390, the ranking rows' format takes one string, and the after-loop line has its
 * own format g_str_localized_label_format with string 0xEA6. It needs -G8, so it has a unit of its own.
 * hud_label_y_with and hud_scale_y are the HUD rounding helpers with dead display-mode tests (allowed by
 * owner ruling). The ranking list's 170 row passes the colour as hud_label_y_with's handle (an int cast
 * to (void *), allowed by owner ruling) and `one`, a local holding 1, as `active` (allowed by
 * owner ruling); a literal 1 there is shared by cse with the later g_race_status_message_phase == 1 test.
 * `half` holds the 0.5f rounding offset per row, so loop.c does not hoist it. */
#include "structs/moby.h"
#include "pvars/hoverbike_racer.h"

extern u8 *g_race_controller __attribute__((sda));
extern s32 g_race_extra_ticks __attribute__((sda));
extern s32 g_current_race_index __attribute__((sda));
extern s32 g_race_hud_message_timer __attribute__((sda));
extern s32 g_race_status_message_phase __attribute__((sda));
extern s32 g_hud_top_scroll_stopped __attribute__((sda));
extern s32 g_hud_bottom_scroll_stopped __attribute__((sda));
extern s32 g_hud_racer_ahead_flag __attribute__((sda));
extern f32 g_hud_top_scroll_pos __attribute__((sda));
extern f32 g_hud_bottom_scroll_pos __attribute__((sda));
extern f32 g_hud_scale_l04;
extern s32 g_race_time_ticks;
extern s32 g_screen_width, g_is_pal_video;
extern u8 g_challenge_mode_count;
extern unsigned char g_language_settings[] __attribute__((sda));
extern UiState *g_ui_l04;
extern ViewParams g_view_params_l04;
extern RaceChallengeEntry g_race_challenge_table[] NOT_SDA;
extern s32 g_race_rank_string_ids[] NOT_SDA;
extern char g_str_race_label_format[] NOT_SDA, g_str_race_rank_format[] NOT_SDA;
extern char g_str_localized_label_format[] NOT_SDA;
extern char g_str_race_message_format_a[] NOT_SDA, g_str_race_message_format_b[] NOT_SDA;
extern char g_str_race_message_format_c[] NOT_SDA, g_str_race_message_format_d[] NOT_SDA;
extern char g_str_race_time_format[] NOT_SDA, g_str_race_time_format_alt[] NOT_SDA;
extern s32 sprintf(char *, char *, ...);

extern int g_race_hud_mode;
HUD_SCALE_Y(g_hud_scale_l04, g_race_hud_mode)
HUD_LABEL_Y(g_hud_scale_l04, g_race_hud_mode)
HUD_LABEL_Y_WITH(g_race_hud_mode)

HUD_SCALE_Y_WITH(g_race_hud_mode)

typedef struct {
    /* 0x000 */ u8 pad_000[0xA2];
    /* 0x0A2 */ u8 rank;
    /* 0x0A3 */ u8 pad_0A3[0xFD];
    /* 0x1A0 */ s32 time;
    /* 0x1A4 */ u8 *racer;
} DrawRaceStandingsHudVars;

/* Draws the race screen: the lap panel, the record time, and the list of racer ranks with their times
   (PAL: 50 Hz timings and PAL string ids). */
s32 draw_race_standings_hud_pal(void) {
    char text[64];
    Moby *object = g_race_controller;
    HoverbikeRacerVars *state = object->pvars;
    s32 row = 0, bottom, ahead, player_seen = 0;
    s32 rank, time, y, lap, flag;
    Moby *racer;
    f32 alpha, fy, angle, fade;
    char *str, *str2, *str3;
    void *sprite;
    f32 fbottom;
    s32 color1, color2;
    s32 color;
    f32 half;
    s32 one;
    if (g_race_extra_ticks < 8) g_hud_racer_ahead_flag = 0;
    if (state->place >= 10) {
        if (g_race_extra_ticks < 501) {
            g_hud_top_scroll_pos = 0;
            g_hud_bottom_scroll_pos = 0;
            g_hud_top_scroll_stopped = 0;
            g_hud_bottom_scroll_stopped = 0;
            goto tick;
        }
        goto animate;
    }
    if (g_hud_racer_ahead_flag) {
animate:
        if (!g_hud_top_scroll_stopped) g_hud_top_scroll_pos += 0.50000006f;
        if (!g_hud_bottom_scroll_stopped) g_hud_bottom_scroll_pos += 0.50000006f;
    } else {
        g_hud_top_scroll_pos = 0;
        g_hud_bottom_scroll_pos = 0;
        g_hud_top_scroll_stopped = 0;
        g_hud_bottom_scroll_stopped = 0;
    }
tick:
    if (g_race_extra_ticks % 12 == 0) {
        g_race_status_message_phase++;
        if (g_race_status_message_phase >= 4) g_race_status_message_phase = 0;
    }
    angle = 0.56217057f;
    g_view_params_l04.fov = FastSin(angle) / FastCos(angle);
    UpdateViewContext();
    flag = state->place;
    if (flag == 1) {
        lap = race_get_course_win_count(g_current_race_index);
        if (lap > 3) lap = 3;
        sprite = image_table_find(g_ui_l04->images, 0x39);
        gfx_draw_scaled_object_two_axes(sprite, 0x60442D00, (f32)(g_screen_width / 2), (f32)hud_scale_y(194.0f), 0.92f, g_is_pal_video ? 0.9f : 0.92f, 0.0f);
        sprite = image_table_find(g_ui_l04->images, 0x38);
        gfx_draw_scaled_object_two_axes(sprite, 0x55F0C070, (f32)(g_screen_width / 2), (f32)hud_scale_y(194.0f), 0.92f, g_is_pal_video ? 0.9f : 0.92f, 0.0f);
        { char *str_ = GetLocalizedString(TEXT_CONGRATULATIONS_2F93); int x_ = g_screen_width / 2; int row_ = hud_label_y((void *)x_, 32.0f); int len_ = strlen(str_); text_draw_centered_small(x_, row_, 0x80F0F0F0ULL, str_, len_); }
        if (g_race_hud_message_timer > 0) {
            if (g_language_settings[4] == 2) {
                int x_ = g_screen_width / 2; int row_ = hud_label_y((void *)x_, 65.0f); char *str_ = GetLocalizedString(TEXT_YOU_GOT_A_SKILL_POINT); text_draw_centered_medium(x_, row_, 0x80F0F0F0ULL, str_, -1);
            } else {
                int x_ = g_screen_width / 2; int row_ = hud_label_y((void *)x_, 65.0f); char *str_ = GetLocalizedString(TEXT_YOU_GOT_A_SKILL_POINT); text_draw_centered_small(x_, row_, 0x80F0F0F0ULL, str_, -1);
            }
            g_race_hud_message_timer--;
        } else if (g_race_challenge_table[g_current_race_index].rewards[lap - 1]) {
            s32 record_time;
            char *record_format = GetLocalizedString(TEXT_YOU_WON_BOLTS);
            record_time = g_race_challenge_table[g_current_race_index].rewards[lap - 1];
            if (g_challenge_mode_count) record_time *= 10;
            { int n_ = sprintf(text, record_format, record_time); int x_ = g_screen_width / 2; int row_ = hud_label_y((void *)x_, 65.0f); int len_ = strlen(text); text_draw_centered_small(x_, row_, 0x80F0F0F0ULL, text, len_); }
        }
    }
    bottom = 315 - (s32)g_hud_bottom_scroll_pos;
    if (bottom <= 156) bottom = 157;
    if (bottom == 157) g_hud_bottom_scroll_stopped = 1;
    flag = 1;
    fbottom = (f32)bottom;
    alpha = (1.0f - (315.0f - fbottom) * 0.006329114f) * 0.72f + 0.08f;
    sprite = image_table_find(g_ui_l04->images, 0x47);
    gfx_draw_scaled_object_two_axes(sprite, 0x60442D00, (f32)(g_screen_width / 2), (f32)hud_scale_y(196.0f), 0.92f, g_is_pal_video ? 0.9f : 0.92f, alpha);
    sprite = image_table_find(g_ui_l04->images, 0x46);
    gfx_draw_scaled_object_two_axes(sprite, 0x55F0C070, (f32)(g_screen_width / 2), (f32)hud_scale_y(196.0f), 0.92f, g_is_pal_video ? 0.9f : 0.92f, alpha);
    { int x_, row_, len_; sprintf(text, g_str_race_label_format, GetLocalizedString(TEXT_YOU_GOT),
        GetLocalizedString(g_race_rank_string_ids[state->place - 1]), GetLocalizedString(TEXT_PLACE));
      x_ = g_screen_width / 2; row_ = hud_label_y((void *)x_, 106.0f); len_ = strlen(text); text_draw_centered_small(x_, row_, 0x80F0F0F0ULL, text, len_); }
    { int row_ = hud_scale_y(fbottom); char *str_ = GetLocalizedString(TEXT_EXIT_2F42); text_draw_right_aligned_medium(390, row_, 0x80F0F0F0ULL, str_, -1); }
    y = 138;
    ahead = 0;
    racer = state->first_racer;
    g_hud_racer_ahead_flag = flag;
    while (racer) {
        s32 scroll = (s32)g_hud_top_scroll_pos - 138;
        fade = 0.1f;
        one = 1;
        rank = 0;
        time = 0;
        y = row * 15 - scroll;
        if (racer->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
            if (y <= 138) { y = 138; g_hud_top_scroll_stopped = 1; }
            rank = state->place;
            time = g_race_time_ticks;
            player_seen = 1;
            racer = state->next_racer;
        } else if (racer->oclass == MOBY_CLASS_ENEMY_HOVERBIKE) {
            DrawRaceStandingsHudVars *rs = racer->pvars;
            rank = rs->rank;
            time = rs->time;
            racer = rs->racer;
            if (rank > 10) continue;
            if (state->place < rank) {
                s32 projected = g_race_time_ticks + g_race_extra_ticks;
                if (projected < time) { g_hud_racer_ahead_flag = 0; ahead++; }
                if (time == projected) PlayMobySound(22, 17, object);
            }
        }
        if (y < 128) { if (rank <= 10) row++; continue; }
        if (y > bottom - 10) continue;
        if (rank == state->place) { color2 = 0x8000C0C0; color1 = 0x8000C0C0; }
        else { color2 = 0x80F0F0F0; color1 = 0xF0F0F0; }
        if (y < 138) {
            color = FastTweenColor(color1, color2, ((f32)y - 128.0f) * fade);
        }
        else if (state->place < rank && bottom - y <= 20)
        {
            color = FastTweenColor(color1, color2, (f32)(bottom - y - 10) * fade);
        }
        else { color = color2; }
        fy = (f32)y;
        sprintf(text, g_str_race_rank_format, GetLocalizedString(g_race_rank_string_ids[rank - 1]));
        half = 0.5f;
        text_draw_centered_medium(170, hud_label_y_with((void *)color, fy, g_hud_scale_l04, half, one), (s64)color, text, -1);
        if (ahead > 0) {
            if (g_race_status_message_phase == 3 || ahead >= 2) sprintf(text, g_str_race_message_format_a, GetLocalizedString(TEXT_RUNNING));
            else if (g_race_status_message_phase == 2) sprintf(text, g_str_race_message_format_b, GetLocalizedString(TEXT_RUNNING));
            else if (g_race_status_message_phase == 1) sprintf(text, g_str_race_message_format_c, GetLocalizedString(TEXT_RUNNING));
            else sprintf(text, g_str_race_message_format_d, GetLocalizedString(TEXT_RUNNING));
        } else {
            if (time / 50 % 60 < 10)
                sprintf(text, g_str_race_time_format, GetLocalizedString(TEXT_TIME), time / 180000, time / 3000 % 60, time / 50 % 60, time / 5 % 10);
            else
                sprintf(text, g_str_race_time_format_alt, GetLocalizedString(TEXT_TIME), time / 180000, time / 3000 % 60, time / 50 % 60, time / 5 % 10);
        }
        half = 0.5f;
        text_draw_medium(210, hud_scale_y(fy), (s64)color, text, -1); row++;
        if (row >= 10) break;
    }
    if (state->place > 10 && !g_hud_top_scroll_stopped && !player_seen) {
        sprintf(text, g_str_localized_label_format, GetLocalizedString(g_race_rank_string_ids[state->place - 1]), GetLocalizedString(TEXT_PLACE_2F81));
        y += 15;
        { int row_ = hud_scale_y((f32)y); text_draw_centered_medium(175, row_, 0x8000C0C0ULL, text, -1); }
        if (g_race_time_ticks / 50 % 60 < 10)
            sprintf(text, g_str_race_time_format, GetLocalizedString(TEXT_TIME), g_race_time_ticks / 180000, g_race_time_ticks / 3000 % 60, g_race_time_ticks / 50 % 60, g_race_time_ticks / 5 % 10);
        else
            sprintf(text, g_str_race_time_format_alt, GetLocalizedString(TEXT_TIME), g_race_time_ticks / 180000, g_race_time_ticks / 3000 % 60, g_race_time_ticks / 50 % 60, g_race_time_ticks / 5 % 10);
        { int row_ = hud_scale_y((f32)y); text_draw_medium(220, row_, 0x8000C0C0ULL, text, -1); }
    }
    if (object->state != 3) {
        f32 angle;
        angle = state->view_angle * 0.008726647f;
        g_view_params_l04.fov = FastSin(angle) / FastCos(angle);
        UpdateViewContext();
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    return 1;
}
