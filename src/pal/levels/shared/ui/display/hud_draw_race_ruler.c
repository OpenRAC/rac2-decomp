#include "common.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/ui_pal.h"
#include "globals/view_params.h"
#include "pal_units.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/ui.h"
#include "globals/race_challenge_entry.h"
#include "globals/race_ruler_quad_c.h"

extern void AppendScreenRectPacket(int, int y0, int, int y1, unsigned long color, int is_subpixel);
extern void VU1_addGSregister(u32 final_word, u64 value);
extern void gfx_draw_rounded_box(int top, int bottom, int left, int right, int alpha, int rgb);
extern void gfx_draw_screen_rectangle(int left, int top, int right, int bottom, int z, void *colors);
/* hud_draw_race_ruler_pal (6,536 bytes; PAL levels 04 and 11): the PAL copy of the race HUD
 * hud_draw_race_ruler (src/levels/shared/ui/display/hud_draw_race_ruler.c). A FAKEMATCH unit (owner rulings of
 * 13 and 14 November 2026; config/fakematch.tsv): each site is marked, including one
 * #pragma rac2_sched1_order list (-frac2-sched1-order), allowed for this function as a last resort.
 * The list names insn UIDs: any change to this file needs a new list (tools/regalloc.py dumps).
 * Flags: the v1.01 unit's, plus -frac2-unsized-sda-no-cond-slot and -frac2-sched1-order.
 *
 * Against v1.01: a debug block (pad word g_pad_state+0x1A0 & 0x400000001 adjusts four sdata tuning
 * values and prints them with STUB_printf); 0xAD -> 0x90; a language-3 (g_pal_region_mode)
 * overlay 143 x 366; text id 0x2F95 -> 0xEBA; 50 Hz: 0x3C -> 0x32, 0x2D -> 0x25, 1/45 -> 1/37,
 * 1/240 -> 1/200, 0.05 -> 0.06, 5.8333335 -> 7.0000005, 0.002327106 -> 0.0033510327,
 * 0.1388889 -> 0.2; energy-bar rows three pixels lower in screen mode 1 (bar_y); the marker reset
 * stores m1D4 first. */
#include "structs/moby.h"
#include "structs/music.h"
#include "structs/pad.h"
#include "structs/vector.h"

typedef struct { s32 v[4]; } HudRaceRulerRecord;
typedef struct { s32 id; float y; } HudRaceRulerSlot;

extern HudRaceRulerRecord g_race_ruler_quad_a;
extern HudRaceRulerRecord g_race_ruler_quad_b;
extern RaceRulerQuadC g_race_ruler_quad_c;
extern char g_str_lap_counter_format[];
extern u8 *g_race_controller __attribute__((sda));
extern s32 g_race_banner_timer __attribute__((sda));
extern s32 g_current_race_index __attribute__((sda));
extern s32 g_race_ruler_last_value __attribute__((sda));
extern s32 g_race_ruler_flash_timer __attribute__((sda));
extern u8 *g_moby_pool_start_l04 __attribute__((sda));
extern s32 g_race_time_ticks;
extern s32 g_current_lap;
extern s32 g_screen_width;
extern s32 g_current_map_index;
extern UiState *g_ui_l04;
extern float g_hud_scale_l04;
extern char g_route_frame_origin[] MACRO_ADDR;
extern float g_route_frame_delta;
extern float D_L04_001B31A0_view[] __asm__("D_L04_001B31A0") MACRO_ADDR;
extern float g_race_ruler_scroll_offset;
extern ViewParams g_view_params_l04;
extern HudRaceRulerSlot g_race_ruler_slots[];
extern RaceChallengeEntry g_race_challenge_table[];
extern s32 g_race_rank_string_ids[];

extern int sprintf(char *, char *, ...);
extern void hud_draw_box_frame(int, int, float, float, float, float);
extern f32 math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern void gfx_draw_scaled_object_two_axes(void *, float, int, float, float, float, float);
extern void DrawNativeQuads(void *, float, float, int, float, void *);
extern void DrawRaceTimerHud(u8 *);
extern void GetAnimationPathPoint(void *, void *, int, int, void *, void *, void *);

typedef struct { char pad[0x1C4]; s32 unk_1C4, unk_1C8, unk_1CC, unk_1D0; float unk_1D4; s32 unk_1D8, unk_1DC, unk_1E0; } Marker;
#define OM(o) ((Marker *)(o))
#define CLAMP01(x) do { if ((x) > 1.0f) (x) = 1.0f; if ((x) < 0.0f) (x) = 0.0f; } while (0)

extern int g_race_hud_mode;
extern s32 g_debug_tune_value_a_l04 __attribute__((sda));
extern s32 g_debug_tune_value_b_l04 __attribute__((sda));
extern s32 g_debug_tune_value_c_l04 __attribute__((sda));
extern s32 g_debug_tune_value_d_l04 __attribute__((sda));
extern char g_str_debug_tune_format_l04[];
extern u8 g_pal_region_mode[] __attribute__((sda));
extern void STUB_printf(char *, ...);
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

static __inline__ int label_y2(void *handle, float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = scaled;
    if (mode == active)
        scaled = scale;
    if (handle != 0)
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
static __inline__ int hud_coord_a(float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = scaled;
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
static __inline__ int hud_coord_ah(float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = scaled;
    int copy;

    if (mode == active)
        scaled = scale;
    if (scaled == half)
        scaled = scale;
    if (result != 0)
        scaled = scale;
    copy = result;
    if (copy != 0)
        scaled = half;
    return result;
}
/* FAKEMATCH: label_y plus a second dead mode test (g_race_hud_mode + 1 == active): one more n20 reference, no code */
static __inline__ int label_y4(void *handle, float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    if (g_race_hud_mode + 1 == active)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return result;
}
/* The energy bar's rows: three lines lower in screen mode 1. */
static __inline__ int bar_y(float value)
{
    float scaled = value * g_hud_scale_l04 + 0.5f;

    if (g_race_hud_mode == 1)
        return (int)(scaled + 3.0f);
    return (int)scaled;
}
/* FAKEMATCH: label_y plus a dead test of the result: two more references to the title row's y, so it is allocated before n20 */
static __inline__ int label_y5(void *handle, float value, float scale, float half, int active)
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
    if (result != 0)
        scaled = scale;
    return result;
}
#define HC(k) hud_coord((k), D_L04_001B2D44, 0.5f)
#define HCN(k) hud_coord_a((k), D_L04_001B2D44, 0.5f, n20)
#define LY2(hd, k) label_y2((void *)(hd), (k), D_L04_001B2D44, 0.5f, 1)
#define LY(hd, k) label_y((void *)(hd), (k), D_L04_001B2D44, 0.5f, 1)

/* FAKEMATCH: order hint (owner ruling, 14 November 2026): the marker heading is loaded before the
   heading call's result is copied out of $f0, so local-alloc gives it $f1 and the result keeps $f0;
   in both math_step_value_toward_target calls &step_value goes to $a0 before $a1 is set. */
/* Draws the race ruler HUD: the rank rows and the racer markers along the ruler (PAL). */
#pragma rac2_sched1_order 3322 3319 3403 3405 3460 3462
s32 hud_draw_race_ruler_pal(void)
{
    HudRaceRulerRecord A = g_race_ruler_quad_a;
    HudRaceRulerRecord place_colors = g_race_ruler_quad_b;
    Moby *player = g_race_controller;
    RaceRulerQuadC C = g_race_ruler_quad_c;
    u8 *p;
    u8 *arrow_icon;
    EnemyHoverbikeVars *racer_vars;
    Moby *racer;
    char lap_text[16];
    Vec4 m[4];
    Vec4 arrow_matrix[4];
    Vec4 vD0, vE0, vF0;
    float tmp;
    s32 screen_x, screen_y, player_marker_y;
    u8 *player_path, *player_segment, *racer_slots;
    Vec4 *m2; /* FAKEMATCH: named &m[2] declared before hp: its alter_reg slot 0x114 precedes hp's 0x124 */
    u8 *hp;
    s32 *psy, *psy2; /* FAKEMATCH: named &sy and &sy2 declared before pa, pb and arr: their slots 0x11C and 0x120 precede pa's 0x124 */
    u8 *pa, *pb, *arr;
    float fr, fs, marker_fade, view_angle, route_angle, fa, fd;
    int boost_count, n20, racer_slot, i, boost_color, icon_frame, v, meter_color, v3, vy;
    int j;
    int one2;
    int none;
    int one3;
    float half;
    float rh;
    float fz;
    float tenth;
    int mcol;
    char *s;

    if (((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l) & 0x400000001ULL) {
        u32 b = g_pad_state.held;
        if (b & 0x1000) g_debug_tune_value_b_l04++;
        else if (b & 0x4000) g_debug_tune_value_b_l04--;
        else if (b & 0x8000) g_debug_tune_value_a_l04--;
        else if (b & 0x2000) g_debug_tune_value_a_l04++;
        else if (b & 0x80) g_debug_tune_value_c_l04++;
        else if (b & 0x20) g_debug_tune_value_c_l04--;
        else if (b & 0x2) g_debug_tune_value_d_l04++;
        else if (b & 0x8) g_debug_tune_value_d_l04--;
        STUB_printf(g_str_debug_tune_format_l04, g_debug_tune_value_a_l04, g_debug_tune_value_b_l04, g_debug_tune_value_c_l04, g_debug_tune_value_d_l04);
    }
    p = player->pvars;
    if (player->command == 1)
        menu_draw_box_two_labels();
    if (g_race_banner_timer > 0) {
        DrawRaceTimerHud(player);
        fast_dec_word_timer(&g_race_banner_timer);
        if (g_race_banner_timer == 0x90)
            PlayMobySound(0xD, 0, player);
    } else if (math_fabs(*(float *)(p + 0x4A4)) > (PI / 2)) {
        if (g_pal_region_mode[0] == 3) {
            gfx_draw_rounded_box(HC(112.0f), HC(142.0f), 0x8F, 0x16E, 0x60, 0x60442D00);
            hud_draw_box_frame(0x60, 0x55F0C070, (float)HC(112.0f), (float)HC(142.0f), 143.0f, 366.0f);
        } else {
        gfx_draw_rounded_box(HC(112.0f), HC(142.0f), 0xAF, g_screen_width - 0xAF, 0x60, 0x60442D00);
        hud_draw_box_frame(0x60, 0x55F0C070, (float)HC(112.0f), (float)HC(142.0f) /* FAKEMATCH: was HCN; drops one n20 ref so n20 lands at 23/250 */, 175.0f,
                      (float)(g_screen_width - 0xAF));
        }
        {
            int x, y, len;
            do { n20 = 1; s = GetLocalizedString(0xEBA); x = g_screen_width / 2; y = label_y5((void *)x, 118.0f, g_hud_scale_l04, 0.5f, 1); } while (0); len = strlen(s);
            text_draw_centered_large(x, y, 0x700000E4, s, len);
        }
        if (*(s32 *)(p + 0x76C) == 0) {
            MusicStreamState *context = &g_music_state;
            *(s32 *)(p + 0x76C) = n20;
            if ((context->secondary.handle != 0 || context->queued_secondary_track != -1) && (u16)((u16)context->secondary.state - 6) >= 2)
                context->secondary.state = STREAM_STOP;
        }
        if (*(s32 *)(p + 0x76C) != 0) {
            MusicStreamState *context = &g_music_state;
            if (!(int)context->secondary.handle && context->queued_secondary_track == -1) {
                context->queued_secondary_track = *(s32 *)(p + 0x760) + 0xBB8;
                *(u8 * *)&context->queued_volume = player;
            }
            snd_resume_music_stream();
        }
    }
    if (math_fabs(*(float *)(p + 0x4A4)) < (PI / 2) && *(s32 *)(p + 0x76C) != 0) {
        MusicStreamState *context = &g_music_state;
        *(s32 *)(p + 0x76C) = 0;
        if ((u16)((u16)context->secondary.state - 6) >= 2)
            context->secondary.state = STREAM_STOP;
    }
    if ((u32)(player->command - 1) < 4 || g_race_time_ticks < 0x32)
        hud_draw_race_banner(player);
    if (g_ui_l04 != 0) {
        { float q = FastSin(0.56217057f) / FastCos(0.56217057f); ViewParams *cam = &g_view_params_l04; cam->fov = q; }
        UpdateViewContext();
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x2D); gfx_draw_scaled_object_two_axes(spr, 10.0f, 0x60442D00, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x2E); gfx_draw_scaled_object_two_axes(spr, 10.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (*(s32 *)(p + 0x360) != 0) {
            float fr;
            meter_color = A.v[*(s32 *)(p + 0x360) - 1];
            vF0.i[0] = meter_color;
            vF0.i[1] = meter_color;
            vF0.i[2] = meter_color;
            vF0.i[3] = meter_color;
            icon_frame = 0;
            switch (*(s32 *)(p + 0x360)) {
            case 1: icon_frame = 0; break;
            case 2: icon_frame = 1; break;
            case 3: icon_frame = 2; break;
            }
            hud_draw_sprite_gradient(GetIconFrame(0x7568, icon_frame), 0x3E, HC(17.0f), 0x28, HC(35.0f), &vF0);
            fr = (float)*(s32 *)(p + 0x364) / (float)C.values[*(s32 *)(p + 0x360)];
            if (fr > 1.0f) fr = 1.0f;
            if (fr < 0.0f) fr = 0.0f;
            gfx_draw_screen_rectangle(0x6F, HC(28.0f), (int)(fr * 91.0f) + 0x6F, HC(41.0f), 0xFFFFF0, &vF0);
        }
        boost_count = *(s32 *)(p + 0x33C);
        if (boost_count > 0) {
            if (g_race_ruler_last_value != boost_count) {
                if (g_race_ruler_last_value < boost_count)
                    g_race_ruler_flash_timer = 0x25;
                else
                    g_race_ruler_flash_timer = 0;
                g_race_ruler_last_value = *(s32 *)(p + 0x33C);
            }
            if (g_race_ruler_flash_timer > 0)
                g_race_ruler_flash_timer = g_race_ruler_flash_timer - 1;
            boost_color = FastTweenColor(0x603F00B2, 0x800000FF, (float)g_race_ruler_flash_timer * 0.027027028f);
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x35); gfx_draw_scaled_object_two_axes(spr, 11.0f, boost_color, (float)LY(spr, 10.0f), 1.0f, 1.0f, (float)g_race_ruler_last_value); }
        } else {
            g_race_ruler_last_value = 0;
        }
        {
        if (*(s32 *)(p + 0x278) != 0)
            fa = (float)*(s32 *)(p + 0x278) / (float)*(s32 *)(p + 0x650);
        else
            fa = (float)*(s32 *)(p + 0x338) * 0.005f;
        if (fa > 1.0f) fa = 1.0f;
        if (fa < 0.0f) fa = 0.0f;
        vF0.i[0] = 0x603F00B2;
        vF0.i[1] = 0x603F00B2;
        vF0.i[2] = 0x603F00B2;
        vF0.i[3] = 0x603F00B2;
        gfx_draw_screen_rectangle(0x1A, bar_y((float)(0x62 - (int)(fa * 74.0f))), 0x26, bar_y(98.0f), 0xFFFFF0,
                      &vF0);
        }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x3F); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x60442D00, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x40); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x41); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (g_current_map_index == LEVEL_BARLOW)
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x42); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        else
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x30); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (g_current_map_index == LEVEL_BARLOW && (g_race_challenge_table[g_current_race_index].flags & 4))
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x43); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x60FFDE8D, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        n20 = *(s32 *)(p + 0x320);
        if ((u32)(n20 - 1) >= 0x14)
            n20 = 0x14;
        {
            int y;
            int c;
            int k;
            mcol = n20 >= 0xA ? 0x11D : 0x123;
            k = g_race_rank_string_ids[n20 - 1]; /* FAKEMATCH: index precomputed outside the group */
            /* FAKEMATCH: call inside the rank-row group so the 24.0 li.s precedes the s copy (0xAF8); label_y4 with n20 active keeps n20 (23/250 = 0.368..0.375 window) above s and below the s1 allocno */
            do { s = GetLocalizedString(k); y = label_y4((void *)n20, 24.0f, g_hud_scale_l04, 0.5f, n20); } while (0);
            c = place_colors.v[n20 < 4 ? n20 - 1 : 3];
            text_draw_medium(mcol, y, c, s, -1);
        }
        {
            int r = sprintf(lap_text, g_str_lap_counter_format, g_current_lap + 1, 3);
            int y = label_y3((void *)r, 71.0f, g_hud_scale_l04, 0.5f, 1);
            int len = strlen(lap_text);
            text_draw_centered_medium(0x1D5, y, 0x60F0F0F0, lap_text, len);
        }
        set_identity_matrix(m);
        matrix_from_basis_rows(m, &g_route_frame_delta);
        AppendScreenRectPacket(0x157, HC(36.0f), 0x1AB, HC(37.0f), 0x25F0C070, 0);
        AppendScreenRectPacket(0x151, HC(28.0f), 0x1AB, HC(29.0f), 0x25F0C070, 0);
        AppendScreenRectPacket(0x160, HC(45.0f), 0x1AB, HC(46.0f), 0x25F0C070, 0);
        one3 = 1; /* FAKEMATCH: before i = 0 so one3 is born before the &vF0 copy dies */
        i = 0;
        FastVecScale(&vD0, player->rot_rows, *(float *)(p + 0x30C) + *(float *)(p + 0x27C));
        hp = ((u8 *)player->position);
        transform_vector(&vE0, &vD0, m);
        arr = p + 0x1E4;
        fd = FastVecDot(&vE0, &g_route_frame_delta);
        pa = p + 0x494;
        pb = p + 0x498;
        FastVecScale(&vD0, &g_route_frame_delta, fd);
        add_vectors(&vF0, &vE0, &vD0);
        ApproachValue(&g_race_ruler_scroll_offset, vE0.f[0] * -1.25f, 0.060000002f);
        psy = (s32 *)&tmp; /* FAKEMATCH: dead store, overwritten next: its &step_value, the first, gives step_value its frame slot (0x100) ahead of sy and sy2 */
        psy = &screen_x; /* FAKEMATCH: set-once &sy, see decl */
        psy2 = &screen_y; /* FAKEMATCH: set-once &sy2, see decl */
        m2 = &m[2]; /* FAKEMATCH: set-once &m[2], see decl */
        /* Scroll the nine ruler ticks and wrap them around. A slot's y member holds the tick's
           horizontal screen position. */
        for (; i < 9; i++) {
            fz = 0.0f; /* FAKEMATCH: set-once zero, hoisted first (retail preheader order) */
            rh = 0.5f; /* FAKEMATCH: per-iteration ruler half, hoisted by loop.c; reload_cse makes it retail's mov.s f23,f20 (gcse would otherwise copy-propagate the 0.5 register into the ruler) */
            screen_x = (int)(g_race_ruler_slots[i].y + g_race_ruler_scroll_offset);
            if (screen_x < 0x164 && g_race_ruler_scroll_offset < fz /* FAKEMATCH: fz */) {
                if (i == 0)
                    g_race_ruler_slots[0].y = g_race_ruler_slots[8].y + 8.0f;
                else
                    g_race_ruler_slots[i].y = g_race_ruler_slots[i - 1].y + 8.0f;
            } else if (screen_x >= 0x1A4 && g_race_ruler_scroll_offset > 0.0f) {
                if (i == 8)
                    g_race_ruler_slots[8].y = g_race_ruler_slots[0].y - 8.0f;
                else
                    g_race_ruler_slots[i].y = g_race_ruler_slots[i + 1].y - 8.0f;
            }
            g_race_ruler_slots[i].y = g_race_ruler_slots[i].y + g_race_ruler_scroll_offset;
            screen_x = g_race_ruler_slots[i].y;
            if (screen_x < 0x173)
                fr = ((float)screen_x - 355.0f) * PER_SEC(4);
            else if (screen_x >= 0x195)
                fr = (420.0f - (float)screen_x) * PER_SEC(4);
            else
                fr = 1.0f;
            if (fr > 1.0f) fr = 1.0f;
            if (fr < 0.0f) fr = 0.0f;
            mcol = FastTweenColor(0x10F0C070, 0x25F0C070, fr);
            {
                int top = hud_coord_a(21.0f, g_hud_scale_l04, rh, one3); /* FAKEMATCH: set-once copy: sy is read after the top row */

                AppendScreenRectPacket(screen_x, top, screen_x + 1, hud_coord_a(55.0f, g_hud_scale_l04, rh, one3), mcol, 0);
            }
        }
        FastVecSub(&vE0, hp, g_route_frame_origin);
        transform_vector(&vD0, &vE0, m);
        fa = vD0.f[1] * 0.2f;
        if (fa > 1.0f)
            fa = 1.0f;
        if (fa < -1.0f)
            fa = -1.0f;
        player_marker_y = (int)(fa * 13.0f) + 0x24;
        arrow_icon = (float *)(u32)image_table_find(g_ui_l04->images, 0x3E);
        route_angle = fast_arc_tan(g_route_frame_delta, D_L04_001B31A0_view[1]);
        j = 0;
        none = -1; /* FAKEMATCH: set-once -1 after j = 0 puts j's daddu fp before the hoisted -1 (0x1070/0x1090) */
        one2 = 1;
        half = 0.5f;
        tenth = 0.1f;
        do {
            racer_slot = *(s32 *)((int)arr + (j << 2));
            if (racer_slot != none) {
                racer = g_moby_pool_start_l04 + (racer_slot << 8);
                racer_vars = racer->pvars;
                if (racer->state == 2 || player->command == one2 || player->command == 3) {
                    FastVecSub(&vE0, racer->position, g_route_frame_origin);
                    transform_vector(&vD0, &vE0, m);
                    screen_x = (int)(vD0.f[0] + vD0.f[0]) + 0x183;
                    vy = (int)(vD0.f[1] * 4.0f);
                    screen_y = vy + 0x24;
                    if ((u32)(vy + 0xD) < 0x1B && screen_x < 0x1A5 && screen_x >= 0x168) {
                        if (screen_x < 0x173)
                            marker_fade = ((float)screen_x - 360.0f) * tenth;
                        else if (screen_x >= 0x19A)
                            marker_fade = (420.0f - (float)screen_x) * tenth;
                        else
                            marker_fade = 1.0f;
                        if (marker_fade == 1.0f) {
                            if (screen_y < 0x1D)
                                marker_fade = ((float)screen_y - 23.0f) * 0.2f;
                            else if (screen_y >= 0x2C)
                                marker_fade = (49.0f - (float)screen_y) * 0.2f;
                        }
                        mcol = FastTweenColor(0x100040E4, 0x600040E4, marker_fade);
                        {
                        float t = fast_subtract_rotations(route_angle, racer->rot[2]);
                        float cur = OM(racer_vars)->unk_1D4; /* FAKEMATCH: set-once copy: the heading is read before step_value is stored */

                        tmp = t;
                        if (cur == -1.0f)
                            OM(racer_vars)->unk_1D4 = t;
                        else
                            math_approach_target_with_direction_mode(&racer_vars->steer, t, PAL_ACCEL(DEG_PER_SEC(8)), PAL_ACCEL(DEG_PER_SEC(8)), 4.712389f,
                                          &racer_vars->pad_1D8[8], 0);
                        }
                        v = OM(racer_vars)->unk_1CC;
                        if (v == none) {
                            OM(racer_vars)->unk_1CC = screen_x;
                        } else {
                            tmp = (float)v;
                            math_step_value_toward_target(&tmp, racer_vars->pad_1D8, (float)screen_x, 0.2f, 0.2f,
                                          PAL_SPEED(PER_SEC(350)));
                            OM(racer_vars)->unk_1CC = tmp;
                        }
                        v = OM(racer_vars)->unk_1D0;
                        if (v == none) {
                            OM(racer_vars)->unk_1D0 = screen_y;
                        } else {
                            tmp = (float)v;
                            math_step_value_toward_target(&tmp, &racer_vars->pad_1D8[4], (float)screen_y, 0.2f, 0.2f,
                                          PAL_SPEED(PER_SEC(350)));
                            OM(racer_vars)->unk_1D0 = tmp;
                        }
                        vD0.f[1] = OM(racer_vars)->unk_1D4;
                        vD0.f[0] = 0.0f;
                        vD0.f[2] = 0.0f;
                        euler_to_matrix(arrow_matrix, &vD0);
                        FastVecScale(arrow_matrix, arrow_matrix, *(float *)(arrow_icon + 0xC));
                        FastVecScale(&arrow_matrix[2], &arrow_matrix[2], *(float *)(arrow_icon + 0xC));
                        DrawNativeQuads(arrow_icon, (float)OM(racer_vars)->unk_1CC, (float)label_y(racer_vars, (float)OM(racer_vars)->unk_1D0, g_hud_scale_l04, half, one2),
                                      mcol, 0.0f, arrow_matrix);
                    } else {
                        OM(racer_vars)->unk_1D4 = -1.0f;
                        OM(racer_vars)->unk_1D0 = none;
                        OM(racer_vars)->unk_1CC = none;
                        OM(racer_vars)->unk_1E0 = 0;
                        OM(racer_vars)->unk_1D8 = 0;
                        OM(racer_vars)->unk_1DC = 0;
                    }
                    GetAnimationPathPoint(psy, psy2, racer_vars->anim_id, racer_vars->anim_frame, racer_vars->pad_1C4, &racer_vars->pad_1C4[4],
                                      p);
                    AppendScreenRectPacket(screen_x - 2, hud_coord_a((float)(screen_y - 1), g_hud_scale_l04, half, one2), screen_x + 2, hud_coord_a((float)(screen_y + 3), g_hud_scale_l04, half, one2),
                                  0x600040E4, 0);
                }
            }
            j++;
        } while (j < 0x15);
        fa = fast_subtract_rotations(route_angle, player->rot[2]);
        if (*(float *)(p + 0x4A4) == -1.0f)
            *(float *)(p + 0x4A4) = fa;
        else
            math_approach_target_with_direction_mode(p + 0x4A4, fa, PAL_ACCEL(DEG_PER_SEC(8)), PAL_ACCEL(DEG_PER_SEC(8)), 4.712389f, p + 0x4B0, 0);
        *(s32 *)(p + 0x49C) = 0x183;
        v3 = *(s32 *)(p + 0x4A0);
        if (v3 == -1) {
            *(s32 *)(p + 0x4A0) = player_marker_y;
        } else {
            tmp = (float)v3;
            math_step_value_toward_target(&tmp, p + 0x4AC, (float)player_marker_y, 0.2f, 0.2f, PAL_SPEED(PER_SEC(350)));
            *(s32 *)(p + 0x4A0) = tmp;
        }
        vD0.f[1] = *(float *)(p + 0x4A4);
        vD0.f[0] = 0.0f;
        vD0.f[2] = 0.0f;
        euler_to_matrix(m, &vD0);
        FastVecScale(m, m, *(float *)(arrow_icon + 0xC));
        FastVecScale(m2, m2, *(float *)(arrow_icon + 0xC));
        DrawNativeQuads(arrow_icon, (float)*(s32 *)(p + 0x49C), (float)label_y(arrow_icon, (float)*(s32 *)(p + 0x4A0), g_hud_scale_l04, 0.5f, 1), 0x8000A6E4, 0.0f, m);
        GetAnimationPathPoint(psy, psy2, *(s32 *)(p + 0x314), *(s32 *)(p + 0x318), pa, pb, p);
        AppendScreenRectPacket(screen_x, HC((float)screen_y), screen_x + 4, HC((float)(screen_y + 4)), 0x8000A6E4, 0);
        VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
        if (player->state != 3) {
            view_angle = *(float *)(p + 0x28C) * DEG_PER_SEC(30);
            { float q = FastSin(view_angle) / FastCos(view_angle); ViewParams *cam = &g_view_params_l04; cam->fov = q; }
            UpdateViewContext();
        }
    }
    return 1;
}
