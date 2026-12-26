#include "names.h"
/* func_US2_0034C008 (6,048 bytes): USA v2.00 copy of func_0034B2C8 (src/game/ui/display/hud_init.c). */
#include "common.h"
#include "structs/ui_us2.h"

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

static inline f32 hud_bits_34B2C8(s32 i)
{
    f32 f;

    *(s32 *)&f = i;
    return f;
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

static inline void hud_fade_hi_34B2C8(char *o, f32 hi)
{
    *(f32 *)(o + 0x4) = hi;
}

/* helper takes &o so the 0x1288 block uses a fresh base pseudo, as retail's PRE slot order shows; allowed by owner ruling (2026-11-09) */
static inline void hud_ammo_fade_lo_34B2C8(char **pobj, f32 lo)
{
    char *o = *pobj;

    *(f32 *)(o + 0x12A8) = lo;
}

/* The ammo/bolt HUD setup: initialises the HUD's text, sprite and fade widgets. */
void hud_init_us2(char *o, UiState *font, UiPool *arg)
{
    char *self = o;
    char buf[16];
    s32 i;
    s32 color;
    f32 *v;

    *(s32 *)(self + 0x159C) = 0;
    *(s32 *)(self + 0x15A0) = 0;
    sprite_init(self, g_hud_ammo_bolt_widget_data_a, arg);
    sprite_set_image(self, font->images, 1);
    widget_set_position(self, 10.0f, 10.0f, 0.0f, 0.0f);
    sprite_init(self + 0x4C, g_hud_ammo_bolt_widget_data_b, arg);
    widget_set_position(self + 0x4C, 10.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(self + 0x4C, font->images, 2);
    sprite_init(self + 0x98, g_hud_ammo_bolt_widget_data_c, arg);
    widget_set_position(self + 0x98, 10.0f, 18.5f, 0.0f, 0.0f);
    sprite_set_image(self + 0x98, font->images, 5);
    memset(self + 0xE4, 0, 0x18);
    label_init(self + 0x100, g_hud_ammo_bolt_widget_data_d, arg);
    widget_set_scale(self + 0x100, 0.9f, 0.0f, 0.0f, 0.0f);
    label_set_text(self + 0x100, self + 0xE4);
    widget_set_position(self + 0x100, 64.0f, 15.0f, 0.0f, 0.0f);
    label_set_alignment(self + 0x100, 0);
    icon_init(self + 0x158, g_hud_ammo_bolt_widget_data_e, arg);
    widget_set_scale(self + 0x158, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x158, 20.0f, 15.0f, 0.0f, 0.0f);
    *widget_get_colors(self + 0x158) = 0x60F0F0B0;
    sprite_init(self + 0x194, g_hud_ammo_bolt_widget_data_f, arg);
    widget_set_position(self + 0x194, 498.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(self + 0x194, font->images, 3);
    sprite_init(self + 0x1E0, g_hud_ammo_bolt_widget_data_g, arg);
    widget_set_position(self + 0x1E0, 498.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(self + 0x1E0, font->images, 4);
    memset(self + 0x22C, 0, 0x18);
    label_init(self + 0x248, g_hud_ammo_bolt_widget_data_h, arg);
    widget_set_scale(self + 0x248, 0.9f, 0.0f, 0.0f, 0.0f);
    label_set_text(self + 0x248, self + 0x22C);
    widget_set_position(self + 0x248, 440.0f, 15.0f, 0.0f, 0.0f);
    label_set_alignment(self + 0x248, 2);
    icon_init(self + 0x2A0, g_hud_ammo_bolt_widget_data_i, arg);
    widget_set_scale(self + 0x2A0, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x2A0, 457.0f, 15.0f, 0.0f, 0.0f);
    icon_set(self + 0x2A0, 0x7567, 0);

    if (arg != 0) {
        v = ui_use_cell(0x10, pool_alloc_cell(arg));
        *(f32 **)(self + 0x804) = v;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        v[0] = 0.0f;
    }

    sprite_init(self + 0x2E0, g_ammo_bolt_widget_desc_first, arg);
    sprite_set_image(self + 0x2E0, font->images, 7);
    widget_set_scale(self + 0x2E0, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x2E0, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0x442D00;
    *widget_get_colors(self + 0x2E0) = color;
    widget_share_visible(self + 0x2E0, *(f32 **)(self + 0x804));
    sprite_init(self + 0x32C, g_ammo_bolt_widget_desc_second, arg);
    sprite_set_image(self + 0x32C, font->images, 6);
    widget_set_scale(self + 0x32C, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(self + 0x32C, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0xF0C070;
    *widget_get_colors(self + 0x32C) = color;
    widget_share_visible(self + 0x32C, *(f32 **)(self + 0x804));
    sprite_init(self + 0x5D8, g_ammo_bolt_widget_desc_third, arg);
    sprite_set_image(self + 0x5D8, font->images, 0x10);
    widget_set_position(self + 0x5D8, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0xFFFEED;
    *widget_get_colors(self + 0x5D8) = color;
    widget_set_visible(self + 0x5D8, 0);

    for (i = 0; i < 8; i++) {
        char *w;
        char *ico;
        f32 angle;
        f32 x;

        sprintf(buf, g_str_ammo_bolt_name_format_first, i);
        w = self + (i * 0x4C + 0x378);
        sprite_init(w, buf, arg);
        sprite_set_image(w, font->images, i + 8);
        widget_set_scale(w, 1.0f, 1.0f, 0.0f, 0.0f);
        widget_set_position(w, 125.0f, 208.0f, 0.0f, 0.0f);
        widget_share_visible(w, *(f32 **)(self + 0x804));
        color = 0x442D00;
        *widget_get_colors(w) = color;
        sprintf(buf, g_str_ammo_bolt_name_format_second, i);
        ico = self + (i * 0x3C + 0x624);
        icon_init(ico, buf, arg);
        widget_set_visible(ico, 0);
        angle = FastAddRotations((f32)i * 2.0f * 0.39269909f - 3.14159274f, 1.57079637f);
        x = (s32)(FastCos(angle) * 82.14f) + 109;
        widget_set_position(ico, x, (s32)(FastSin(angle) * 76.442f) + 189, 0.0f, 0.0f);
        widget_set_scale(ico, 32.0f, 32.0f, 0.0f, 0.0f);
        color = 0xF0F0B0;
        *widget_get_colors(ico) = color;
    }
    {
        s32 j;

        for (j = 1; j < 8; j++) {
            widget_share_scale(self + 0x378 + j * 0x4C, widget_get_scale(self + 0x378));
            widget_share_scale(self + 0x624 + j * 0x3C, widget_get_scale(self + 0x624));
        }
    }
    widget_share_scale(self + 0x2E0, widget_get_scale(self + 0x378));

    meter_init(self + 0x808, font, arg);
    meter_set_position(self + 0x808, 147.0f, 10.0f);
    hud_clear_0C_34B2C8(self + 0x808);

    keyframes_init(self + 0xC0C, arg);
    keyframes_set_count(self + 0xC0C, 3);
    keyframes_set_key(self + 0xC0C, 0, 0.0f, hud_bits_34B2C8(0x442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xC0C, 1, 0.3f, hud_bits_34B2C8(0x60442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xC0C, 2, 1.0f, hud_bits_34B2C8(0x60442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xC0C, 1, 0.0f, 2.0f);
    keyframes_set_target(self + 0xC0C, widget_get_colors(self + 0x378));
    keyframes_set_loop(self + 0xC0C, 0);
    keyframes_set_setter(self + 0xC0C, self + 0x1468);
    keyframes_start(self + 0xC0C, -1);
    keyframes_set_speed(self + 0xC0C, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xC0C, 0);

    keyframes_init(self + 0xC94, arg);
    keyframes_set_count(self + 0xC94, 3);
    keyframes_set_key(self + 0xC94, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xC94, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xC94, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0xC94, widget_get_scale(self + 0x378));
    keyframes_set_loop(self + 0xC94, 0);
    keyframes_set_setter(self + 0xC94, self + 0x1464);
    keyframes_start(self + 0xC94, -1);
    keyframes_set_speed(self + 0xC94, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xC94, 0);

    keyframes_init(self + 0xE2C, arg);
    keyframes_set_count(self + 0xE2C, 3);
    keyframes_set_key(self + 0xE2C, 0, 0.0f, hud_bits_34B2C8(0xF0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xE2C, 1, 0.5f, hud_bits_34B2C8(0xF0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xE2C, 0, 0.0f, 0.0f);
    keyframes_set_key(self + 0xE2C, 2, 1.0f, hud_bits_34B2C8(0x60F0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xE2C, 1, 0.0f, 0.0f);
    keyframes_set_target(self + 0xE2C, widget_get_colors(self + 0x624));
    keyframes_set_loop(self + 0xE2C, 0);
    keyframes_set_setter(self + 0xE2C, self + 0x1468);
    keyframes_start(self + 0xE2C, -1);
    keyframes_set_speed(self + 0xE2C, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xE2C, 0);

    keyframes_init(self + 0xD1C, arg);
    keyframes_set_count(self + 0xD1C, 3);
    keyframes_set_key(self + 0xD1C, 0, 0.0f, hud_bits_34B2C8(0xF0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xD1C, 1, 0.3f, hud_bits_34B2C8(0x55F0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xD1C, 2, 1.0f, hud_bits_34B2C8(0x55F0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(self + 0xD1C, 1, 0.0f, 3.0f);
    keyframes_set_target(self + 0xD1C, widget_get_colors(self + 0x32C));
    keyframes_set_loop(self + 0xD1C, 0);
    keyframes_set_setter(self + 0xD1C, self + 0x1468);
    keyframes_start(self + 0xD1C, -1);
    keyframes_set_speed(self + 0xD1C, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xD1C, 0);

    keyframes_init(self + 0xDA4, arg);
    keyframes_set_count(self + 0xDA4, 3);
    keyframes_set_key(self + 0xDA4, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xDA4, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xDA4, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0xDA4, widget_get_scale(self + 0x32C));
    keyframes_set_loop(self + 0xDA4, 0);
    keyframes_set_setter(self + 0xDA4, self + 0x1464);
    keyframes_start(self + 0xDA4, -1);
    keyframes_set_speed(self + 0xDA4, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xDA4, 0);

    keyframes_init(self + 0xEB4, arg);
    keyframes_set_count(self + 0xEB4, 3);
    keyframes_set_key(self + 0xEB4, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xEB4, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0xEB4, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0xEB4, *(f32 **)(self + 0x804));
    keyframes_set_loop(self + 0xEB4, 0);
    keyframes_set_setter(self + 0xEB4, self + 0x1464);
    keyframes_start(self + 0xEB4, -1);
    keyframes_set_speed(self + 0xEB4, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(self + 0xEB4, 0);

    morph_init(self + 0xF3C, arg);
    morph_set_target(self + 0xF3C, 0, widget_get_colors(self));
    morph_set_color(self + 0xF3C, 0, 0x442D00);
    morph_set_color(self + 0xF3C, 1, 0x60442D00);
    hud_fade_range_34B2C8(self + 0xF3C, 0.0f, 2.0f);
    morph_set_target(self + 0xF3C, 1, widget_get_scale(self));
    morph_set_cell(self + 0xF3C, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0xF3C, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(self + 0xF3C, 2, widget_get_position(self));
    morph_set_cell(self + 0xF3C, 2, 0, 50.0f, 25.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0xF3C, 2, 1, 10.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0xFD0, arg);
    morph_set_target(self + 0xFD0, 0, widget_get_colors(self + 0x4C));
    morph_set_color(self + 0xFD0, 0, 0xF0C070);
    morph_set_color(self + 0xFD0, 1, 0x55F0C070);
    hud_fade_range_34B2C8(self + 0xF3C, 0.0f, 3.0f);
    morph_set_target(self + 0xFD0, 1, widget_get_scale(self + 0x4C));
    morph_set_cell(self + 0xFD0, 1, 0, 1.2f, 1.2f, 0.0f, 0.0f);
    morph_set_cell(self + 0xFD0, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(self + 0xFD0, 2, widget_get_position(self + 0x4C));
    morph_set_cell(self + 0xFD0, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0xFD0, 2, 1, 10.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0x1064, arg);
    morph_set_target(self + 0x1064, 0, widget_get_colors(self + 0x100));
    morph_set_color(self + 0x1064, 0, 0xF0F0F0);
    morph_set_color(self + 0x1064, 1, 0x80F0F0F0);
    hud_fade_range_34B2C8(self + 0x1064, 0.0f, 3.0f);

    keyframes_init(self + 0x10F8, arg);
    keyframes_set_count(self + 0x10F8, 3);
    keyframes_set_key(self + 0x10F8, 0, 0.0f, hud_bits_34B2C8(0x1EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x10F8, 1, 0.5f, hud_bits_34B2C8(0x1EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x10F8, 2, 1.0f, hud_bits_34B2C8(0x80001EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_target(self + 0x10F8, widget_get_colors(self + 0x98));
    keyframes_set_loop(self + 0x10F8, 0);
    keyframes_set_setter(self + 0x10F8, self + 0x1468);
    keyframes_start(self + 0x10F8, 1);
    keyframes_set_speed(self + 0x10F8, 0.06666f);

    morph_init(self + 0x1180, arg);
    morph_set_target(self + 0x1180, 0, widget_get_colors(self + 0x158));
    morph_set_color(self + 0x1180, 0, 0xF0F0B0);
    morph_set_color(self + 0x1180, 1, 0x60F0F0B0);
    hud_fade_range_34B2C8(self + 0x1180, 0.0f, 3.0f);
    morph_set_speed(self + 0x1180, 0.06666f);

    morph_init(self + 0x1214, arg);
    morph_set_target(self + 0x1214, 0, widget_get_colors(self + 0x194));
    morph_set_color(self + 0x1214, 0, 0x442D00);
    morph_set_color(self + 0x1214, 1, 0x60442D00);
    hud_fade_range_34B2C8(self + 0x1214, 0.0f, 2.0f);
    morph_set_target(self + 0x1214, 1, widget_get_scale(self + 0x194));
    morph_set_cell(self + 0x1214, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0x1214, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(self + 0x1214, 2, widget_get_position(self + 0x194));
    morph_set_cell(self + 0x1214, 2, 0, 458.0f, 25.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0x1214, 2, 1, 498.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0x12A8, arg);
    morph_set_target(self + 0x12A8, 0, widget_get_colors(self + 0x1E0));
    morph_set_color(self + 0x12A8, 0, 0xF0C070);
    morph_set_color(self + 0x12A8, 1, 0x55F0C070);
    hud_fade_range_34B2C8(self + 0x12A8, 0.0f, 3.0f);
    morph_set_target(self + 0x12A8, 1, widget_get_scale(self + 0x1E0));
    morph_set_cell(self + 0x12A8, 1, 0, 1.2f, 1.2f, 0.0f, 0.0f);
    morph_set_cell(self + 0x12A8, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_ammo_fade_lo_34B2C8(&o, 0.0f);
    hud_fade_hi_34B2C8(self + 0x12A8, 3.0f);
    morph_set_target(self + 0x12A8, 2, widget_get_position(self + 0x1E0));
    morph_set_cell(self + 0x12A8, 2, 0, 514.0f, 4.0f, 0.0f, 0.0f);
    morph_set_cell(self + 0x12A8, 2, 1, 498.0f, 10.0f, 0.0f, 0.0f);

    morph_init(self + 0x133C, arg);
    morph_set_target(self + 0x133C, 0, widget_get_colors(self + 0x248));
    morph_set_color(self + 0x133C, 0, 0xF0F0F0);
    morph_set_color(self + 0x133C, 1, 0x80F0F0F0);
    hud_fade_range_34B2C8(self + 0x133C, 0.0f, 3.0f);

    morph_init(self + 0x13D0, arg);
    morph_set_target(self + 0x13D0, 0, widget_get_colors(self + 0x2A0));
    morph_set_color(self + 0x13D0, 0, 0xF0F0B0);
    morph_set_color(self + 0x13D0, 1, 0x60F0F0B0);
    hud_fade_range_34B2C8(self + 0x13D0, 0.0f, 3.0f);

    keyframes_init(self + 0x146C, arg);
    keyframes_set_count(self + 0x146C, 2);
    keyframes_set_target(self + 0x146C, widget_get_colors(self));
    keyframes_set_setter(self + 0x146C, self + 0x1468);
    keyframes_set_speed(self + 0x146C, 0.02f);
    keyframes_set_key(self + 0x146C, 0, 0.0f, hud_bits_34B2C8(0x70202080), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x146C, 1, 1.0f, hud_bits_34B2C8(0x70242335), 0.0f, 0.0f, 0.0f);
    keyframes_set_loop(self + 0x146C, 2);
    keyframes_start(self + 0x146C, 1);
    keyframes_set_running(self + 0x146C, 0);

    keyframes_init(self + 0x14F4, arg);
    keyframes_set_count(self + 0x14F4, 2);
    keyframes_set_target(self + 0x14F4, widget_get_colors(self + 0x4C));
    keyframes_set_setter(self + 0x14F4, self + 0x1468);
    keyframes_set_speed(self + 0x14F4, 0.02f);
    keyframes_set_key(self + 0x14F4, 0, 0.0f, hud_bits_34B2C8(0x606060C0), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(self + 0x14F4, 1, 1.0f, hud_bits_34B2C8(0x60424162), 0.0f, 0.0f, 0.0f);
    keyframes_set_loop(self + 0x14F4, 2);
    keyframes_start(self + 0x14F4, 1);
    keyframes_set_running(self + 0x14F4, 0);

    *(s32 **)(self + 0x2DC) = g_player_bolts;
    *(s32 *)(self + 0x1584) = 0;
    *(s32 *)(self + 0x1588) = -1;
    *(s32 *)(self + 0x158C) = 0;
    *(s32 *)(self + 0x1590) = -1;
    *(s32 *)(self + 0x1594) = 0;
    *(s32 *)(self + 0x1598) = -1;
    hud_set_counts_other_items(self, 0);
    *(s32 *)(self + 0x15A8) = save_count_items_above_baseline();
}
