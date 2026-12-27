#include "common.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "globals/view_params.h"
#include "units.h"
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
/* hud_draw_race_ruler_us2 (6,312 bytes, USA v2.00, levels 04/11): the v2.00 copy of the race HUD
 * hud_draw_race_ruler (src/levels/shared/ui/display/hud_draw_race_ruler.c), ported like the PAL copy
 * (src/pal/levels/shared/ui/display/hud_draw_race_ruler.c). v2.00 adds a pad debug block (pad word +0x1A0,
 * four $gp counters printed through STUB_printf), loads p after it, reads the B table through
 * $gp (sized sda declaration, -Wa,-G16), adds 3.0 to the fuel bar's two y coordinates in mode 1
 * (hud_y3) and uses text id 0x2E2B. FAKEMATCH sites as in the v1.01 and PAL units, plus: the
 * 0x2E2B label and the 0x3F/0x40 sprites pass 1 instead of n20/one4 (allocation windows), psy and
 * psy2 order the spill slots, and a #pragma rac2_sched1_order list (-frac2-sched1-order, owner
 * ruling of 14 November 2026) orders seven insns. The v1.01 header follows. */
/* hud_draw_race_ruler (5,968 bytes; Barlow and Damosel): the race HUD (ruler, rank rows, markers).
 * A FAKEMATCH unit (owner ruling, 13 November 2026; config/fakematch.tsv): each site is marked
 * below. It builds with the switches of tools/compiler/transformers/l04_17308_rules.py and
 * earlier ones (config/cflags.txt; docs/build/compiler-notes.md). */
#include "structs/moby.h"
#include "structs/music.h"
#include "structs/vector.h"
#include "pvars/hoverbike_racer.h"

typedef struct { s32 v[4]; } HudRaceRulerRecord;
typedef struct { s32 id; float y; } HudRaceRulerSlot;

extern HudRaceRulerRecord g_race_ruler_quad_a;
extern s32 g_race_ruler_quad_b[4] __attribute__((sda));
extern s32 g_debug_tune_value_a_2_l04 __attribute__((sda));
extern s32 g_debug_tune_value_b_2_l04 __attribute__((sda));
extern s32 g_debug_tune_value_c_2_l04 __attribute__((sda));
extern s32 g_debug_tune_value_d_2_l04 __attribute__((sda));
extern char g_str_debug_tune_format_2_l04[];
extern void STUB_printf(const char *, ...);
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

typedef struct { char pad[0x1C4]; s32 m1C4, m1C8, m1CC, m1D0; float m1D4; s32 m1D8, m1DC, m1E0; } Marker;
#define OM(o) ((Marker *)(o))
#define CLAMP01(x) do { if ((x) > 1.0f) (x) = 1.0f; if ((x) < 0.0f) (x) = 0.0f; } while (0)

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
static __inline__ int hud_y3(float value)
{
    float y = value * g_hud_scale_l04 + 0.5f;
    if (g_race_hud_mode == 1)
        return (int)(y + 3.0f);
    return (int)y;
}
#define HC(k) hud_coord((k), D_L04_001B2D44, 0.5f)
#define HCN(k) hud_coord_a((k), D_L04_001B2D44, 0.5f, n20)
#define LY2(hd, k) label_y2((void *)(hd), (k), D_L04_001B2D44, 0.5f, 1)
#define LY(hd, k) label_y((void *)(hd), (k), D_L04_001B2D44, 0.5f, 1)

/* FAKEMATCH: order hint (owner ruling, 14 November 2026): the marker heading and the -1.0 constant
   are loaded before the heading call's result is copied out of $f0, so local-alloc gives them $f2
   and $f1 and the result keeps $f0; in both math_step_value_toward_target calls &tmp goes to $a0 before $a1. */
#pragma rac2_sched1_order 3145 3151 3142 3226 3228 3283 3285
s32 hud_draw_race_ruler_us2(void)
{
    HudRaceRulerRecord meter_colors = g_race_ruler_quad_a;
    PadState *pad = &g_pad_state;
    Moby *player = g_race_controller;
    RaceRulerQuadC meter_maxima = g_race_ruler_quad_c;
    HoverbikeRacerVars *vars;
    u8 *arrow_icon;
    EnemyHoverbikeVars *racer_vars;
    Moby *racer;
    char lap_text[16];
    Vec4 m[4];
    Vec4 arrow_matrix[4];
    Vec4 vD0, vE0, vF0;
    float tmp;
    s32 screen_x, screen_y, player_marker_y;
    u8 *hp;
    s32 *psy, *psy2; /* FAKEMATCH: named &sy and &sy2 declared after hp and before pa: their alter_reg slots 0x108/0x10C follow hp's 0x104 and precede pa's 0x110 */
    u8 *player_path, *player_segment, *racer_slots;
    Vec4 *m2; /* FAKEMATCH: named &m[2], declared last: its alter_reg slot 0x11C follows arr's 0x118 */
    float fr, fs, marker_fade, view_angle, route_angle, fa, fd;
    int boost_count, n20, racer_slot, i, boost_color, icon_frame, v, meter_color, v3, vy;
    int j;
    int one2;
    int none;
    int one3;
    int one4;
    float half;
    float rh;
    float fz;
    float k15;
    float tenth;
    int mcol;
    Vec4 *mv;
    char *s;

    if (((unsigned long long)((PadDwords *)pad)->held_pressed.l) & 0x400000001ULL) {
        u32 b = pad->held;
        if (b & 0x1000)
            g_debug_tune_value_b_2_l04++;
        else if (b & 0x4000)
            g_debug_tune_value_b_2_l04--;
        else if (b & 0x8000)
            g_debug_tune_value_a_2_l04--;
        else if (b & 0x2000)
            g_debug_tune_value_a_2_l04++;
        else if (b & 0x80)
            g_debug_tune_value_c_2_l04++;
        else if (b & 0x20)
            g_debug_tune_value_c_2_l04--;
        else if (b & 0x2)
            g_debug_tune_value_d_2_l04++;
        else if (b & 0x8)
            g_debug_tune_value_d_2_l04--;
        STUB_printf(g_str_debug_tune_format_2_l04, g_debug_tune_value_a_2_l04, g_debug_tune_value_b_2_l04, g_debug_tune_value_c_2_l04, g_debug_tune_value_d_2_l04);
    }
    n20 = 1;
    vars = player->pvars;
    if (player->command == n20)
        menu_draw_box_two_labels();
    if (g_race_banner_timer > 0) {
        DrawRaceTimerHud(player);
        fast_dec_word_timer(&g_race_banner_timer);
        if (g_race_banner_timer == 0xAD)
            PlayMobySound(0xD, 0, player);
    /* The racer's heading is more than 90 degrees off the route: show a warning box, probably
       the wrong-way message. */
    } else if (math_fabs(vars->steer) > (PI / 2)) {
        gfx_draw_rounded_box(HC(112.0f), HC(142.0f), 0xAF, g_screen_width - 0xAF, 0x60, 0x60442D00);
        hud_draw_box_frame(0x60, 0x55F0C070, (float)HC(112.0f), (float)HC(142.0f) /* FAKEMATCH: was HCN; drops one n20 ref so n20 lands at 23/250 */, 175.0f,
                      (float)(g_screen_width - 0xAF));
        {
            int x, y, len;
            do { s = GetLocalizedString(0x2E2B); x = g_screen_width / 2; y = label_y((void *)x, 118.0f, g_hud_scale_l04, 0.5f, 1); } while (0); len = strlen(s);
            text_draw_centered_large(x, y, 0x700000E4, s, len);
        }
        if (vars->unk_76C == 0) {
            MusicStreamState *context = &g_music_state;
            vars->unk_76C = n20;
            if ((context->secondary.handle != 0 || context->queued_secondary_track != -1) && (u16)((u16)context->secondary.state - 6) >= 2)
                context->secondary.state = STREAM_STOP;
        }
        if (vars->unk_76C != 0) {
            MusicStreamState *context = &g_music_state;
            if (!(int)context->secondary.handle && context->queued_secondary_track == -1) {
                context->queued_secondary_track = *(s32 *)(&vars->pad_75C[4]) + 0xBB8;
                *(u8 * *)&context->queued_volume = player;
            }
            snd_resume_music_stream();
        }
    }
    if (math_fabs(vars->steer) < (PI / 2) && vars->unk_76C != 0) {
        MusicStreamState *context = &g_music_state;
        vars->unk_76C = 0;
        if ((u16)((u16)context->secondary.state - 6) >= 2)
            context->secondary.state = STREAM_STOP;
    }
    if ((u32)(player->command - 1) < 4 || g_race_time_ticks < 0x3C)
        hud_draw_race_banner(player);
    if (g_ui_l04 != 0) {
        { float q = FastSin(0.56217057f) / FastCos(0.56217057f); ViewParams *cam = &g_view_params_l04; cam->fov = q; }
        UpdateViewContext();
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x2D); gfx_draw_scaled_object_two_axes(spr, 10.0f, 0x60442D00, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x2E); gfx_draw_scaled_object_two_axes(spr, 10.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (vars->unk_360 != 0) {
            float fr;
            meter_color = meter_colors.v[vars->unk_360 - 1];
            vF0.i[0] = meter_color;
            vF0.i[1] = meter_color;
            vF0.i[2] = meter_color;
            vF0.i[3] = meter_color;
            icon_frame = 0;
            switch (vars->unk_360) {
            case 1: icon_frame = 0; break;
            case 2: icon_frame = 1; break;
            case 3: icon_frame = 2; break;
            }
            hud_draw_sprite_gradient(GetIconFrame(0x7568, icon_frame), 0x3E, HC(17.0f), 0x28, HC(35.0f), &vF0);
            fr = (float)*(s32 *)(&vars->unk_364) / (float)meter_maxima.values[vars->unk_360];
            if (fr > 1.0f) fr = 1.0f;
            if (fr < 0.0f) fr = 0.0f;
            gfx_draw_screen_rectangle(0x6F, HC(28.0f), (int)(fr * 91.0f) + 0x6F, HC(41.0f), 0xFFFFF0, &vF0);
        }
        boost_count = vars->unk_33C;
        if (boost_count > 0) {
            if (g_race_ruler_last_value != boost_count) {
                if (g_race_ruler_last_value < boost_count)
                    g_race_ruler_flash_timer = 0x2D;
                else
                    g_race_ruler_flash_timer = 0;
                g_race_ruler_last_value = vars->unk_33C;
            }
            if (g_race_ruler_flash_timer > 0)
                g_race_ruler_flash_timer = g_race_ruler_flash_timer - 1;
            boost_color = FastTweenColor(0x603F00B2, 0x800000FF, (float)g_race_ruler_flash_timer * PER_SEC_SQ(80));
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x35); gfx_draw_scaled_object_two_axes(spr, 11.0f, boost_color, (float)LY(spr, 10.0f), 1.0f, 1.0f, (float)g_race_ruler_last_value); }
        } else {
            g_race_ruler_last_value = 0;
        }
        {
        one4 = 1;
        if (vars->start_delay != 0)
        fa = (float)*(s32 *)(&vars->start_delay) / (float)*(s32 *)(&vars->unk_650);
        else
        fa = (float)*(s32 *)(&vars->unk_338) * PER_SEC_SQ(15);
        if (fa > 1.0f) fa = 1.0f;
        if (fa < 0.0f) fa = 0.0f;
        vF0.i[0] = 0x603F00B2;
        vF0.i[1] = 0x603F00B2;
        vF0.i[2] = 0x603F00B2;
        vF0.i[3] = 0x603F00B2;
        gfx_draw_screen_rectangle(0x1A, hud_y3((float)(0x62 - (int)(fa * 74.0f))), 0x26, hud_y3(98.0f), 0xFFFFF0,
                      &vF0);
        }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x3F); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x60442D00, (float)label_y(spr, 10.0f, g_hud_scale_l04, 0.5f, 1), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x40); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)label_y(spr, 10.0f, g_hud_scale_l04, 0.5f, 1), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x41); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (g_current_map_index == LEVEL_BARLOW)
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x42); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        else
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x30); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (g_current_map_index == LEVEL_BARLOW && (g_race_challenge_table[g_current_race_index].flags & 4))
            { void *spr = (void *)(u32)image_table_find(g_ui_l04->images, 0x43); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x60FFDE8D, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        n20 = vars->unk_320;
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
            c = g_race_ruler_quad_b[n20 < 4 ? n20 - 1 : 3];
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
        one3 = 1; /* FAKEMATCH: before i = 0 so one3 is born before the &vec_f0 copy dies */
        i = 0;
        FastVecScale(&vD0, player->rot_rows, vars->speed + vars->boost_speed);
        hp = ((u8 *)player->position);
        transform_vector(&vE0, &vD0, m);
        racer_slots = vars->slots_1E4;
        fd = FastVecDot(&vE0, &g_route_frame_delta);
        player_path = &vars->unk_494;
        player_segment = &vars->unk_498;
        FastVecScale(&vD0, &g_route_frame_delta, fd);
        add_vectors(&vF0, &vE0, &vD0);
        ApproachValue(&g_race_ruler_scroll_offset, vE0.f[0] * -1.25f, PER_SEC(3));
        psy = (s32 *)&tmp; /* FAKEMATCH: dead store, overwritten next: its &tmp, the first, gives tmp its frame slot (0xF0) ahead of sy and sy2 */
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
                /* FAKEMATCH: set-once copy: sy is read after the top row */
                int y1 = hud_coord_a(21.0f, g_hud_scale_l04, rh, one3);
                AppendScreenRectPacket(screen_x, y1, screen_x + 1, hud_coord_a(55.0f, g_hud_scale_l04, rh, one3), mcol, 0);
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
            racer_slot = *(s32 *)((int)racer_slots + (j << 2));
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
                        float cur = OM(racer_vars)->m1D4; /* FAKEMATCH: set-once copy: the heading is read before tmp is stored */

                        tmp = t;
                        if (cur == -1.0f)
                            OM(racer_vars)->m1D4 = t;
                        else
                            math_approach_target_with_direction_mode(&racer_vars->steer, t, DEG_PER_SEC(8), DEG_PER_SEC(8), 4.712389f,
                                          &racer_vars->pad_1D8[8], 0);
                        }
                        v = OM(racer_vars)->m1CC;
                        if (v == none) {
                            OM(racer_vars)->m1CC = screen_x;
                        } else {
                            tmp = (float)v;
                            math_step_value_toward_target(&tmp, (u8 *)racer_vars->pad_1D8, (float)screen_x, PER_SEC_SQ(500), PER_SEC_SQ(500),
                                          PER_SEC(350));
                            OM(racer_vars)->m1CC = tmp;
                        }
                        v = OM(racer_vars)->m1D0;
                        if (v == none) {
                            OM(racer_vars)->m1D0 = screen_y;
                        } else {
                            tmp = (float)v;
                            math_step_value_toward_target(&tmp, (u8 *)&racer_vars->pad_1D8[4], (float)screen_y, PER_SEC_SQ(500), PER_SEC_SQ(500),
                                          PER_SEC(350));
                            OM(racer_vars)->m1D0 = tmp;
                        }
                        vD0.f[1] = OM(racer_vars)->m1D4;
                        vD0.f[0] = 0.0f;
                        vD0.f[2] = 0.0f;
                        euler_to_matrix(arrow_matrix, &vD0);
                        FastVecScale(arrow_matrix, arrow_matrix, *(float *)(arrow_icon + 0xC));
                        FastVecScale(&arrow_matrix[2], &arrow_matrix[2], *(float *)(arrow_icon + 0xC));
                        DrawNativeQuads(arrow_icon, (float)OM(racer_vars)->m1CC, (float)label_y(racer_vars, (float)OM(racer_vars)->m1D0, g_hud_scale_l04, half, one2),
                                      mcol, 0.0f, arrow_matrix);
                    } else {
                        OM(racer_vars)->m1D0 = none;
                        OM(racer_vars)->m1D4 = -1.0f;
                        OM(racer_vars)->m1CC = none;
                        OM(racer_vars)->m1E0 = 0;
                        OM(racer_vars)->m1D8 = 0;
                        OM(racer_vars)->m1DC = 0;
                    }
                    GetAnimationPathPoint(psy, psy2, racer_vars->anim_id, racer_vars->anim_frame, racer_vars->pad_1C4, &racer_vars->pad_1C4[4],
                                      vars);
                    AppendScreenRectPacket(screen_x - 2, hud_coord_a((float)(screen_y - 1), g_hud_scale_l04, half, one2), screen_x + 2, hud_coord_a((float)(screen_y + 3), g_hud_scale_l04, half, one2),
                                  0x600040E4, 0);
                }
            }
            j++;
        } while (j < 0x15);
        fa = fast_subtract_rotations(route_angle, player->rot[2]);
        if (vars->steer == -1.0f)
            vars->steer = fa;
        else
            math_approach_target_with_direction_mode(&vars->steer, fa, DEG_PER_SEC(8), DEG_PER_SEC(8), 4.712389f, &vars->unk_4B0, 0);
        vars->unk_49C = 0x183;
        v3 = vars->unk_4A0;
        if (v3 == -1) {
            vars->unk_4A0 = player_marker_y;
        } else {
            tmp = (float)v3;
            math_step_value_toward_target(&tmp, &vars->unk_4AC, (float)player_marker_y, PER_SEC_SQ(500), PER_SEC_SQ(500), PER_SEC(350));
            vars->unk_4A0 = tmp;
        }
        vD0.f[1] = vars->steer;
        vD0.f[0] = 0.0f;
        vD0.f[2] = 0.0f;
        euler_to_matrix(m, &vD0);
        FastVecScale(m, m, *(float *)(arrow_icon + 0xC));
        FastVecScale(m2, m2, *(float *)(arrow_icon + 0xC));
        DrawNativeQuads(arrow_icon, (float)*(s32 *)(&vars->unk_49C), (float)label_y(arrow_icon, (float)*(s32 *)(&vars->unk_4A0), g_hud_scale_l04, 0.5f, 1), 0x8000A6E4, 0.0f, m);
        GetAnimationPathPoint(psy, psy2, vars->anim_id, vars->anim_frame, player_path, player_segment, vars);
        AppendScreenRectPacket(screen_x, HC((float)screen_y), screen_x + 4, HC((float)(screen_y + 4)), 0x8000A6E4, 0);
        VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
        if (player->state != 3) {
            view_angle = vars->unk_28C * DEG_PER_SEC(30);
            { float q = FastSin(view_angle) / FastCos(view_angle); ViewParams *cam = &g_view_params_l04; cam->fov = q; }
            UpdateViewContext();
        }
    }
    return 1;
}
