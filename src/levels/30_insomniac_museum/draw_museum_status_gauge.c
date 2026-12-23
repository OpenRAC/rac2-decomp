#include "common.h"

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
/* Palette pointer storage, accessed through its word-pointer view as in RAC1 HUDs. */
extern unsigned char g_gauge_palette_ptr[4] __attribute__((sda));
extern int g_low_health_blink_timer __attribute__((sda));

typedef struct {
    char pad[0x183C];
    float current;
    float maximum;
} GaugeState;

extern GaugeState g_hero_state;
extern int g_screen_height;
extern unsigned g_palette_copy[];
extern void gfx_append_vectors_to_packet(int, int, unsigned long, int, unsigned long);
extern unsigned long GetEffectTextureDescriptor(int);
extern int FloatToInt(float);
extern float FastVecLength(void *), math_fabs(float), FastAddRotations(float, float);
extern void DrawTexturedQuad(int, int, int, int, int, int, int, int, unsigned long, unsigned long);
/* The EE assigns integer and float arguments to independent register banks. */
extern void AppendRotatedSpriteQuad(float, float, float, float, float,
                              int, int, unsigned long, int, int, int, int, float, float);
extern char *GetLocalizedString(int);
extern int text_draw_centered_medium(int, int, unsigned long, int, int);

/* Returns flags with value ORed in at the given bit position; used to assemble graphics register
   values from separate bytes. */
static __inline__ unsigned long PackGaugeFlag(unsigned long bits,
                                              unsigned char value, int bit_position)
{
    return bits | ((unsigned long)value << bit_position);
}

/* Draws the museum hover vehicle's gauge: the dial art, two needles, and a health arc whose
   palette entries are lit up to the eased health value, plus a warning message that blinks below
   10% health. */
void DrawMuseumStatusGauge(char *vehicle) {
    char *vars = *(char **)(vehicle + 0x68);
    unsigned long tex;
    float deg_to_rad = 0.017453294f, health_step, magnitude, angle;
    int fill, first_changed, last_changed, i, palette_slot;

    unsigned long test_reg, alpha_reg;
    test_reg = g_gauge_flags_base;
    test_reg = PackGaugeFlag(test_reg, g_gauge_flag_a, 1);
    test_reg = PackGaugeFlag(test_reg, g_gauge_flag_b, 4);
    test_reg = PackGaugeFlag(test_reg, g_gauge_flag_c, 12);
    test_reg = PackGaugeFlag(test_reg, g_gauge_flag_d, 14);
    test_reg = PackGaugeFlag(test_reg, g_gauge_flag_e, 15);
    alpha_reg = g_gauge_mode_base;
    alpha_reg = PackGaugeFlag(alpha_reg, g_gauge_mode_flag_a, 2);
    test_reg = PackGaugeFlag(test_reg, g_gauge_flag_f, 16);
    alpha_reg = PackGaugeFlag(alpha_reg, g_gauge_mode_flag_b, 4);
    alpha_reg = PackGaugeFlag(alpha_reg, g_gauge_mode_flag_c, 6);
    gfx_append_vectors_to_packet(2, 0x47, test_reg | ((unsigned long)g_gauge_flags_high_bits << 17),
            0x42, alpha_reg | ((unsigned long)g_gauge_mode_high_byte << 32));
    tex = GetEffectTextureDescriptor(g_effect_texture_base_a + *(int *)(vars + 0x64));
    DrawTexturedQuad(FloatToInt(g_gauge_l30_screen_x), g_screen_height - 80,
           64, 64, 0, 0, 64, 64, g_effect_texture_size_arg, tex);
    tex = GetEffectTextureDescriptor(g_effect_texture_base_b + *(int *)(vars + 0x64));
    DrawTexturedQuad(FloatToInt(g_gauge_l30_screen_x) + 64, g_screen_height - 80,
           64, 64, 0, 0, 64, 64, g_effect_texture_size_arg, tex);
    tex = GetEffectTextureDescriptor(g_effect_texture_base_c + *(int *)(vars + 0x64));
    angle = g_gauge_angle_scale * (FastVecLength(vars) * deg_to_rad);
    angle /= g_vehicle_turn_speed * 0.016666668f;
    angle = FastAddRotations(angle, g_gauge_angle_rate * deg_to_rad);
    AppendRotatedSpriteQuad(g_gauge_l30_screen_x + 32.0f, (float)(g_screen_height - 48),
           32.0f, 32.0f, angle, 32, 32, tex, 0xFFFFF3, 0x60808080, 0, 0, 0.5f, 0.35f);
    magnitude = g_gauge_delta_scale * (math_fabs(*(float *)(vars + 0x5C)) * deg_to_rad);
    angle = FastAddRotations(g_gauge_angle_offset_scale * deg_to_rad, magnitude);
    AppendRotatedSpriteQuad(g_gauge_l30_screen_x + 64.0f + 32.0f, (float)(g_screen_height - 48),
           32.0f, 32.0f, angle, 32, 32, tex, 0xFFFFF3, 0x60808080, 0, 0, 0.5f, 0.35f);
    health_step = g_hero_state.current - *(float *)(vars + 0x94);
    health_step *= 0.2f;
    magnitude = math_fabs(health_step);
    if (magnitude > 1.0f) {
        health_step /= magnitude;
    }
    *(float *)(vars + 0x94) += health_step;
    fill = FloatToInt(*(float *)(vars + 0x94) * 251.0f / g_hero_state.maximum) + 2;
    if (fill > 253) {
        fill = 253;
    }
    if (fill < 2) {
        fill = 2;
    }
    first_changed = *(int *)(vars + 0x98) <= fill ? *(int *)(vars + 0x98) : fill;
    last_changed = *(int *)(vars + 0x98) < fill ? fill : *(int *)(vars + 0x98);
    for (i = first_changed; i <= last_changed; i++) {
        /* Swaps bits 3 and 4 of the index to match the order the palette is stored in. */
        palette_slot = (i & 0xE7) | ((i & 16) >> 1) | ((i & 8) << 1);
        if (i < fill) {
            (*(unsigned **)&g_gauge_palette_ptr)[palette_slot] = g_palette_copy[palette_slot];
        } else {
            (*(unsigned **)&g_gauge_palette_ptr)[palette_slot] = 0x80000000;
        }
    }
    tex = GetEffectTextureDescriptor(*(int *)(vars + 0x64) + g_effect_texture_offset);
    DrawTexturedQuad(368, g_screen_height - 144, 128, 128, 0, 0, 128, 128, 0x70808080, tex);
    tex = GetEffectTextureDescriptor(*(int *)(vars + 0x64) + g_effect_texture_offset_alt);
    DrawTexturedQuad(368, g_screen_height - 144, 128, 128, 0, 0, 128, 128, 0x70808080, tex);
    *(int *)(vars + 0x98) = fill;
    if (g_hero_state.current < g_hero_state.maximum * 0.1f && ((g_low_health_blink_timer / 90) & 1)) {
        text_draw_centered_medium(256, 370, 0x80000080, GetLocalizedString(0x1149), 100);
    }
    gfx_append_vectors_to_packet(2, 0x47, 0x5340B, 0x42, 0x8000000044UL);
}
