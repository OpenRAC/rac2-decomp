#include "names.h"
/* func_US2_L04_004188B8 (6,312 bytes, USA v2.00, levels 04/11): the v2.00 copy of the race HUD
 * func_L04_00417308 (src/levels/shared/ui/display/hud_draw_race_ruler.c), ported like the PAL copy
 * (src/pal/levels/shared/ui/display/hud_draw_race_ruler.c). v2.00 adds a pad debug block (pad word +0x1A0,
 * four $gp counters printed through func_0026FEB8), loads p after it, reads the B table through
 * $gp (sized sda declaration, -Wa,-G16), adds 3.0 to the fuel bar's two y coordinates in mode 1
 * (hud_y3) and uses text id 0x2E2B. FAKEMATCH sites as in the v1.01 and PAL units, plus: the
 * 0x2E2B label and the 0x3F/0x40 sprites pass 1 instead of n20/one4 (allocation windows), psy and
 * psy2 order the spill slots, and a #pragma rac2_sched1_order list (-frac2-sched1-order, owner
 * ruling of 14 November 2026) orders seven insns. The v1.01 header follows. */
/* func_L04_00417308 (5,968 bytes; Barlow and Damosel): the race HUD (ruler, rank rows, markers).
 * A FAKEMATCH unit (owner ruling, 13 November 2026; config/fakematch.tsv): each site is marked
 * below. It builds with the switches of tools/compiler/transformers/l04_17308_rules.py and
 * earlier ones (config/cflags.txt; docs/build/compiler-notes.md). */
#include "common.h"
#include "structs/moby.h"
#include "structs/music.h"
#include "structs/vector.h"
#include "structs/pad.h"

typedef struct { s32 v[4]; } T4;
typedef struct { s32 v[5]; } T5;
typedef struct { s32 id; float y; } Slot;
typedef struct { s32 a; s32 flags; char pad[56]; } Rec;

extern T4 g_race_ruler_quad_a;
extern s32 g_race_ruler_quad_b[4] __attribute__((sda));
extern PadState g_pad_state;
extern s32 g_debug_l04_tune_value_a_2 __attribute__((sda));
extern s32 g_debug_l04_tune_value_b_2 __attribute__((sda));
extern s32 g_debug_l04_tune_value_c_2 __attribute__((sda));
extern s32 g_debug_l04_tune_value_d_2 __attribute__((sda));
extern char g_str_l04_debug_tune_format_2[];
extern void STUB_printf(const char *, ...);
extern T5 g_race_ruler_quad_c;
extern char g_str_lap_counter_format[];
extern u8 *g_race_controller __attribute__((sda));
extern s32 g_race_banner_timer __attribute__((sda));
extern s32 g_current_race_index __attribute__((sda));
extern s32 g_race_ruler_last_value __attribute__((sda));
extern s32 g_race_ruler_flash_timer __attribute__((sda));
extern u8 *g_moby_l04_pool __attribute__((sda));
extern s32 g_race_time_ticks;
extern s32 g_current_lap;
extern s32 g_screen_width;
extern s32 g_current_map_index;
extern s32 g_popup_resource_table;
extern float g_race_hud_layout_scale;
extern char g_route_frame_origin[] MACRO_ADDR;
extern float g_route_frame_delta;
extern float g_route_frame_extra;
extern float D_L04_001B31A0_view[] __asm__("D_L04_001B31A0") MACRO_ADDR;
extern float g_race_ruler_scroll_offset;
extern char g_water_camera[];
extern MusicStreamState g_music_state;
extern Slot g_race_ruler_slots[];
extern Rec g_race_challenge_table[];
extern s32 g_race_rank_string_ids[];

extern int func_001157AC(char *);
extern int sprintf(char *, char *, ...);
extern void UpdateViewContext(void);
extern void gfx_draw_screen_rectangle(int, int, int, int, int, void *);
extern void gfx_draw_rounded_box(int, int, int, int, int, int);
extern void text_draw_medium(int, int, unsigned long long, char *, int);
extern int text_draw_centered_medium(int, int, unsigned long long, char *, int);
extern int text_draw_centered_large(int, int, unsigned long long, char *, int);
extern int fast_dec_word_timer(void *);
extern float math_fabs(float);
extern void add_vectors(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void transform_vector(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern void set_identity_matrix(void *);
extern void euler_to_matrix(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern float fast_subtract_rotations(float, float);
extern int FastTweenColor(int, int, float);
extern char *GetLocalizedString(int);
extern int GetIconFrame(int, int);
extern void hud_draw_sprite_gradient(int, int, int, int, int, void *);
extern void AppendScreenRectPacket(int, int, int, int, unsigned long long, int);
extern void hud_draw_box_frame(int, int, float, float, float, float);
extern float ApproachValue(float *, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern f32 math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern int snd_resume_music_stream(void);
extern int PlayMobySound(int, int, void *);
extern void VU1_addGSregister(unsigned int, unsigned long long);
extern void gfx_draw_scaled_object_two_axes(void *, float, int, float, float, float, float);
extern void DrawNativeQuads(void *, float, float, int, float, void *);
extern void *image_table_find(void *, int);
extern void hud_draw_race_banner(u8 *);
extern void menu_draw_box_two_labels();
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

static __inline__ int label_y2(void *handle, float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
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
    int result = (int)scaled;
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
    int result = (int)scaled;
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
static __inline__ int hud_coord_ah(float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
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
/* FAKEMATCH: label_y plus a second dead mode test (D_L04_001B2D40 + 1 == active): one more n20 reference, no code */
static __inline__ int label_y4(void *handle, float value, float scale, float half, int active)
{
    int mode = g_race_hud_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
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
    float y = value * g_race_hud_layout_scale + 0.5f;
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
   and $f1 and the result keeps $f0; in both func_002AA548 calls &tmp goes to $a0 before $a1. */
#pragma rac2_sched1_order 3145 3151 3142 3226 3228 3283 3285
s32 hud_draw_race_ruler_us2(void)
{
    T4 A = g_race_ruler_quad_a;
    char *pad = (char *)&g_pad_state;
    Moby *controller = g_race_controller;
    T5 C = g_race_ruler_quad_c;
    u8 *vars;
    u8 *obj;
    u8 *o;
    Moby *e;
    char buf[16];
    Vec4 m[4];
    Vec4 v90[4];
    Vec4 vec_d0, vec_e0, vec_f0;
    float tmp;
    s32 sy, sy2, sy3;
    u8 *hp;
    s32 *psy, *psy2; /* FAKEMATCH: named &sy and &sy2 declared after hp and before pa: their alter_reg slots 0x108/0x10C follow hp's 0x104 and precede pa's 0x110 */
    u8 *pa, *pb, *arr;
    Vec4 *m2; /* FAKEMATCH: named &m[2], declared last: its alter_reg slot 0x11C follows arr's 0x118 */
    float fr, fs, fm, fe, f21, fa, fd;
    int n33, n20, ne, i, col, idx, v, va, v3, vy;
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

    if (*(unsigned long long *)(pad + 0x1A0) & 0x400000001ULL) {
        u32 b = *(u32 *)(pad + 0x1A0);
        if (b & 0x1000)
            g_debug_l04_tune_value_b_2++;
        else if (b & 0x4000)
            g_debug_l04_tune_value_b_2--;
        else if (b & 0x8000)
            g_debug_l04_tune_value_a_2--;
        else if (b & 0x2000)
            g_debug_l04_tune_value_a_2++;
        else if (b & 0x80)
            g_debug_l04_tune_value_c_2++;
        else if (b & 0x20)
            g_debug_l04_tune_value_c_2--;
        else if (b & 0x2)
            g_debug_l04_tune_value_d_2++;
        else if (b & 0x8)
            g_debug_l04_tune_value_d_2--;
        STUB_printf(g_str_l04_debug_tune_format_2, g_debug_l04_tune_value_a_2, g_debug_l04_tune_value_b_2, g_debug_l04_tune_value_c_2, g_debug_l04_tune_value_d_2);
    }
    n20 = 1;
    vars = controller->pvars;
    if (controller->command == n20)
        menu_draw_box_two_labels();
    if (g_race_banner_timer > 0) {
        DrawRaceTimerHud(controller);
        fast_dec_word_timer(&g_race_banner_timer);
        if (g_race_banner_timer == 0xAD)
            PlayMobySound(0xD, 0, controller);
    } else if (math_fabs(*(float *)(vars + 0x4A4)) > 1.5707964f) {
        gfx_draw_rounded_box(HC(112.0f), HC(142.0f), 0xAF, g_screen_width - 0xAF, 0x60, 0x60442D00);
        hud_draw_box_frame(0x60, 0x55F0C070, (float)HC(112.0f), (float)HC(142.0f) /* FAKEMATCH: was HCN; drops one n20 ref so n20 lands at 23/250 */, 175.0f,
                      (float)(g_screen_width - 0xAF));
        {
            int x, y, len;
            do { s = GetLocalizedString(0x2E2B); x = g_screen_width / 2; y = label_y((void *)x, 118.0f, g_race_hud_layout_scale, 0.5f, 1); } while (0); len = func_001157AC(s);
            text_draw_centered_large(x, y, 0x700000E4, s, len);
        }
        if (*(s32 *)(vars + 0x76C) == 0) {
            MusicStreamState *context = &g_music_state;
            *(s32 *)(vars + 0x76C) = n20;
            if ((context->secondary.handle != 0 || context->queued_secondary_track != -1) && (u16)((u16)context->secondary.state - 6) >= 2)
                context->secondary.state = STREAM_STOP;
        }
        if (*(s32 *)(vars + 0x76C) != 0) {
            MusicStreamState *context = &g_music_state;
            if (!(int)context->secondary.handle && context->queued_secondary_track == -1) {
                context->queued_secondary_track = *(s32 *)(vars + 0x760) + 0xBB8;
                *(u8 * *)&context->queued_volume = controller;
            }
            snd_resume_music_stream();
        }
    }
    if (math_fabs(*(float *)(vars + 0x4A4)) < 1.5707964f && *(s32 *)(vars + 0x76C) != 0) {
        MusicStreamState *context = &g_music_state;
        *(s32 *)(vars + 0x76C) = 0;
        if ((u16)((u16)context->secondary.state - 6) >= 2)
            context->secondary.state = STREAM_STOP;
    }
    if ((u32)(controller->command - 1) < 4 || g_race_time_ticks < 0x3C)
        hud_draw_race_banner(controller);
    if (g_popup_resource_table != 0) {
        { float q = FastSin(0.56217057f) / FastCos(0.56217057f); u8 *cam = g_water_camera; *(float *)(cam + 0xB0) = q; }
        UpdateViewContext();
        { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x2D); gfx_draw_scaled_object_two_axes(spr, 10.0f, 0x60442D00, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x2E); gfx_draw_scaled_object_two_axes(spr, 10.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (*(s32 *)(vars + 0x360) != 0) {
            float fr;
            va = A.v[*(s32 *)(vars + 0x360) - 1];
            vec_f0.i[0] = va;
            vec_f0.i[1] = va;
            vec_f0.i[2] = va;
            vec_f0.i[3] = va;
            idx = 0;
            switch (*(s32 *)(vars + 0x360)) {
            case 1: idx = 0; break;
            case 2: idx = 1; break;
            case 3: idx = 2; break;
            }
            hud_draw_sprite_gradient(GetIconFrame(0x7568, idx), 0x3E, HC(17.0f), 0x28, HC(35.0f), &vec_f0);
            fr = (float)*(s32 *)(vars + 0x364) / (float)C.v[*(s32 *)(vars + 0x360)];
            if (fr > 1.0f) fr = 1.0f;
            if (fr < 0.0f) fr = 0.0f;
            gfx_draw_screen_rectangle(0x6F, HC(28.0f), (int)(fr * 91.0f) + 0x6F, HC(41.0f), 0xFFFFF0, &vec_f0);
        }
        n33 = *(s32 *)(vars + 0x33C);
        if (n33 > 0) {
            if (g_race_ruler_last_value != n33) {
                if (g_race_ruler_last_value < n33)
                    g_race_ruler_flash_timer = 0x2D;
                else
                    g_race_ruler_flash_timer = 0;
                g_race_ruler_last_value = *(s32 *)(vars + 0x33C);
            }
            if (g_race_ruler_flash_timer > 0)
                g_race_ruler_flash_timer = g_race_ruler_flash_timer - 1;
            col = FastTweenColor(0x603F00B2, 0x800000FF, (float)g_race_ruler_flash_timer * 0.022222223f);
            { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x35); gfx_draw_scaled_object_two_axes(spr, 11.0f, col, (float)LY(spr, 10.0f), 1.0f, 1.0f, (float)g_race_ruler_last_value); }
        } else {
            g_race_ruler_last_value = 0;
        }
        {
        one4 = 1;
        if (*(s32 *)(vars + 0x278) != 0)
            fa = (float)*(s32 *)(vars + 0x278) / (float)*(s32 *)(vars + 0x650);
        else
            fa = (float)*(s32 *)(vars + 0x338) * 0.004166667f;
        if (fa > 1.0f) fa = 1.0f;
        if (fa < 0.0f) fa = 0.0f;
        vec_f0.i[0] = 0x603F00B2;
        vec_f0.i[1] = 0x603F00B2;
        vec_f0.i[2] = 0x603F00B2;
        vec_f0.i[3] = 0x603F00B2;
        gfx_draw_screen_rectangle(0x1A, hud_y3((float)(0x62 - (int)(fa * 74.0f))), 0x26, hud_y3(98.0f), 0xFFFFF0,
                      &vec_f0);
        }
        { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x3F); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x60442D00, (float)label_y(spr, 10.0f, g_race_hud_layout_scale, 0.5f, 1), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x40); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)label_y(spr, 10.0f, g_race_hud_layout_scale, 0.5f, 1), 1.0f, 1.0f, 0.0f); }
        { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x41); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (g_current_map_index == 4)
            { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x42); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        else
            { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x30); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x55F0C070, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        if (g_current_map_index == 4 && (g_race_challenge_table[g_current_race_index].flags & 4))
            { void *spr = (void *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x43); gfx_draw_scaled_object_two_axes(spr, 498.0f, 0x60FFDE8D, (float)LY(spr, 10.0f), 1.0f, 1.0f, 0.0f); }
        n20 = *(s32 *)(vars + 0x320);
        if ((u32)(n20 - 1) >= 0x14)
            n20 = 0x14;
        {
            int y;
            int c;
            int k;
            mcol = n20 >= 0xA ? 0x11D : 0x123;
            k = g_race_rank_string_ids[n20 - 1]; /* FAKEMATCH: index precomputed outside the group */
            /* FAKEMATCH: call inside the rank-row group so the 24.0 li.s precedes the s copy (0xAF8); label_y4 with n20 active keeps n20 (23/250 = 0.368..0.375 window) above s and below the s1 allocno */
            do { s = GetLocalizedString(k); y = label_y4((void *)n20, 24.0f, g_race_hud_layout_scale, 0.5f, n20); } while (0);
            c = g_race_ruler_quad_b[n20 < 4 ? n20 - 1 : 3];
            text_draw_medium(mcol, y, c, s, -1);
        }
        {
            int r = sprintf(buf, g_str_lap_counter_format, g_current_lap + 1, 3);
            int y = label_y3((void *)r, 71.0f, g_race_hud_layout_scale, 0.5f, 1);
            int len = func_001157AC(buf);
            text_draw_centered_medium(0x1D5, y, 0x60F0F0F0, buf, len);
        }
        set_identity_matrix(m);
        matrix_from_basis_rows(m, &g_route_frame_delta);
        AppendScreenRectPacket(0x157, HC(36.0f), 0x1AB, HC(37.0f), 0x25F0C070, 0);
        AppendScreenRectPacket(0x151, HC(28.0f), 0x1AB, HC(29.0f), 0x25F0C070, 0);
        AppendScreenRectPacket(0x160, HC(45.0f), 0x1AB, HC(46.0f), 0x25F0C070, 0);
        one3 = 1; /* FAKEMATCH: before i = 0 so one3 is born before the &vec_f0 copy dies */
        i = 0;
        FastVecScale(&vec_d0, controller->rot_rows, *(float *)(vars + 0x30C) + *(float *)(vars + 0x27C));
        hp = ((u8 *)controller->position);
        transform_vector(&vec_e0, &vec_d0, m);
        arr = vars + 0x1E4;
        fd = FastVecDot(&vec_e0, &g_route_frame_delta);
        pa = vars + 0x494;
        pb = vars + 0x498;
        FastVecScale(&vec_d0, &g_route_frame_delta, fd);
        add_vectors(&vec_f0, &vec_e0, &vec_d0);
        ApproachValue(&g_race_ruler_scroll_offset, vec_e0.f[0] * -1.25f, 0.050000004f);
        psy = (s32 *)&tmp; /* FAKEMATCH: dead store, overwritten next: its &tmp, the first, gives tmp its frame slot (0xF0) ahead of sy and sy2 */
        psy = &sy; /* FAKEMATCH: set-once &sy, see decl */
        psy2 = &sy2; /* FAKEMATCH: set-once &sy2, see decl */
        m2 = &m[2]; /* FAKEMATCH: set-once &m[2], see decl */
        for (; i < 9; i++) {
            fz = 0.0f; /* FAKEMATCH: set-once zero, hoisted first (retail preheader order) */
            rh = 0.5f; /* FAKEMATCH: per-iteration ruler half, hoisted by loop.c; reload_cse makes it retail's mov.s f23,f20 (gcse would otherwise copy-propagate the 0.5 register into the ruler) */
            sy = (int)(g_race_ruler_slots[i].y + g_race_ruler_scroll_offset);
            if (sy < 0x164 && g_race_ruler_scroll_offset < fz /* FAKEMATCH: fz */) {
                if (i == 0)
                    g_race_ruler_slots[0].y = g_race_ruler_slots[8].y + 8.0f;
                else
                    g_race_ruler_slots[i].y = g_race_ruler_slots[i - 1].y + 8.0f;
            } else if (sy >= 0x1A4 && g_race_ruler_scroll_offset > 0.0f) {
                if (i == 8)
                    g_race_ruler_slots[8].y = g_race_ruler_slots[0].y - 8.0f;
                else
                    g_race_ruler_slots[i].y = g_race_ruler_slots[i + 1].y - 8.0f;
            }
            g_race_ruler_slots[i].y = g_race_ruler_slots[i].y + g_race_ruler_scroll_offset;
            sy = (int)g_race_ruler_slots[i].y;
            if (sy < 0x173)
                fr = ((float)sy - 355.0f) * 0.06666667f;
            else if (sy >= 0x195)
                fr = (420.0f - (float)sy) * 0.06666667f;
            else
                fr = 1.0f;
            if (fr > 1.0f) fr = 1.0f;
            if (fr < 0.0f) fr = 0.0f;
            mcol = FastTweenColor(0x10F0C070, 0x25F0C070, fr);
            {
                /* FAKEMATCH: set-once copy: sy is read after the top row */
                int y1 = hud_coord_a(21.0f, g_race_hud_layout_scale, rh, one3);
                AppendScreenRectPacket(sy, y1, sy + 1, hud_coord_a(55.0f, g_race_hud_layout_scale, rh, one3), mcol, 0);
            }
        }
        FastVecSub(&vec_e0, hp, g_route_frame_origin);
        transform_vector(&vec_d0, &vec_e0, m);
        fa = vec_d0.f[1] * 0.2f;
        if (fa > 1.0f)
            fa = 1.0f;
        if (fa < -1.0f)
            fa = -1.0f;
        sy3 = (int)(fa * 13.0f) + 0x24;
        obj = (u8 *)(u32)image_table_find((void *)(u32)(g_popup_resource_table + 0x8710), 0x3E);
        f21 = fast_arc_tan(g_route_frame_delta, D_L04_001B31A0_view[1]);
        j = 0;
        none = -1; /* FAKEMATCH: set-once -1 after j = 0 puts j's daddu fp before the hoisted -1 (0x1070/0x1090) */
        one2 = 1;
        half = 0.5f;
        tenth = 0.1f;
        do {
            ne = *(s32 *)((int)arr + (j << 2));
            if (ne != none) {
                e = g_moby_l04_pool + (ne << 8);
                o = e->pvars;
                if (e->state == 2 || controller->command == one2 || controller->command == 3) {
                    FastVecSub(&vec_e0, e->position, g_route_frame_origin);
                    transform_vector(&vec_d0, &vec_e0, m);
                    sy = (int)(vec_d0.f[0] + vec_d0.f[0]) + 0x183;
                    vy = (int)(vec_d0.f[1] * 4.0f);
                    sy2 = vy + 0x24;
                    if ((u32)(vy + 0xD) < 0x1B && sy < 0x1A5 && sy >= 0x168) {
                        if (sy < 0x173)
                            fm = ((float)sy - 360.0f) * tenth;
                        else if (sy >= 0x19A)
                            fm = (420.0f - (float)sy) * tenth;
                        else
                            fm = 1.0f;
                        if (fm == 1.0f) {
                            if (sy2 < 0x1D)
                                fm = ((float)sy2 - 23.0f) * 0.2f;
                            else if (sy2 >= 0x2C)
                                fm = (49.0f - (float)sy2) * 0.2f;
                        }
                        mcol = FastTweenColor(0x100040E4, 0x600040E4, fm);
                        {
                        float t = fast_subtract_rotations(f21, e->rot[2]);
                        float cur = OM(o)->m1D4; /* FAKEMATCH: set-once copy: the heading is read before tmp is stored */

                        tmp = t;
                        if (cur == -1.0f)
                            OM(o)->m1D4 = t;
                        else
                            math_approach_target_with_direction_mode(o + 0x1D4, t, 0.002327106f, 0.002327106f, 4.712389f,
                                          o + 0x1E0, 0);
                        }
                        v = OM(o)->m1CC;
                        if (v == none) {
                            OM(o)->m1CC = sy;
                        } else {
                            tmp = (float)v;
                            math_step_value_toward_target(&tmp, o + 0x1D8, (float)sy, 0.1388889f, 0.1388889f,
                                          5.8333335f);
                            OM(o)->m1CC = (int)tmp;
                        }
                        v = OM(o)->m1D0;
                        if (v == none) {
                            OM(o)->m1D0 = sy2;
                        } else {
                            tmp = (float)v;
                            math_step_value_toward_target(&tmp, o + 0x1DC, (float)sy2, 0.1388889f, 0.1388889f,
                                          5.8333335f);
                            OM(o)->m1D0 = (int)tmp;
                        }
                        vec_d0.f[1] = OM(o)->m1D4;
                        vec_d0.f[0] = 0.0f;
                        vec_d0.f[2] = 0.0f;
                        euler_to_matrix(v90, &vec_d0);
                        FastVecScale(v90, v90, *(float *)(obj + 0xC));
                        FastVecScale(&v90[2], &v90[2], *(float *)(obj + 0xC));
                        DrawNativeQuads(obj, (float)OM(o)->m1CC, (float)label_y(o, (float)OM(o)->m1D0, g_race_hud_layout_scale, half, one2),
                                      mcol, 0.0f, v90);
                    } else {
                        OM(o)->m1D0 = none;
                        OM(o)->m1D4 = -1.0f;
                        OM(o)->m1CC = none;
                        OM(o)->m1E0 = 0;
                        OM(o)->m1D8 = 0;
                        OM(o)->m1DC = 0;
                    }
                    GetAnimationPathPoint(psy, psy2, *(s32 *)(o + 0x120), *(s32 *)(o + 0x124), o + 0x1C4, o + 0x1C8,
                                      vars);
                    AppendScreenRectPacket(sy - 2, hud_coord_a((float)(sy2 - 1), g_race_hud_layout_scale, half, one2), sy + 2, hud_coord_a((float)(sy2 + 3), g_race_hud_layout_scale, half, one2),
                                  0x600040E4, 0);
                }
            }
            j++;
        } while (j < 0x15);
        fa = fast_subtract_rotations(f21, controller->rot[2]);
        if (*(float *)(vars + 0x4A4) == -1.0f)
            *(float *)(vars + 0x4A4) = fa;
        else
            math_approach_target_with_direction_mode(vars + 0x4A4, fa, 0.002327106f, 0.002327106f, 4.712389f, vars + 0x4B0, 0);
        *(s32 *)(vars + 0x49C) = 0x183;
        v3 = *(s32 *)(vars + 0x4A0);
        if (v3 == -1) {
            *(s32 *)(vars + 0x4A0) = sy3;
        } else {
            tmp = (float)v3;
            math_step_value_toward_target(&tmp, vars + 0x4AC, (float)sy3, 0.1388889f, 0.1388889f, 5.8333335f);
            *(s32 *)(vars + 0x4A0) = (int)tmp;
        }
        vec_d0.f[1] = *(float *)(vars + 0x4A4);
        vec_d0.f[0] = 0.0f;
        vec_d0.f[2] = 0.0f;
        euler_to_matrix(m, &vec_d0);
        FastVecScale(m, m, *(float *)(obj + 0xC));
        FastVecScale(m2, m2, *(float *)(obj + 0xC));
        DrawNativeQuads(obj, (float)*(s32 *)(vars + 0x49C), (float)label_y(obj, (float)*(s32 *)(vars + 0x4A0), g_race_hud_layout_scale, 0.5f, 1), 0x8000A6E4, 0.0f, m);
        GetAnimationPathPoint(psy, psy2, *(s32 *)(vars + 0x314), *(s32 *)(vars + 0x318), pa, pb, vars);
        AppendScreenRectPacket(sy, HC((float)sy2), sy + 4, HC((float)(sy2 + 4)), 0x8000A6E4, 0);
        VU1_addGSregister(0x47, 0x5360B);
        if (controller->state != 3) {
            fe = *(float *)(vars + 0x28C) * 0.008726647f;
            { float q = FastSin(fe) / FastCos(fe); u8 *cam = g_water_camera; *(float *)(cam + 0xB0) = q; }
            UpdateViewContext();
        }
    }
    return 1;
}
