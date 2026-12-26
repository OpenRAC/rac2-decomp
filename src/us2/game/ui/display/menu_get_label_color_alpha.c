#include "common.h"
#include "structs/ui_us2.h"


extern int *widget_get_colors(unsigned char *field);

/* Returns the alpha byte of the HUD label's color (the label at +0x378). */
unsigned int hud_get_ring_icon_alpha_us2(UiHud *owner)
{
    unsigned int color_address = (unsigned int)widget_get_colors(owner->ring_slots);
    return *(unsigned int *)color_address & 0xff000000u;
}


extern void icon_set(char *, int, int);

/* Stores the screen mode and shows the matching icon on the second widget. */
void hud_set_counts_other_items_us2(UiHud *self, int mode)
{
    self->counts_other_items = mode;
    switch (mode) {
    case 0:
        icon_set(&self->bolt_icon, 0x7567, 0);
        break;
    case 1:
        icon_set(&self->bolt_icon, 0xEAA2, 0);
        break;
    }
}


extern void F72a1dff5_FUN_00349AB8(char *p, int a);
extern void F72a1dff5_FUN_00349630(char *p, int a);
extern void F72a1dff5_FUN_00336920(char *p, void *b, int c);

/* Stores a value and, if the fade flag is set, clears it and restarts the HUD fades. */
void hud_show_ammo_us2(UiHud *hud, void *item, int value)
{
    hud->ammo_timer = value;
    if (hud->ammo_hidden != 0) {
        hud->ammo_hidden = 0;
        F72a1dff5_FUN_00349AB8(&hud->ammo_panel_morph, 0);
        F72a1dff5_FUN_00349AB8(&hud->ammo_frame_morph, 0);
        F72a1dff5_FUN_00349AB8(&hud->ammo_label_morph, 0);
        F72a1dff5_FUN_00349630(&hud->ammo_bar_fade, 1);
        F72a1dff5_FUN_00349AB8(&hud->weapon_icon_morph, 0);
        F72a1dff5_FUN_00336920(&hud->weapon_icon, item, 0);
    }
    if (hud->has_fixed_weapon != 0) {
        F72a1dff5_FUN_00336920(&hud->weapon_icon, item, 0);
    }
}


extern void F01bd4546_FUN_00335E68(char *p, int v);
extern void F01bd4546_FUN_00349630(char *p, int v);
extern void F01bd4546_FUN_00349678(char *p, float v);

/* Stores a value and, if the fade flag is set, clears it and restarts six fading widgets at the PAL/NTSC speed. */
void hud_show_ring_us2(UiHud *hud, int value)
{
    UiKeyframes *widget_0;
    UiKeyframes *widget_1;
    UiKeyframes *widget_2;
    UiKeyframes *widget_3;
    UiKeyframes *widget_4;
    UiKeyframes *widget_5;

    hud->ring_timer = value;
    if (hud->ring_hidden != 0) {
        hud->ring_hidden = 0;
        F01bd4546_FUN_00335E68(&hud->ring_cursor, 0);
        widget_0 = &hud->ring_slot_fade;
        widget_1 = &hud->ring_slot_scale;
        widget_2 = &hud->ring_frame_fade;
        widget_3 = &hud->ring_frame_scale;
        widget_4 = &hud->ring_icon_fade;
        widget_5 = &hud->ring_show;
        F01bd4546_FUN_00349630(widget_0, 1);
        F01bd4546_FUN_00349630(widget_1, 1);
        F01bd4546_FUN_00349630(widget_2, 1);
        F01bd4546_FUN_00349630(widget_3, 1);
        F01bd4546_FUN_00349630(widget_4, 1);
        F01bd4546_FUN_00349630(widget_5, 1);
        F01bd4546_FUN_00349678(widget_0, *(s32 *)0x1A7B98 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(widget_1, *(s32 *)0x1A7B98 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(widget_2, *(s32 *)0x1A7B98 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(widget_3, *(s32 *)0x1A7B98 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(widget_4, *(s32 *)0x1A7B98 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(widget_5, *(s32 *)0x1A7B98 ? 0.14f : 0.116666675f);
    }
}


extern int math_ping_pong_blend_values(int, int, int, int, int);
extern void widget_set_visible(void *, int);
extern int g_menu_input_flags;
extern int math_ping_pong_blend_values(int, int, int, int, int);
extern float *sprite_get_frame(void *);
extern void widget_set_visible(void *, int);

/* Shows the colored label with a pulsing color and the given value; any d-pad input restarts the pulse. */
void hud_select_ring_slot_us2(UiHud *object, int visible, float value)
{
    int *color;
    UiSprite *label;
    if (g_menu_input_flags & 0xF000)
        math_ping_pong_blend_values(0, 0, 1, 0, 1);
    label = &object->ring_cursor;
    color = (int *)widget_get_colors((unsigned char *)label);
    *color = math_ping_pong_blend_values(0x60442D00, 0x70FFFEED, 20, 0, 0);
    *sprite_get_frame(label) = value;
    widget_set_visible(label, visible);
}


extern void F076896f4_FUN_00349AB8(void *, int);

/* Stores a value and, if the fade flag is set, clears it and restarts four fading widgets. */
void hud_show_bolts_us2(UiHud *hud, int value)
{
    hud->bolt_timer = value;
    if (hud->bolts_hidden != 0) {
        hud->bolts_hidden = 0;
        F076896f4_FUN_00349AB8(&hud->bolt_panel_morph, 0);
        F076896f4_FUN_00349AB8(&hud->bolt_frame_morph, 0);
        F076896f4_FUN_00349AB8(&hud->bolt_label_morph, 0);
        F076896f4_FUN_00349AB8(&hud->bolt_icon_morph, 0);
    }
}




extern void *bar_construct(void *p);
extern s32 hud_construct_us2(void *p);
extern void *icon_construct(void *p);
extern void *text_panel_shutdown(void *p);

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

