#include "names.h"
/* func_0034B2C8 (6,048 bytes, 28 places). Own unit:
 * -O2 -G0 -ffunction-sections -frac2-keep-float-pun-source -frac2-sched-store-clobbered-first.
 * The last two PRE copies before a call store $v1 first, then $s5 in the delay slot, as retail;
 * the switch orders such sched2 ties (docs/build/compiler-notes.md). Owner standard of
 * 12 November 2026; forced on for every USA v1.01 unit it changes 89 functions.
 */
#include "common.h"
#include "structs/ui.h"

typedef union {
    s32 i;
    f32 f;
} HudBits;

extern char g_hud_ammo_bolt_widget_data_a[];
extern char g_hud_ammo_bolt_widget_data_b[];
extern char g_hud_ammo_bolt_widget_data_c[];
extern char g_hud_ammo_bolt_widget_data_d[];
extern char g_hud_ammo_bolt_widget_data_e[];
extern char g_hud_ammo_bolt_widget_data_f[];
extern char g_hud_ammo_bolt_widget_data_g[];
extern char g_hud_ammo_bolt_widget_data_h[];
extern char g_hud_ammo_bolt_widget_data_i[];
extern char g_ammo_bolt_widget_desc_first[];
extern char g_ammo_bolt_widget_desc_second[];
extern char g_ammo_bolt_widget_desc_third[];
extern char g_str_ammo_bolt_name_format_first[];
extern char g_str_ammo_bolt_name_format_second[];
extern s32 g_is_pal_video __attribute__((sda));
extern s32 g_player_bolts[] __attribute__((sda));

extern void sprite_init(char *o, char *text, s32 arg);
extern void sprite_set_image(char *o, char *font, s32 n);
extern void widget_set_position(char *o, f32 x, f32 y, f32 z, f32 w);
extern void widget_set_scale(char *o, f32 x, f32 y, f32 z, f32 w);
extern s32 *widget_get_colors(char *o);
extern float *widget_get_scale(char *o);
extern s32 *widget_get_position(char *o);
extern void *memset(void *dst, s32 c, s32 n);
extern void label_init(char *o, char *text, s32 arg);
extern void label_set_text(char *o, char *buf);
extern void label_set_alignment(char *o, s32 n);
extern void icon_init(char *o, char *text, s32 arg);
extern void icon_set(char *o, s32 id, s32 n);
extern void *pool_alloc_cell(s32 arg);
extern f32 *ui_use_cell(s32 n, s32 a);
extern void widget_share_visible(char *o, f32 *v);
extern void widget_set_visible(char *o, s32 n);
extern int sprintf(char *buf, char *fmt, ...);
extern f32 FastAddRotations(f32 a, f32 b);
extern f32 FastCos(f32 a);
extern f32 FastSin(f32 a);
extern void widget_share_scale(char *o, s32 *v);
extern void meter_init(char *o, char *font, s32 arg);
extern void meter_set_position(char *o, f32 x, f32 y);
extern void keyframes_init(char *o, s32 arg);
extern void keyframes_set_count(char *o, s32 n);
extern void keyframes_set_key(char *o, s32 index, f32 weight, f32 x, f32 y, f32 z, f32 w);
extern void keyframes_set_tangents(char *o, s32 n, f32 a, f32 b);
extern void keyframes_set_target(char *o, void *v);
extern void keyframes_set_loop(char *o, s32 v);
extern void keyframes_set_setter(char *o, char *v);
extern void keyframes_start(char *o, s32 v);
extern void keyframes_set_speed(char *o, f32 v);
extern s32 keyframes_set_running(char *o, s32 v);
extern void morph_init(char *o, s32 arg);
extern void morph_set_target(char *o, s32 n, void *v);
extern void morph_set_color(char *o, s32 n, s32 v);
extern void morph_set_cell(char *o, s32 row, s32 group, f32 x, f32 y, f32 z, f32 w);
extern void morph_set_speed(char *o, f32 v);
extern void hud_set_counts_other_items(char *o, s32 mode);
extern s32 save_count_items_above_baseline(void);

/* Returns the float with the same bit pattern as the integer; used to pass packed colors as
   float parameters. */
static inline f32 hud_bits_34B2C8(s32 bits)
{
    f32 value;

    *(s32 *)&value = bits;
    return value;
}

/* Two float fields of a fade/blend object (+0x8, +0xC). */
static inline void hud_fade_range_34B2C8(char *o, f32 lo, f32 hi)
{
    *(f32 *)(o + 0x8) = lo;
    *(f32 *)(o + 0xC) = hi;
}

/* Two float fields of a fade/blend object (+0x0, +0x4). */
static inline void hud_fade_start_34B2C8(char *o, f32 lo, f32 hi)
{
    *(f32 *)(o + 0x0) = lo;
    *(f32 *)(o + 0x4) = hi;
}

/* An int field at +0xC. */
static inline void hud_clear_0C_34B2C8(char *o)
{
    *(s32 *)(o + 0xC) = 0;
}

/* Writes the float at +4 of a fade or blend object. */
static inline void hud_fade_hi_34B2C8(char *effect, f32 end_value)
{
    *(f32 *)(effect + 0x4) = end_value;
}

/* helper takes &o so the 0x1288 block uses a fresh base pseudo, as retail's PRE slot order shows; allowed by owner ruling (2026-11-09) */
static inline void hud_ammo_fade_lo_34B2C8(char **pobj, f32 lo)
{
    char *o = *pobj;

    *(f32 *)(o + 0x1288) = lo;
}

/* The ammo/bolt HUD setup: initialises the HUD's text, sprite and fade widgets. */
void hud_init(char *hud, UiState *font, UiPool *context)
{
    char *self = hud;
    char name_buf[16];
    s32 i;
    s32 color;
    f32 *zero_block;

    *(s32 *)(self + 0x157C) = 0;
    *(s32 *)(self + 0x1580) = 0;
    sprite_init(self, g_hud_ammo_bolt_widget_data_a, context);
    sprite_set_image(self, font->images, 1);
    widget_set_position(self, 10.0f, 10.0f, 0.0f, 0.0f);
    sprite_init(self + 0x4C, g_hud_ammo_bolt_widget_data_b, context);
    widget_set_position(self + 0x4C, 10.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(self + 0x4C, font->images, 2);
    sprite_init(self + 0x98, g_hud_ammo_bolt_widget_data_c, context);
    widget_set_position(self + 0x98, 10.0f, 18.5f, 0.0f, 0.0f);
    sprite_set_image(self + 0x98, font->images, 5);
    memset(self + 0xE4, 0, 0x18);
    label_init(self + 0x100, g_hud_ammo_bolt_widget_data_d, context);
    widget_set_scale(self + 0x100, 0.9f, 0.0f, 0.0f, 0.0f);
    label_set_text(self + 0x100, self + 0xE4);
    widget_set_position(self + 0x100, 64.0f, 15.0f, 0.0f, 0.0f);
    label_set_alignment(self + 0x100, 0);
    icon_init(self + 0x148, g_hud_ammo_bolt_widget_data_e, context);
    widget_set_scale(self + 0x148, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x148, 20.0f, 15.0f, 0.0f, 0.0f);
    *widget_get_colors(self + 0x148) = 0x60F0F0B0;
    sprite_init(self + 0x184, g_hud_ammo_bolt_widget_data_f, context);
    widget_set_position(self + 0x184, 498.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(self + 0x184, font->images, 3);
    sprite_init(self + 0x1D0, g_hud_ammo_bolt_widget_data_g, context);
    widget_set_position(self + 0x1D0, 498.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(self + 0x1D0, font->images, 4);
    memset(self + 0x21C, 0, 0x18);
    label_init(self + 0x238, g_hud_ammo_bolt_widget_data_h, context);
    widget_set_scale(self + 0x238, 0.9f, 0.0f, 0.0f, 0.0f);
    label_set_text(self + 0x238, self + 0x21C);
    widget_set_position(self + 0x238, 440.0f, 15.0f, 0.0f, 0.0f);
    label_set_alignment(self + 0x238, 2);
    icon_init(self + 0x280, g_hud_ammo_bolt_widget_data_i, context);
    widget_set_scale(self + 0x280, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x280, 457.0f, 15.0f, 0.0f, 0.0f);
    icon_set(self + 0x280, 0x7567, 0);

    if (context != 0) {
        zero_block = ui_use_cell(0x10, pool_alloc_cell(context));
        *(f32 **)(self + 0x7E4) = zero_block;
        zero_block[1] = 0.0f;
        zero_block[2] = 0.0f;
        zero_block[3] = 0.0f;
        zero_block[0] = 0.0f;
    }

    sprite_init(self + 0x2C0, g_ammo_bolt_widget_desc_first, context);
    sprite_set_image(self + 0x2C0, font->images, 7);
    widget_set_scale(self + 0x2C0, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x2C0, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0x442D00;
    *widget_get_colors(self + 0x2C0) = color;
    widget_share_visible(self + 0x2C0, *(f32 **)(self + 0x7E4));
    sprite_init(self + 0x30C, g_ammo_bolt_widget_desc_second, context);
    sprite_set_image(self + 0x30C, font->images, 6);
    widget_set_scale(self + 0x30C, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x30C, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0xF0C070;
    *widget_get_colors(self + 0x30C) = color;
    widget_share_visible(self + 0x30C, *(f32 **)(self + 0x7E4));
    sprite_init(self + 0x5B8, g_ammo_bolt_widget_desc_third, context);
    sprite_set_image(self + 0x5B8, font->images, 0x10);
    widget_set_position(self + 0x5B8, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0xFFFEED;
    *widget_get_colors(self + 0x5B8) = color;
    widget_set_visible(self + 0x5B8, 0);

    for (i = 0; i < 8; i++) {
        char *text_widget;
        char *icon_widget;
        f32 icon_angle;
        f32 icon_x;

        sprintf(name_buf, g_str_ammo_bolt_name_format_first, i);
        text_widget = self + (i * 0x4C + 0x358);
        sprite_init(text_widget, name_buf, context);
        sprite_set_image(text_widget, font->images, i + 8);
        widget_set_scale(text_widget, 1.0f, 1.0f, 0.0f, 0.0f);
        widget_set_position(text_widget, 125.0f, 208.0f, 0.0f, 0.0f);
        widget_share_visible(text_widget, *(f32 **)(self + 0x7E4));
        color = 0x442D00;
        *widget_get_colors(text_widget) = color;
        sprintf(name_buf, g_str_ammo_bolt_name_format_second, i);
        icon_widget = self + (i * 0x3C + 0x604);
        icon_init(icon_widget, name_buf, context);
        widget_set_visible(icon_widget, 0);
        icon_angle = FastAddRotations((f32)i * 2.0f * 0.39269909f - 3.14159274f, 1.57079637f);
        icon_x = (s32)(FastCos(icon_angle) * 82.14f) + 109;
        widget_set_position(icon_widget, icon_x, (s32)(FastSin(icon_angle) * 76.442f) + 189, 0.0f, 0.0f);
        widget_set_scale(icon_widget, 32.0f, 32.0f, 0.0f, 0.0f);
        color = 0xF0F0B0;
        *widget_get_colors(icon_widget) = color;
    }
    {
        s32 j;

        for (j = 1; j < 8; j++) {
            widget_share_scale(self + 0x358 + j * 0x4C, widget_get_scale(self + 0x358));
            widget_share_scale(self + 0x604 + j * 0x3C, widget_get_scale(self + 0x604));
        }
    }
    widget_share_scale(self + 0x2C0, widget_get_scale(self + 0x358));

    meter_init(self + 0x7E8, font, context);
    meter_set_position(self + 0x7E8, 147.0f, 10.0f);
    hud_clear_0C_34B2C8(self + 0x7E8);

    keyframes_init(self + 0xBEC, context);
    keyframes_set_count(self + 0xBEC, 3);
    keyframes_set_key(self + 0xBEC, 0, 0.0f, hud_bits_34B2C8(0x442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xBEC, 1, 0.3f, hud_bits_34B2C8(0x60442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xBEC, 2, 1.0f, hud_bits_34B2C8(0x60442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xBEC, 1, 0.0f, 2.0f);
    keyframes_set_target(self + 0xBEC, widget_get_colors(self + 0x358));
    keyframes_set_loop(self + 0xBEC, 0);
    keyframes_set_setter(self + 0xBEC, self + 0x1448);
    keyframes_start(self + 0xBEC, -1);
    keyframes_set_speed(self + 0xBEC, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xBEC, 0);

    keyframes_init(self + 0xC74, context);
    keyframes_set_count(self + 0xC74, 3);
    keyframes_set_key(self + 0xC74, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xC74, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xC74, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0xC74, widget_get_scale(self + 0x358));
    keyframes_set_loop(self + 0xC74, 0);
    keyframes_set_setter(self + 0xC74, self + 0x1444);
    keyframes_start(self + 0xC74, -1);
    keyframes_set_speed(self + 0xC74, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xC74, 0);

    keyframes_init(self + 0xE0C, context);
    keyframes_set_count(self + 0xE0C, 3);
    keyframes_set_key(self + 0xE0C, 0, 0.0f, hud_bits_34B2C8(0xF0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xE0C, 1, 0.5f, hud_bits_34B2C8(0xF0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xE0C, 0, 0.0f, 0.0f);
    keyframes_set_key(self + 0xE0C, 2, 1.0f, hud_bits_34B2C8(0x60F0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xE0C, 1, 0.0f, 0.0f);
    keyframes_set_target(self + 0xE0C, widget_get_colors(self + 0x604));
    keyframes_set_loop(self + 0xE0C, 0);
    keyframes_set_setter(self + 0xE0C, self + 0x1448);
    keyframes_start(self + 0xE0C, -1);
    keyframes_set_speed(self + 0xE0C, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xE0C, 0);

    keyframes_init(self + 0xCFC, context);
    keyframes_set_count(self + 0xCFC, 3);
    keyframes_set_key(self + 0xCFC, 0, 0.0f, hud_bits_34B2C8(0xF0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xCFC, 1, 0.3f, hud_bits_34B2C8(0x55F0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xCFC, 2, 1.0f, hud_bits_34B2C8(0x55F0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xCFC, 1, 0.0f, 3.0f);
    keyframes_set_target(self + 0xCFC, widget_get_colors(self + 0x30C));
    keyframes_set_loop(self + 0xCFC, 0);
    keyframes_set_setter(self + 0xCFC, self + 0x1448);
    keyframes_start(self + 0xCFC, -1);
    keyframes_set_speed(self + 0xCFC, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xCFC, 0);

    keyframes_init(self + 0xD84, context);
    keyframes_set_count(self + 0xD84, 3);
    keyframes_set_key(self + 0xD84, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xD84, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xD84, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0xD84, widget_get_scale(self + 0x30C));
    keyframes_set_loop(self + 0xD84, 0);
    keyframes_set_setter(self + 0xD84, self + 0x1444);
    keyframes_start(self + 0xD84, -1);
    keyframes_set_speed(self + 0xD84, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xD84, 0);

    keyframes_init(self + 0xE94, context);
    keyframes_set_count(self + 0xE94, 3);
    keyframes_set_key(self + 0xE94, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xE94, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xE94, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0xE94, *(f32 **)(self + 0x7E4));
    keyframes_set_loop(self + 0xE94, 0);
    keyframes_set_setter(self + 0xE94, self + 0x1444);
    keyframes_start(self + 0xE94, -1);
    keyframes_set_speed(self + 0xE94, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xE94, 0);

    morph_init(self + 0xF1C, context);
    morph_set_target(self + 0xF1C, 0, widget_get_colors(self));
    morph_set_color(self + 0xF1C, 0, 0x442D00);
    morph_set_color(self + 0xF1C, 1, 0x60442D00);
    hud_fade_range_34B2C8(self + 0xF1C, 0.0f, 2.0f);
    morph_set_target(self + 0xF1C, 1, widget_get_scale(self));
    morph_set_cell(self + 0xF1C, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0xF1C, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(self + 0xF1C, 2, widget_get_position(self));
    morph_set_cell(self + 0xF1C, 2, 0, 50.0f, 25.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0xF1C, 2, 1, 10.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0xFB0, context);
    morph_set_target(self + 0xFB0, 0, widget_get_colors(self + 0x4C));
    morph_set_color(self + 0xFB0, 0, 0xF0C070);
    morph_set_color(self + 0xFB0, 1, 0x55F0C070);
    hud_fade_range_34B2C8(self + 0xF1C, 0.0f, 3.0f);
    morph_set_target(self + 0xFB0, 1, widget_get_scale(self + 0x4C));
    morph_set_cell(self + 0xFB0, 1, 0, 1.2f, 1.2f, 0.0f, 0.0f);
    morph_set_cell(self + 0xFB0, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(self + 0xFB0, 2, widget_get_position(self + 0x4C));
    morph_set_cell(self + 0xFB0, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0xFB0, 2, 1, 10.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0x1044, context);
    morph_set_target(self + 0x1044, 0, widget_get_colors(self + 0x100));
    morph_set_color(self + 0x1044, 0, 0xF0F0F0);
    morph_set_color(self + 0x1044, 1, 0x80F0F0F0);
    hud_fade_range_34B2C8(self + 0x1044, 0.0f, 3.0f);

    keyframes_init(self + 0x10D8, context);
    keyframes_set_count(self + 0x10D8, 3);
    keyframes_set_key(self + 0x10D8, 0, 0.0f, hud_bits_34B2C8(0x1EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x10D8, 1, 0.5f, hud_bits_34B2C8(0x1EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x10D8, 2, 1.0f, hud_bits_34B2C8(0x80001EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0x10D8, widget_get_colors(self + 0x98));
    keyframes_set_loop(self + 0x10D8, 0);
    keyframes_set_setter(self + 0x10D8, self + 0x1448);
    keyframes_start(self + 0x10D8, 1);
    keyframes_set_speed(self + 0x10D8, 0.06666f);

    morph_init(self + 0x1160, context);
    morph_set_target(self + 0x1160, 0, widget_get_colors(self + 0x148));
    morph_set_color(self + 0x1160, 0, 0xF0F0B0);
    morph_set_color(self + 0x1160, 1, 0x60F0F0B0);
    hud_fade_range_34B2C8(self + 0x1160, 0.0f, 3.0f);
    morph_set_speed(self + 0x1160, 0.06666f);

    morph_init(self + 0x11F4, context);
    morph_set_target(self + 0x11F4, 0, widget_get_colors(self + 0x184));
    morph_set_color(self + 0x11F4, 0, 0x442D00);
    morph_set_color(self + 0x11F4, 1, 0x60442D00);
    hud_fade_range_34B2C8(self + 0x11F4, 0.0f, 2.0f);
    morph_set_target(self + 0x11F4, 1, widget_get_scale(self + 0x184));
    morph_set_cell(self + 0x11F4, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0x11F4, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(self + 0x11F4, 2, widget_get_position(self + 0x184));
    morph_set_cell(self + 0x11F4, 2, 0, 458.0f, 25.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0x11F4, 2, 1, 498.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0x1288, context);
    morph_set_target(self + 0x1288, 0, widget_get_colors(self + 0x1D0));
    morph_set_color(self + 0x1288, 0, 0xF0C070);
    morph_set_color(self + 0x1288, 1, 0x55F0C070);
    hud_fade_range_34B2C8(self + 0x1288, 0.0f, 3.0f);
    morph_set_target(self + 0x1288, 1, widget_get_scale(self + 0x1D0));
    morph_set_cell(self + 0x1288, 1, 0, 1.2f, 1.2f, 0.0f, 0.0f);
    morph_set_cell(self + 0x1288, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_ammo_fade_lo_34B2C8(&hud, 0.0f);
    hud_fade_hi_34B2C8(self + 0x1288, 3.0f);
    morph_set_target(self + 0x1288, 2, widget_get_position(self + 0x1D0));
    morph_set_cell(self + 0x1288, 2, 0, 514.0f, 4.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0x1288, 2, 1, 498.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0x131C, context);
    morph_set_target(self + 0x131C, 0, widget_get_colors(self + 0x238));
    morph_set_color(self + 0x131C, 0, 0xF0F0F0);
    morph_set_color(self + 0x131C, 1, 0x80F0F0F0);
    hud_fade_range_34B2C8(self + 0x131C, 0.0f, 3.0f);

    morph_init(self + 0x13B0, context);
    morph_set_target(self + 0x13B0, 0, widget_get_colors(self + 0x280));
    morph_set_color(self + 0x13B0, 0, 0xF0F0B0);
    morph_set_color(self + 0x13B0, 1, 0x60F0F0B0);
    hud_fade_range_34B2C8(self + 0x13B0, 0.0f, 3.0f);

    keyframes_init(self + 0x144C, context);
    keyframes_set_count(self + 0x144C, 2);
    keyframes_set_target(self + 0x144C, widget_get_colors(self));
    keyframes_set_setter(self + 0x144C, self + 0x1448);
    keyframes_set_speed(self + 0x144C, 0.02f);
    keyframes_set_key(self + 0x144C, 0, 0.0f, hud_bits_34B2C8(0x70202080), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x144C, 1, 1.0f, hud_bits_34B2C8(0x70242335), 0.0f, 0.0f, 0.0f);
    keyframes_set_loop(self + 0x144C, 2);
    keyframes_start(self + 0x144C, 1);
    keyframes_set_running(self + 0x144C, 0);

    keyframes_init(self + 0x14D4, context);
    keyframes_set_count(self + 0x14D4, 2);
    keyframes_set_target(self + 0x14D4, widget_get_colors(self + 0x4C));
    keyframes_set_setter(self + 0x14D4, self + 0x1448);
    keyframes_set_speed(self + 0x14D4, 0.02f);
    keyframes_set_key(self + 0x14D4, 0, 0.0f, hud_bits_34B2C8(0x606060C0), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x14D4, 1, 1.0f, hud_bits_34B2C8(0x60424162), 0.0f, 0.0f, 0.0f);
    keyframes_set_loop(self + 0x14D4, 2);
    keyframes_start(self + 0x14D4, 1);
    keyframes_set_running(self + 0x14D4, 0);

    *(s32 **)(self + 0x2BC) = g_player_bolts;
    *(s32 *)(self + 0x1564) = 0;
    *(s32 *)(self + 0x1568) = -1;
    *(s32 *)(self + 0x156C) = 0;
    *(s32 *)(self + 0x1570) = -1;
    *(s32 *)(self + 0x1574) = 0;
    *(s32 *)(self + 0x1578) = -1;
    hud_set_counts_other_items(self, 0);
    *(s32 *)(self + 0x1588) = save_count_items_above_baseline();
}
