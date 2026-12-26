#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawMuseumStatusGaugeVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 pad_68[0x2C];
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ s32 unk_98;
} DrawMuseumStatusGaugeVars;

extern unsigned char g_gauge_mode_base __attribute__((sda));
extern unsigned char g_gauge_mode_flag_a __attribute__((sda));
extern unsigned char g_gauge_mode_flag_b __attribute__((sda));
extern unsigned char g_gauge_mode_flag_c __attribute__((sda));
extern unsigned char g_gauge_mode_high_byte __attribute__((sda));
extern unsigned char g_gauge_flags_base __attribute__((sda));
extern unsigned char g_gauge_flag_a __attribute__((sda));
extern unsigned char g_gauge_flag_b __attribute__((sda));
extern unsigned char g_gauge_flag_c __attribute__((sda));
extern unsigned char g_gauge_flag_d __attribute__((sda));
extern unsigned char g_gauge_flag_e __attribute__((sda));
extern unsigned char g_gauge_flag_f __attribute__((sda));
extern unsigned char g_gauge_flags_high_bits __attribute__((sda));
extern int g_effect_texture_size_arg __attribute__((sda));
extern int g_effect_texture_base_a __attribute__((sda));
extern int g_effect_texture_base_b __attribute__((sda));
extern int g_effect_texture_base_c __attribute__((sda));
extern int g_effect_texture_offset __attribute__((sda));
extern int g_effect_texture_offset_alt __attribute__((sda));
extern float g_gauge_angle_scale __attribute__((sda));
extern float g_gauge_angle_rate __attribute__((sda));
extern float g_gauge_delta_scale __attribute__((sda));
extern float g_gauge_angle_offset_scale __attribute__((sda));
extern float g_gauge_l30_screen_x __attribute__((sda));
extern float g_vehicle_turn_speed __attribute__((sda));
extern unsigned char g_gauge_palette_ptr[4] __attribute__((sda));
extern int g_low_health_blink_timer __attribute__((sda));
extern int g_screen_height;
extern unsigned g_palette_copy[];
extern void gfx_append_vectors_to_packet(int, int, unsigned long, int, unsigned long);
extern unsigned long tex_get_effect_descriptor_us2(int);
extern int FloatToInt(float);
extern float FastVecLength(void *), math_fabs(float), FastAddRotations(float, float);
extern void DrawTexturedQuad(int, int, int, int, int, int, int, int, unsigned long, unsigned long);
extern void AppendRotatedSpriteQuad(float, float, float, float, float,
                              int, int, unsigned long, int, int, int, int, float, float);
extern char *GetLocalizedString(int);
extern int text_draw_centered_medium(int, int, unsigned long, int, int);
static __inline__ unsigned long PackGaugeFlag(unsigned long flags,
                                              unsigned char value, int shift)
{
    return flags | ((unsigned long)value << shift);
}

/* Draws the museum status gauge and updates its swizzled palette. */
void DrawMuseumStatusGauge_us2(Moby *obj) {
    DrawMuseumStatusGaugeVars *s = obj->pvars;
    unsigned long tex;
    float scale = 0.017453294f, delta, absdelta, angle;
    int n, lo, hi, i, j;

    unsigned long flags, mode;
    flags = g_gauge_flags_base;
    flags = PackGaugeFlag(flags, g_gauge_flag_a, 1);
    flags = PackGaugeFlag(flags, g_gauge_flag_b, 4);
    flags = PackGaugeFlag(flags, g_gauge_flag_c, 12);
    flags = PackGaugeFlag(flags, g_gauge_flag_d, 14);
    flags = PackGaugeFlag(flags, g_gauge_flag_e, 15);
    mode = g_gauge_mode_base;
    mode = PackGaugeFlag(mode, g_gauge_mode_flag_a, 2);
    flags = PackGaugeFlag(flags, g_gauge_flag_f, 16);
    mode = PackGaugeFlag(mode, g_gauge_mode_flag_b, 4);
    mode = PackGaugeFlag(mode, g_gauge_mode_flag_c, 6);
    gfx_append_vectors_to_packet(2, 0x47, flags | ((unsigned long)g_gauge_flags_high_bits << 17),
            0x42, mode | ((unsigned long)g_gauge_mode_high_byte << 32));
    tex = tex_get_effect_descriptor_us2(g_effect_texture_base_a + s->unk_64);
    DrawTexturedQuad(FloatToInt(g_gauge_l30_screen_x), g_screen_height - 80,
           64, 64, 0, 0, 64, 64, g_effect_texture_size_arg, tex);
    tex = tex_get_effect_descriptor_us2(g_effect_texture_base_b + s->unk_64);
    DrawTexturedQuad(FloatToInt(g_gauge_l30_screen_x) + 64, g_screen_height - 80,
           64, 64, 0, 0, 64, 64, g_effect_texture_size_arg, tex);
    tex = tex_get_effect_descriptor_us2(g_effect_texture_base_c + s->unk_64);
    angle = g_gauge_angle_scale * (FastVecLength(s) * scale);
    angle /= g_vehicle_turn_speed * 0.016666668f;
    angle = FastAddRotations(angle, g_gauge_angle_rate * scale);
    AppendRotatedSpriteQuad(g_gauge_l30_screen_x + 32.0f, (float)(g_screen_height - 48),
           32.0f, 32.0f, angle, 32, 32, tex, 0xFFFFF3, 0x60808080, 0, 0, 0.5f, 0.35f);
    absdelta = g_gauge_delta_scale * (math_fabs(s->unk_5C) * scale);
    angle = FastAddRotations(g_gauge_angle_offset_scale * scale, absdelta);
    AppendRotatedSpriteQuad(g_gauge_l30_screen_x + 64.0f + 32.0f, (float)(g_screen_height - 48),
           32.0f, 32.0f, angle, 32, 32, tex, 0xFFFFF3, 0x60808080, 0, 0, 0.5f, 0.35f);
    delta = g_hero.ship_hp - s->unk_94;
    delta *= 0.2f;
    absdelta = math_fabs(delta);
    if (absdelta > 1.0f) {
        delta /= absdelta;
    }
    s->unk_94 += delta;
    n = FloatToInt(s->unk_94 * 251.0f / g_hero.ship_hp_max) + 2;
    if (n > 253) {
        n = 253;
    }
    if (n < 2) {
        n = 2;
    }
    lo = s->unk_98 <= n ? s->unk_98 : n;
    hi = s->unk_98 < n ? n : s->unk_98;
    for (i = lo; i <= hi; i++) {
        j = (i & 0xE7) | ((i & 16) >> 1) | ((i & 8) << 1);
        if (i < n) {
            (*(unsigned **)&g_gauge_palette_ptr)[j] = g_palette_copy[j];
        } else {
            (*(unsigned **)&g_gauge_palette_ptr)[j] = 0x80000000;
        }
    }
    tex = tex_get_effect_descriptor_us2(s->unk_64 + g_effect_texture_offset);
    DrawTexturedQuad(368, g_screen_height - 144, 128, 128, 0, 0, 128, 128, 0x70808080, tex);
    tex = tex_get_effect_descriptor_us2(s->unk_64 + g_effect_texture_offset_alt);
    DrawTexturedQuad(368, g_screen_height - 144, 128, 128, 0, 0, 128, 128, 0x70808080, tex);
    s->unk_98 = n;
    if (g_hero.ship_hp < g_hero.ship_hp_max * 0.1f && ((g_low_health_blink_timer / 90) & 1)) {
        text_draw_centered_medium(256, 370, 0x80000080, GetLocalizedString(0x31D5), 100);
    }
    gfx_append_vectors_to_packet(2, 0x47, 0x5340B, 0x42, 0x8000000044UL);
}
