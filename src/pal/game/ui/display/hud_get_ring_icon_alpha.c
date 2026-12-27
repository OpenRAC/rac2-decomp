#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/text.h"

/* Returns the alpha byte (top 8 bits) of a menu label's color. (PAL) */
unsigned int hud_get_ring_icon_alpha_pal(UiHud *screen)
{
    unsigned int address = (unsigned int)widget_get_colors(screen->ring_slots);
    return *(unsigned int *)address & 0xff000000;
}

/* Stores the screen mode and sets the widget icon to match it. (PAL) */
void hud_set_counts_other_items_pal(UiHud *screen, int mode)
{
    screen->counts_other_items = mode;
    switch (mode) {
    case 0:
        icon_set(&screen->bolt_icon, 0x7567, 0);
        break;
    case 1:
        icon_set(&screen->bolt_icon, 0xEAA2, 0);
        break;
    }
}


/* Stores a value and, if its flag is set, clears it and resets the screen widgets. (PAL) */
void hud_show_ammo_pal(UiHud *screen, void *sound, int value)
{
    screen->ammo_timer = value;
    if (screen->ammo_hidden != 0) {
        screen->ammo_hidden = 0;
        morph_start_forward(&screen->ammo_panel_morph, 0);
        morph_start_forward(&screen->ammo_frame_morph, 0);
        morph_start_forward(&screen->ammo_label_morph, 0);
        keyframes_start(&screen->ammo_bar_fade, 1);
        morph_start_forward(&screen->weapon_icon_morph, 0);
        icon_set(&screen->weapon_icon, sound, 0);
    }
    if (screen->has_fixed_weapon != 0) {
        icon_set(&screen->weapon_icon, sound, 0);
    }
}


/* Stores a value and, if its flag is set, clears it and restarts the six slot fades (PAL timings). (PAL) */
void hud_show_ring_pal(UiHud *screen, int value)
{
    UiKeyframes *fade1;
    UiKeyframes *fade2;
    UiKeyframes *fade3;
    UiKeyframes *fade4;
    UiKeyframes *fade5;
    UiKeyframes *fade6;

    screen->ring_timer = value;
    if (screen->ring_hidden != 0) {
        screen->ring_hidden = 0;
        widget_set_visible(&screen->ring_cursor, 0);
        fade1 = &screen->ring_slot_fade;
        fade2 = &screen->ring_slot_scale;
        fade3 = &screen->ring_frame_fade;
        fade4 = &screen->ring_frame_scale;
        fade5 = &screen->ring_icon_fade;
        fade6 = &screen->ring_show;
        keyframes_start(fade1, 1);
        keyframes_start(fade2, 1);
        keyframes_start(fade3, 1);
        keyframes_start(fade4, 1);
        keyframes_start(fade5, 1);
        keyframes_start(fade6, 1);
        keyframes_set_speed(fade1, *(s32 *)0x1A7C18 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade2, *(s32 *)0x1A7C18 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade3, *(s32 *)0x1A7C18 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade4, *(s32 *)0x1A7C18 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade5, *(s32 *)0x1A7C18 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade6, *(s32 *)0x1A7C18 ? 0.14f : PER_SEC(7));
    }
}

extern int math_ping_pong_blend_values_pal(int, int, int, int, int);
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);
extern float *sprite_get_frame(void *);

/* Sets a label widget's pulsing color, value and visibility. */
void hud_select_ring_slot_pal(UiHud *screen, int text, float value)
{
    int *color;
    UiSprite *label;
    if (g_pad_state.pressed_unmasked & PAD_DIRECTIONS)
        math_ping_pong_blend_values_pal(0, 0, 1, 0, 1);
    label = &screen->ring_cursor;
    color = (int *)widget_get_colors((unsigned char *)label);
    *color = math_ping_pong_blend_values_pal(0x60442D00, 0x70FFFEED, 20, 0, 0);
    *sprite_get_frame(label) = value;
    widget_set_visible(label, text);
}


/* Stores a value and, if its flag is set, clears it and restarts four widgets' fades. (PAL) */
void hud_show_bolts_pal(UiHud *screen, int value)
{
    screen->bolt_timer = value;
    if (screen->bolts_hidden != 0) {
        screen->bolts_hidden = 0;
        morph_start_forward(&screen->bolt_panel_morph, 0);
        morph_start_forward(&screen->bolt_frame_morph, 0);
        morph_start_forward(&screen->bolt_label_morph, 0);
        morph_start_forward(&screen->bolt_icon_morph, 0);
    }
}

extern s32 hud_construct_pal(void *p);

/* walks 26 consecutive 72-byte records calling one leaf per record, then calls four more leaves on fixed offsets of the same object and returns the object pointer */
unsigned char *hud_parts_construct_pal(UiHudParts *parts)
{
    unsigned char *item;
    int i;

    for (i = 25, item = parts; i != -1; i--) {
        bar_construct(item);
        item += 72;
    }
    bar_construct(&parts->extra_bar);
    hud_construct_pal(&parts->hud);
    icon_construct(&parts->icon);
    text_panel_shutdown(&parts->help_box);
    text_panel_shutdown(&parts->message_box);
    return parts;
}
