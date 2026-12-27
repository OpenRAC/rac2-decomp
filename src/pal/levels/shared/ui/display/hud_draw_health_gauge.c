/* hud_draw_health_gauge_pal, the PAL copy of hud_draw_health_gauge: the same C, where the message ids
 * 0x2F55-0x2F59 become 0xE7A-0xE7E, the hit timer's length is scaled to 50 Hz, the counter is set
 * just before its loop, and the 1/60 frame step becomes 1/50. */
#include "common.h"
#include "enums/text_id_pal.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/text.h"
#include "game/math.h"
#include "game/ui.h"

typedef struct {
    float position[4];
    u8 pad10[0x5C - 0x10];
    float speed;
    u8 pad60[4];
    int texture;
    float limit;
    int active;
    u8 pad70[0x78 - 0x70];
    float shake;
    u8 pad7C[0x88 - 0x7C];
    s16 hit_timer;
    u8 hit_count;
    u8 pad8B;
    s16 extra;
    s16 message;
    u8 pad90[0xA4 - 0x90];
    float shown;
    int segments;
} Hud;
extern u8 g_gauge_alpha_base __attribute__((sda)), g_gauge_alpha_flag_a __attribute__((sda)), g_gauge_alpha_flag_b __attribute__((sda));
extern u8 g_gauge_alpha_flag_c __attribute__((sda)), g_gauge_alpha_high __attribute__((sda)), g_gauge_test_base __attribute__((sda));
extern u8 g_gauge_test_flag_a __attribute__((sda)), g_gauge_test_flag_b __attribute__((sda)), g_gauge_test_flag_c __attribute__((sda));
extern u8 g_gauge_test_flag_d __attribute__((sda)), g_gauge_test_flag_e __attribute__((sda)), g_gauge_test_flag_f __attribute__((sda));
extern u8 g_gauge_prim_flag __attribute__((sda));
extern int g_current_map_index, g_screen_height;
extern int g_gauge_quad_color __attribute__((sda)), g_gauge_tex_base_a __attribute__((sda)), g_gauge_tex_base_b __attribute__((sda));
extern int g_gauge_tex_base_c __attribute__((sda)), g_gauge_tex_base_d __attribute__((sda)), g_gauge_tex_base_e __attribute__((sda));
extern int g_gauge_tex_base_f __attribute__((sda)), g_gauge_tex_base_g __attribute__((sda)), g_gauge_tex_base_h __attribute__((sda));
extern int g_gauge_tex_base_i __attribute__((sda));
extern int g_gauge_message_duration __attribute__((sda)), g_hover_frame_limit __attribute__((sda));
extern int g_level_frame_count_l08;
extern int g_gauge_color_table[] MACRO_ADDR;
extern float g_hover_cruise_speed __attribute__((sda)), g_gauge_distance_scale __attribute__((sda)), g_gauge_angle_offset_deg __attribute__((sda));
extern float g_gauge_rate_scale __attribute__((sda)), g_gauge_angle_base_deg __attribute__((sda)), g_gauge_screen_x_l08 __attribute__((sda));
extern float g_gauge_base_offset __attribute__((sda)), g_gauge_screen_y __attribute__((sda)), g_hud_bar_threshold_l08 __attribute__((sda));
/* Palette pointer storage, accessed through its word-pointer view as in RAC1 HUDs. */
extern unsigned char g_color_row_ptr[4] __attribute__((sda));
extern unsigned g_hud_gauge_values[];
extern char g_str_gauge_limit_format[];
extern int sprintf(char *, const char *, ...);
extern double __extendsfdf2(float);

static __inline__ unsigned long PackGaugeFlag(unsigned long flags, unsigned char value, int shift)
{
    return flags | ((unsigned long)value << shift);
}

/* Draws the status gauge and updates its swizzled palette. */
void hud_draw_health_gauge_pal(Moby *moby)
{
    char text[16];
    Hud *state = moby->pvars;
    unsigned long test, alpha;
    unsigned long tex;
    float delta, angle;
    int fade;
    int level, low, high, i;
    test = g_gauge_test_base;
    test = PackGaugeFlag(test, g_gauge_test_flag_a, 1);
    test = PackGaugeFlag(test, g_gauge_test_flag_b, 4);
    test = PackGaugeFlag(test, g_gauge_test_flag_c, 12);
    test = PackGaugeFlag(test, g_gauge_test_flag_d, 14);
    test = PackGaugeFlag(test, g_gauge_test_flag_e, 15);
    alpha = g_gauge_alpha_base;
    alpha = PackGaugeFlag(alpha, g_gauge_alpha_flag_a, 2);
    test = PackGaugeFlag(test, g_gauge_test_flag_f, 16);
    alpha = PackGaugeFlag(alpha, g_gauge_alpha_flag_b, 4);
    alpha = PackGaugeFlag(alpha, g_gauge_alpha_flag_c, 6);
    gfx_append_vectors_to_packet(2, 0x47, test | ((unsigned long)g_gauge_prim_flag << 17),
        0x42, alpha | ((unsigned long)g_gauge_alpha_high << 32));
    FastDecTimer(&state->message);
    if (g_current_map_index == LEVEL_TABORA) {
        if (state->message != 0) {
            float progress, scale, alpha;
            char *msg;
            progress = IntToFloat(g_gauge_message_duration - state->message);
            progress /= IntToFloat(g_gauge_message_duration);
            scale = math_ease_out_quad(progress) * 2.0f + 0.5f;
            alpha = IntegerPower(3, 1.0f - progress) * 127.0f;
            fade = FloatToInt(alpha * 0.5f) << 24;
            msg = GetLocalizedString(TEXT_GOT_RARITANIUM_2F59);
            DrawCenteredScaledText(0x100, 0x20, fade | 0x80, msg, 0x11, scale * 0.96f);
            fade = FloatToInt(alpha * 0.75f) << 24;
            DrawCenteredScaledText(0x100, 0x20, fade | 0x60, msg, 0x11, scale * 0.98f);
            fade = FloatToInt(alpha) << 24;
            DrawCenteredScaledText(0x100, 0x20, fade | 0x40, msg, 0x11, scale);
        } else if (state->active != 0) {
            if (state->limit > g_hud_bar_threshold_l08) {
                text_draw_centered_medium(0x100, 0x18, 0x80008000, GetLocalizedString(TEXT_RARITANIUM_AT), 10);
                sprintf(text, g_str_gauge_limit_format, __extendsfdf2(state->limit));
                text_draw_centered_large(0x100, 0x28, 0x80008000, text, 3);
                text_draw_centered_medium(0x100, 0x38, 0x80008000, GetLocalizedString(TEXT_METERS), 6);
            } else if (g_pad_state.held & PAD_L1) {
                DrawCenteredScaledText(0x100, 0x20, 0x80802020, (u8 *)GetLocalizedString(TEXT_RETRIEVING), 13, 1.4f);
            } else {
                float pulse = FastSin(math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l08) * 0.1f)) * 0.1f + 1.2f;
                DrawCenteredScaledText(0x100, 0x20, 0x80202080, (u8 *)GetLocalizedString(TEXT_TO_DRILL), 0x11, pulse);
            }
        }
        if (state->hit_count != 0) {
            int *colors = g_gauge_color_table;
            int offset = 0x40;
            int i;
            float size, x, y;
            int color;
            float progress, slide_x, jitter_x, jitter_y, angle_x, angle_y;
            progress = IntToFloat(state->hit_timer);
            progress /= IntToFloat(PAL_FRAMES(g_hover_frame_limit));
            size = math_square(progress) * 32.0f;
            slide_x = g_gauge_base_offset * math_ease_out_quad(progress);
            fade = FloatToInt(progress * 128.0f) << 24;
            y = 16.0f - size * 0.5f;
            x = slide_x - size * 0.5f;
            angle_x = math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l08) * 0.025f);
            angle_y = math_wrap_angle_to_pi(IntToFloat(g_level_frame_count_l08) * PER_SEC(2));
            jitter_x = FastSin(angle_x) * 2.0f * state->shake;
            jitter_y = FastCos(angle_y) * 2.0f * state->shake;
            tex = GetEffectTextureDescriptor(g_gauge_tex_base_d + state->texture);
            color = fade | 0x808080;
            AppendSubpixelTexturedScreenQuad(x + jitter_x, g_gauge_screen_y + jitter_y + (1.0f - state->shake) * 4.0f + y, size, size, 0, 0, 0x20, 0x20, color, tex);
            tex = GetEffectTextureDescriptor(g_gauge_tex_base_f + state->texture);
            AppendSubpixelTexturedScreenQuad(x, g_gauge_screen_y + 32.0f, size, 32.0f, 0, 0, 0x20, 0x20, color, tex);
            tex = GetEffectTextureDescriptor(g_gauge_tex_base_g + state->texture);
            i = 6;
            do {
                float z = IntToFloat(offset);
                i--;
                offset += 0x20;
                AppendSubpixelTexturedScreenQuad(x, g_gauge_screen_y + z, size, 32.0f, 0, 0, 0x20, 0x20, *colors | fade, tex);
                colors++;
            } while (i >= 0);
            if (state->hit_count < 3) {
                tex = GetEffectTextureDescriptor(g_gauge_tex_base_e + state->texture);
                AppendSubpixelTexturedScreenQuad(x, g_gauge_screen_y + (float)state->extra + 32.0f + y, size, size, 0, 0, 0x20, 0x20, fade | 0x808080, tex);
            }
        }
    }
    tex = GetEffectTextureDescriptor(g_gauge_tex_base_a + state->texture);
    DrawTexturedQuad(FloatToInt(g_gauge_screen_x_l08), g_screen_height - 0x50, 0x40, 0x40, 0, 0, 0x40, 0x40, g_gauge_quad_color, tex);
    tex = GetEffectTextureDescriptor(g_gauge_tex_base_b + state->texture);
    DrawTexturedQuad(FloatToInt(g_gauge_screen_x_l08) + 0x40, g_screen_height - 0x50, 0x40, 0x40, 0, 0, 0x40, 0x40, g_gauge_quad_color, tex);
    tex = GetEffectTextureDescriptor(g_gauge_tex_base_c + state->texture);
    {
        float distance = g_gauge_distance_scale * (FastVecLength(state) * DEG(1));
        float frame = g_hover_cruise_speed * PAL_SPEED(PER_SEC(1));
        angle = FastAddRotations(distance / frame, g_gauge_angle_offset_deg * DEG(1));
    }
    AppendRotatedSpriteQuad(g_gauge_screen_x_l08 + 32.0f, (float)(g_screen_height - 0x30), 32.0f, 32.0f, angle, 0x20, 0x20, tex, 0xFFFFF3, 0x60808080, 0, 0, 0.5f, 0.35f);
    {
        float rate = math_fabs(state->speed) * DEG(1);
        float scaled = g_gauge_rate_scale * rate;
        angle = FastAddRotations(g_gauge_angle_base_deg * DEG(1), scaled);
    }
    AppendRotatedSpriteQuad(g_gauge_screen_x_l08 + 64.0f + 32.0f, (float)(g_screen_height - 0x30), 32.0f, 32.0f, angle, 0x20, 0x20, tex, 0xFFFFF3, 0x60808080, 0, 0, 0.5f, 0.35f);
    delta = g_hero.ship_hp - state->shown;
    delta *= 0.2f;
    {
        float magnitude = math_fabs(delta);
        if (magnitude > 1.0f)
            delta /= magnitude;
    }
    state->shown += delta;
    level = FloatToInt(state->shown * 251.0f / g_hero.ship_hp_max) + 2;
    if (level > 0xFD)
        level = 0xFD;
    if (level < 2)
        level = 2;
    low = state->segments <= level ? state->segments : level;
    high = state->segments < level ? level : state->segments;
    for (i = low; i <= high; i++) {
        int index = (i & 0xE7) | ((i & 0x10) >> 1) | ((i & 8) << 1);
        if (i < level) {
            (*(unsigned **)&g_color_row_ptr)[index] = g_hud_gauge_values[index];
        } else {
            (*(unsigned **)&g_color_row_ptr)[index] = 0x80000000;
        }
    }
    tex = GetEffectTextureDescriptor(state->texture + g_gauge_tex_base_h);
    DrawTexturedQuad(0x170, g_screen_height - 0x90, 0x80, 0x80, 0, 0, 0x80, 0x80, 0x70808080, tex);
    tex = GetEffectTextureDescriptor(state->texture + g_gauge_tex_base_i);
    DrawTexturedQuad(0x170, g_screen_height - 0x90, 0x80, 0x80, 0, 0, 0x80, 0x80, 0x70808080, tex);
    state->segments = level;
    if (g_hero.ship_hp < g_hero.ship_hp_max * 0.1f) {
        if ((g_level_frame_count_l08 / 90) & 1)
            text_draw_centered_medium(0x100, 0x172, 0x80000080, GetLocalizedString(TEXT_WARNING_SHIP_NEEDS_REPAIR), 100);
    }
    gfx_append_vectors_to_packet(2, 0x47, 0x5340B, 0x42, 0x8000000044ULL);
}
