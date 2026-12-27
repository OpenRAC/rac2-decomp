#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/text.h"

/* Returns the alpha byte of the HUD label's color (the label at +0x378). */
unsigned int hud_get_ring_icon_alpha_us2(UiHud *screen)
{
    unsigned int address = (unsigned int)widget_get_colors(screen->ring_slots);
    return *(unsigned int *)address & 0xff000000;
}

/* Stores the screen mode and shows the matching icon on the second widget. */
void hud_set_counts_other_items_us2(UiHud *screen, int mode)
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


/* Stores a value and, if the fade flag is set, clears it and restarts the HUD fades. */
void hud_show_ammo_us2(UiHud *screen, void *sound, int value)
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


/* Stores a value and, if the fade flag is set, clears it and restarts six fading widgets at the PAL/NTSC speed. */
void hud_show_ring_us2(UiHud *screen, int value)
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
        keyframes_set_speed(fade1, *(s32 *)0x1A7B98 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade2, *(s32 *)0x1A7B98 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade3, *(s32 *)0x1A7B98 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade4, *(s32 *)0x1A7B98 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade5, *(s32 *)0x1A7B98 ? 0.14f : PER_SEC(7));
        keyframes_set_speed(fade6, *(s32 *)0x1A7B98 ? 0.14f : PER_SEC(7));
    }
}

extern float *sprite_get_frame(void *);

/* Shows the colored label with a pulsing color and the given value; any d-pad input restarts the pulse. */
void hud_select_ring_slot_us2(UiHud *screen, int text, float value)
{
    int *color;
    UiSprite *label;
    if (g_pad_state.pressed_unmasked & PAD_DIRECTIONS)
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    label = &screen->ring_cursor;
    color = (int *)widget_get_colors((unsigned char *)label);
    *color = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    *sprite_get_frame(label) = value;
    widget_set_visible(label, text);
}


/* Stores a value and, if the fade flag is set, clears it and restarts four fading widgets. */
void hud_show_bolts_us2(UiHud *screen, int value)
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

extern s32 hud_construct_us2(void *p);

/* walks 26 consecutive 72-byte records calling one leaf per record, then calls four more leaves on fixed offsets of the same object and returns the object pointer */
/* Constructs the HUD's 26 widget records and its other parts, and returns the HUD. */
unsigned char *hud_item_panel_construct_us2(UiHudParts *hud)
{
    unsigned char *widget;
    int i;

    for (i = 25, widget = hud; i != -1; i--) {
        bar_construct(widget);
        widget += 72;
    }
    bar_construct(&hud->extra_bar);
    hud_construct_us2(&hud->hud);
    icon_construct(&hud->icon);
    text_panel_shutdown(&hud->help_box);
    text_panel_shutdown(&hud->message_box);
    return hud;
}
