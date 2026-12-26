#include "common.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/save.h"
/* func_0034B2C8 (6,048 bytes, 28 places). Own unit:
 * -O2 -G0 -ffunction-sections -frac2-keep-float-pun-source -frac2-sched-store-clobbered-first.
 * The last two PRE copies before a call store $v1 first, then $s5 in the delay slot, as retail;
 * the switch orders such sched2 ties (docs/build/compiler-notes.md). Owner standard of
 * 12 November 2026; forced on for every USA v1.01 unit it changes 89 functions.
 */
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

extern void widget_set_position(char *o, f32 x, f32 y, f32 z, f32 w);
extern void widget_set_scale(char *o, f32 x, f32 y, f32 z, f32 w);
extern s32 *widget_get_colors(char *o);
extern float *widget_get_scale(char *o);
extern s32 *widget_get_position(char *o);
extern void label_init(char *o, char *text, s32 arg);
extern void label_set_text(char *o, char *buf);
extern void label_set_alignment(char *o, s32 n);
extern void icon_set(char *o, s32 id, s32 n);
extern f32 *ui_use_cell(s32 n, s32 a);
extern void widget_share_visible(char *o, f32 *v);
extern void widget_set_visible(char *o, s32 n);
extern int sprintf(char *buf, char *fmt, ...);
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
    UiHud *self = hud;
    char name_buf[16];
    s32 i;
    s32 color;
    f32 *zero_block;

    self->has_fixed_weapon = 0;
    self->fixed_weapon = 0;
    sprite_init(self, g_hud_ammo_bolt_widget_data_a, context);
    sprite_set_image(self, font->images, 1);
    widget_set_position(self, 10.0f, 10.0f, 0.0f, 0.0f);
    sprite_init(&self->ammo_frame, g_hud_ammo_bolt_widget_data_b, context);
    widget_set_position(&self->ammo_frame, 10.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(&self->ammo_frame, font->images, 2);
    sprite_init(&self->ammo_bar, g_hud_ammo_bolt_widget_data_c, context);
    widget_set_position(&self->ammo_bar, 10.0f, 18.5f, 0.0f, 0.0f);
    sprite_set_image(&self->ammo_bar, font->images, 5);
    memset(self->ammo_text, 0, 0x18);
    label_init(&self->ammo_label, g_hud_ammo_bolt_widget_data_d, context);
    widget_set_scale(&self->ammo_label, 0.9f, 0.0f, 0.0f, 0.0f);
    label_set_text(&self->ammo_label, self->ammo_text);
    widget_set_position(&self->ammo_label, 64.0f, 15.0f, 0.0f, 0.0f);
    label_set_alignment(&self->ammo_label, 0);
    icon_init(&self->weapon_icon, g_hud_ammo_bolt_widget_data_e, context);
    widget_set_scale(&self->weapon_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&self->weapon_icon, 20.0f, 15.0f, 0.0f, 0.0f);
    *widget_get_colors(&self->weapon_icon) = 0x60F0F0B0;
    sprite_init(&self->bolt_panel, g_hud_ammo_bolt_widget_data_f, context);
    widget_set_position(&self->bolt_panel, 498.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(&self->bolt_panel, font->images, 3);
    sprite_init(&self->bolt_frame, g_hud_ammo_bolt_widget_data_g, context);
    widget_set_position(&self->bolt_frame, 498.0f, 10.0f, 0.0f, 0.0f);
    sprite_set_image(&self->bolt_frame, font->images, 4);
    memset(self->bolt_text, 0, 0x18);
    label_init(&self->bolt_label, g_hud_ammo_bolt_widget_data_h, context);
    widget_set_scale(&self->bolt_label, 0.9f, 0.0f, 0.0f, 0.0f);
    label_set_text(&self->bolt_label, self->bolt_text);
    widget_set_position(&self->bolt_label, 440.0f, 15.0f, 0.0f, 0.0f);
    label_set_alignment(&self->bolt_label, 2);
    icon_init(&self->bolt_icon, g_hud_ammo_bolt_widget_data_i, context);
    widget_set_scale(&self->bolt_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    widget_set_position(&self->bolt_icon, 457.0f, 15.0f, 0.0f, 0.0f);
    icon_set(&self->bolt_icon, 0x7567, 0);

    if (context != 0) {
        zero_block = ui_use_cell(0x10, pool_alloc_cell(context));
        self->ring_visible = zero_block;
        zero_block[1] = 0.0f;
        zero_block[2] = 0.0f;
        zero_block[3] = 0.0f;
        zero_block[0] = 0.0f;
    }

    sprite_init(&self->ring_back, g_ammo_bolt_widget_desc_first, context);
    sprite_set_image(&self->ring_back, font->images, 7);
    widget_set_scale(&self->ring_back, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&self->ring_back, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0x442D00;
    *widget_get_colors(&self->ring_back) = color;
    widget_share_visible(&self->ring_back, self->ring_visible);
    sprite_init(&self->ring_frame, g_ammo_bolt_widget_desc_second, context);
    sprite_set_image(&self->ring_frame, font->images, 6);
    widget_set_scale(&self->ring_frame, 1.0f, 1.0f, 0.0f, 0.0f);
    widget_set_position(&self->ring_frame, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0xF0C070;
    *widget_get_colors(&self->ring_frame) = color;
    widget_share_visible(&self->ring_frame, self->ring_visible);
    sprite_init(&self->ring_cursor, g_ammo_bolt_widget_desc_third, context);
    sprite_set_image(&self->ring_cursor, font->images, 0x10);
    widget_set_position(&self->ring_cursor, 125.0f, 208.0f, 0.0f, 0.0f);
    color = 0xFFFEED;
    *widget_get_colors(&self->ring_cursor) = color;
    widget_set_visible(&self->ring_cursor, 0);

    for (i = 0; i < 8; i++) {
        char *text_widget;
        char *icon_widget;
        f32 icon_angle;
        f32 icon_x;

        sprintf(name_buf, g_str_ammo_bolt_name_format_first, i);
        text_widget = (char *)self + (i * 0x4C + 0x358);
        sprite_init(text_widget, name_buf, context);
        sprite_set_image(text_widget, font->images, i + 8);
        widget_set_scale(text_widget, 1.0f, 1.0f, 0.0f, 0.0f);
        widget_set_position(text_widget, 125.0f, 208.0f, 0.0f, 0.0f);
        widget_share_visible(text_widget, self->ring_visible);
        color = 0x442D00;
        *widget_get_colors(text_widget) = color;
        sprintf(name_buf, g_str_ammo_bolt_name_format_second, i);
        icon_widget = (char *)self + (i * 0x3C + 0x604);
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
            widget_share_scale((char *)self + 0x358 + j * 0x4C, widget_get_scale(self->ring_slots));
            widget_share_scale((char *)self + 0x604 + j * 0x3C, widget_get_scale(self->ring_icons));
        }
    }
    widget_share_scale(&self->ring_back, widget_get_scale(self->ring_slots));

    meter_init(&self->meter, font, context);
    meter_set_position(&self->meter, 147.0f, 10.0f);
    hud_clear_0C_34B2C8(&self->meter);

    keyframes_init(&self->ring_slot_fade, context);
    keyframes_set_count(&self->ring_slot_fade, 3);
    keyframes_set_key(&self->ring_slot_fade, 0, 0.0f, hud_bits_34B2C8(0x442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_slot_fade, 1, 0.3f, hud_bits_34B2C8(0x60442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_slot_fade, 2, 1.0f, hud_bits_34B2C8(0x60442D00), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(&self->ring_slot_fade, 1, 0.0f, 2.0f);
    keyframes_set_target(&self->ring_slot_fade, widget_get_colors(self->ring_slots));
    keyframes_set_loop(&self->ring_slot_fade, 0);
    keyframes_set_setter(&self->ring_slot_fade, &self->color_setter);
    keyframes_start(&self->ring_slot_fade, -1);
    keyframes_set_speed(&self->ring_slot_fade, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(&self->ring_slot_fade, 0);

    keyframes_init(&self->ring_slot_scale, context);
    keyframes_set_count(&self->ring_slot_scale, 3);
    keyframes_set_key(&self->ring_slot_scale, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_slot_scale, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_slot_scale, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(&self->ring_slot_scale, widget_get_scale(self->ring_slots));
    keyframes_set_loop(&self->ring_slot_scale, 0);
    keyframes_set_setter(&self->ring_slot_scale, &self->float_setter);
    keyframes_start(&self->ring_slot_scale, -1);
    keyframes_set_speed(&self->ring_slot_scale, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(&self->ring_slot_scale, 0);

    keyframes_init(&self->ring_icon_fade, context);
    keyframes_set_count(&self->ring_icon_fade, 3);
    keyframes_set_key(&self->ring_icon_fade, 0, 0.0f, hud_bits_34B2C8(0xF0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_icon_fade, 1, 0.5f, hud_bits_34B2C8(0xF0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(&self->ring_icon_fade, 0, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_icon_fade, 2, 1.0f, hud_bits_34B2C8(0x60F0F0B0), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(&self->ring_icon_fade, 1, 0.0f, 0.0f);
    keyframes_set_target(&self->ring_icon_fade, widget_get_colors(self->ring_icons));
    keyframes_set_loop(&self->ring_icon_fade, 0);
    keyframes_set_setter(&self->ring_icon_fade, &self->color_setter);
    keyframes_start(&self->ring_icon_fade, -1);
    keyframes_set_speed(&self->ring_icon_fade, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(&self->ring_icon_fade, 0);

    keyframes_init(&self->ring_frame_fade, context);
    keyframes_set_count(&self->ring_frame_fade, 3);
    keyframes_set_key(&self->ring_frame_fade, 0, 0.0f, hud_bits_34B2C8(0xF0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_frame_fade, 1, 0.3f, hud_bits_34B2C8(0x55F0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_frame_fade, 2, 1.0f, hud_bits_34B2C8(0x55F0C070), 0.0f, 0.0f, 0.0f);
    keyframes_set_tangents(&self->ring_frame_fade, 1, 0.0f, 3.0f);
    keyframes_set_target(&self->ring_frame_fade, widget_get_colors(&self->ring_frame));
    keyframes_set_loop(&self->ring_frame_fade, 0);
    keyframes_set_setter(&self->ring_frame_fade, &self->color_setter);
    keyframes_start(&self->ring_frame_fade, -1);
    keyframes_set_speed(&self->ring_frame_fade, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(&self->ring_frame_fade, 0);

    keyframes_init(&self->ring_frame_scale, context);
    keyframes_set_count(&self->ring_frame_scale, 3);
    keyframes_set_key(&self->ring_frame_scale, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_frame_scale, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_frame_scale, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(&self->ring_frame_scale, widget_get_scale(&self->ring_frame));
    keyframes_set_loop(&self->ring_frame_scale, 0);
    keyframes_set_setter(&self->ring_frame_scale, &self->float_setter);
    keyframes_start(&self->ring_frame_scale, -1);
    keyframes_set_speed(&self->ring_frame_scale, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(&self->ring_frame_scale, 0);

    keyframes_init(&self->ring_show, context);
    keyframes_set_count(&self->ring_show, 3);
    keyframes_set_key(&self->ring_show, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_show, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ring_show, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    keyframes_set_target(&self->ring_show, self->ring_visible);
    keyframes_set_loop(&self->ring_show, 0);
    keyframes_set_setter(&self->ring_show, &self->float_setter);
    keyframes_start(&self->ring_show, -1);
    keyframes_set_speed(&self->ring_show, g_is_pal_video != 0 ? 0.14f : 0.116666675f);
    keyframes_set_running(&self->ring_show, 0);

    morph_init(&self->ammo_panel_morph, context);
    morph_set_target(&self->ammo_panel_morph, 0, widget_get_colors(self));
    morph_set_color(&self->ammo_panel_morph, 0, 0x442D00);
    morph_set_color(&self->ammo_panel_morph, 1, 0x60442D00);
    hud_fade_range_34B2C8(&self->ammo_panel_morph, 0.0f, 2.0f);
    morph_set_target(&self->ammo_panel_morph, 1, widget_get_scale(self));
    morph_set_cell(&self->ammo_panel_morph, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(&self->ammo_panel_morph, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(&self->ammo_panel_morph, 2, widget_get_position(self));
    morph_set_cell(&self->ammo_panel_morph, 2, 0, 50.0f, 25.0f, 0.0f, 0.0f);
    morph_set_cell(&self->ammo_panel_morph, 2, 1, 10.0f, 10.0f, 0.0f, 0.0f);

    morph_init(&self->ammo_frame_morph, context);
    morph_set_target(&self->ammo_frame_morph, 0, widget_get_colors(&self->ammo_frame));
    morph_set_color(&self->ammo_frame_morph, 0, 0xF0C070);
    morph_set_color(&self->ammo_frame_morph, 1, 0x55F0C070);
    hud_fade_range_34B2C8(&self->ammo_panel_morph, 0.0f, 3.0f);
    morph_set_target(&self->ammo_frame_morph, 1, widget_get_scale(&self->ammo_frame));
    morph_set_cell(&self->ammo_frame_morph, 1, 0, 1.2f, 1.2f, 0.0f, 0.0f);
    morph_set_cell(&self->ammo_frame_morph, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(&self->ammo_frame_morph, 2, widget_get_position(&self->ammo_frame));
    morph_set_cell(&self->ammo_frame_morph, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(&self->ammo_frame_morph, 2, 1, 10.0f, 10.0f, 0.0f, 0.0f);

    morph_init(&self->ammo_label_morph, context);
    morph_set_target(&self->ammo_label_morph, 0, widget_get_colors(&self->ammo_label));
    morph_set_color(&self->ammo_label_morph, 0, 0xF0F0F0);
    morph_set_color(&self->ammo_label_morph, 1, 0x80F0F0F0);
    hud_fade_range_34B2C8(&self->ammo_label_morph, 0.0f, 3.0f);

    keyframes_init(&self->ammo_bar_fade, context);
    keyframes_set_count(&self->ammo_bar_fade, 3);
    keyframes_set_key(&self->ammo_bar_fade, 0, 0.0f, hud_bits_34B2C8(0x1EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ammo_bar_fade, 1, 0.5f, hud_bits_34B2C8(0x1EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->ammo_bar_fade, 2, 1.0f, hud_bits_34B2C8(0x80001EFF), 0.0f, 0.0f, 0.0f);
    keyframes_set_target(&self->ammo_bar_fade, widget_get_colors(&self->ammo_bar));
    keyframes_set_loop(&self->ammo_bar_fade, 0);
    keyframes_set_setter(&self->ammo_bar_fade, &self->color_setter);
    keyframes_start(&self->ammo_bar_fade, 1);
    keyframes_set_speed(&self->ammo_bar_fade, 0.06666f);

    morph_init(&self->weapon_icon_morph, context);
    morph_set_target(&self->weapon_icon_morph, 0, widget_get_colors(&self->weapon_icon));
    morph_set_color(&self->weapon_icon_morph, 0, 0xF0F0B0);
    morph_set_color(&self->weapon_icon_morph, 1, 0x60F0F0B0);
    hud_fade_range_34B2C8(&self->weapon_icon_morph, 0.0f, 3.0f);
    morph_set_speed(&self->weapon_icon_morph, 0.06666f);

    morph_init(&self->bolt_panel_morph, context);
    morph_set_target(&self->bolt_panel_morph, 0, widget_get_colors(&self->bolt_panel));
    morph_set_color(&self->bolt_panel_morph, 0, 0x442D00);
    morph_set_color(&self->bolt_panel_morph, 1, 0x60442D00);
    hud_fade_range_34B2C8(&self->bolt_panel_morph, 0.0f, 2.0f);
    morph_set_target(&self->bolt_panel_morph, 1, widget_get_scale(&self->bolt_panel));
    morph_set_cell(&self->bolt_panel_morph, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    morph_set_cell(&self->bolt_panel_morph, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    morph_set_target(&self->bolt_panel_morph, 2, widget_get_position(&self->bolt_panel));
    morph_set_cell(&self->bolt_panel_morph, 2, 0, 458.0f, 25.0f, 0.0f, 0.0f);
    morph_set_cell(&self->bolt_panel_morph, 2, 1, 498.0f, 10.0f, 0.0f, 0.0f);

    morph_init(&self->bolt_frame_morph, context);
    morph_set_target(&self->bolt_frame_morph, 0, widget_get_colors(&self->bolt_frame));
    morph_set_color(&self->bolt_frame_morph, 0, 0xF0C070);
    morph_set_color(&self->bolt_frame_morph, 1, 0x55F0C070);
    hud_fade_range_34B2C8(&self->bolt_frame_morph, 0.0f, 3.0f);
    morph_set_target(&self->bolt_frame_morph, 1, widget_get_scale(&self->bolt_frame));
    morph_set_cell(&self->bolt_frame_morph, 1, 0, 1.2f, 1.2f, 0.0f, 0.0f);
    morph_set_cell(&self->bolt_frame_morph, 1, 1, 1.0f, 1.0f, 0.0f, 0.0f);
    hud_ammo_fade_lo_34B2C8(&hud, 0.0f);
    hud_fade_hi_34B2C8(&self->bolt_frame_morph, 3.0f);
    morph_set_target(&self->bolt_frame_morph, 2, widget_get_position(&self->bolt_frame));
    morph_set_cell(&self->bolt_frame_morph, 2, 0, 514.0f, 4.0f, 0.0f, 0.0f);
    morph_set_cell(&self->bolt_frame_morph, 2, 1, 498.0f, 10.0f, 0.0f, 0.0f);

    morph_init(&self->bolt_label_morph, context);
    morph_set_target(&self->bolt_label_morph, 0, widget_get_colors(&self->bolt_label));
    morph_set_color(&self->bolt_label_morph, 0, 0xF0F0F0);
    morph_set_color(&self->bolt_label_morph, 1, 0x80F0F0F0);
    hud_fade_range_34B2C8(&self->bolt_label_morph, 0.0f, 3.0f);

    morph_init(&self->bolt_icon_morph, context);
    morph_set_target(&self->bolt_icon_morph, 0, widget_get_colors(&self->bolt_icon));
    morph_set_color(&self->bolt_icon_morph, 0, 0xF0F0B0);
    morph_set_color(&self->bolt_icon_morph, 1, 0x60F0F0B0);
    hud_fade_range_34B2C8(&self->bolt_icon_morph, 0.0f, 3.0f);

    keyframes_init(&self->low_ammo_color, context);
    keyframes_set_count(&self->low_ammo_color, 2);
    keyframes_set_target(&self->low_ammo_color, widget_get_colors(self));
    keyframes_set_setter(&self->low_ammo_color, &self->color_setter);
    keyframes_set_speed(&self->low_ammo_color, 0.02f);
    keyframes_set_key(&self->low_ammo_color, 0, 0.0f, hud_bits_34B2C8(0x70202080), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->low_ammo_color, 1, 1.0f, hud_bits_34B2C8(0x70242335), 0.0f, 0.0f, 0.0f);
    keyframes_set_loop(&self->low_ammo_color, 2);
    keyframes_start(&self->low_ammo_color, 1);
    keyframes_set_running(&self->low_ammo_color, 0);

    keyframes_init(&self->low_ammo_scale, context);
    keyframes_set_count(&self->low_ammo_scale, 2);
    keyframes_set_target(&self->low_ammo_scale, widget_get_colors(&self->ammo_frame));
    keyframes_set_setter(&self->low_ammo_scale, &self->color_setter);
    keyframes_set_speed(&self->low_ammo_scale, 0.02f);
    keyframes_set_key(&self->low_ammo_scale, 0, 0.0f, hud_bits_34B2C8(0x606060C0), 0.0f, 0.0f, 0.0f);
    keyframes_set_key(&self->low_ammo_scale, 1, 1.0f, hud_bits_34B2C8(0x60424162), 0.0f, 0.0f, 0.0f);
    keyframes_set_loop(&self->low_ammo_scale, 2);
    keyframes_start(&self->low_ammo_scale, 1);
    keyframes_set_running(&self->low_ammo_scale, 0);

    self->bolt_count = g_player_bolts;
    self->ammo_timer = 0;
    self->ammo_hidden = -1;
    self->bolt_timer = 0;
    self->bolts_hidden = -1;
    self->ring_timer = 0;
    self->ring_hidden = -1;
    hud_set_counts_other_items(self, 0);
    self->other_item_count = save_count_items_above_baseline();
}
