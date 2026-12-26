#include "common.h"
#include "structs/ui_pal.h"


extern int *widget_get_colors(unsigned char *field);

/* Returns the alpha byte (top 8 bits) of a menu label's color. (PAL) */
unsigned int hud_get_ring_icon_alpha_pal(UiHud *owner)
{
    unsigned int address = (unsigned int)widget_get_colors(owner->ring_slots);
    return *(unsigned int *)address & 0xff000000u;
}


extern void icon_set(char *, int, int);

/* Stores the screen mode and sets the widget icon to match it. (PAL) */
void hud_set_counts_other_items_pal(UiHud *self, int mode)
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

/* Stores a value and, if its flag is set, clears it and resets the screen widgets. (PAL) */
void hud_show_ammo_pal(UiHud *menu, void *data, int value)
{
    menu->ammo_timer = value;
    if (menu->ammo_hidden != 0) {
        menu->ammo_hidden = 0;
        F72a1dff5_FUN_00349AB8(&menu->ammo_panel_morph, 0);
        F72a1dff5_FUN_00349AB8(&menu->ammo_frame_morph, 0);
        F72a1dff5_FUN_00349AB8(&menu->ammo_label_morph, 0);
        F72a1dff5_FUN_00349630(&menu->ammo_bar_fade, 1);
        F72a1dff5_FUN_00349AB8(&menu->weapon_icon_morph, 0);
        F72a1dff5_FUN_00336920(&menu->weapon_icon, data, 0);
    }
    if (menu->has_fixed_weapon != 0) {
        F72a1dff5_FUN_00336920(&menu->weapon_icon, data, 0);
    }
}


extern void F01bd4546_FUN_00335E68(char *p, int v);
extern void F01bd4546_FUN_00349630(char *p, int v);
extern void F01bd4546_FUN_00349678(char *p, float v);

/* Stores a value and, if its flag is set, clears it and restarts the six slot fades (PAL timings). (PAL) */
void hud_show_ring_pal(UiHud *menu, int value)
{
    UiKeyframes *slot_1;
    UiKeyframes *slot_2;
    UiKeyframes *slot_3;
    UiKeyframes *slot_4;
    UiKeyframes *slot_5;
    UiKeyframes *slot_6;

    menu->ring_timer = value;
    if (menu->ring_hidden != 0) {
        menu->ring_hidden = 0;
        F01bd4546_FUN_00335E68(&menu->ring_cursor, 0);
        slot_1 = &menu->ring_slot_fade;
        slot_2 = &menu->ring_slot_scale;
        slot_3 = &menu->ring_frame_fade;
        slot_4 = &menu->ring_frame_scale;
        slot_5 = &menu->ring_icon_fade;
        slot_6 = &menu->ring_show;
        F01bd4546_FUN_00349630(slot_1, 1);
        F01bd4546_FUN_00349630(slot_2, 1);
        F01bd4546_FUN_00349630(slot_3, 1);
        F01bd4546_FUN_00349630(slot_4, 1);
        F01bd4546_FUN_00349630(slot_5, 1);
        F01bd4546_FUN_00349630(slot_6, 1);
        F01bd4546_FUN_00349678(slot_1, *(s32 *)0x1A7C18 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(slot_2, *(s32 *)0x1A7C18 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(slot_3, *(s32 *)0x1A7C18 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(slot_4, *(s32 *)0x1A7C18 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(slot_5, *(s32 *)0x1A7C18 ? 0.14f : 0.116666675f);
        F01bd4546_FUN_00349678(slot_6, *(s32 *)0x1A7C18 ? 0.14f : 0.116666675f);
    }
}


extern int math_ping_pong_blend_values_pal(int, int, int, int, int);
extern void widget_set_visible(void *, int);
extern int g_menu_input_flags;
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);
extern float *sprite_get_frame(void *);
extern void widget_set_visible(void *, int);

/* Sets a label widget's pulsing color, value and visibility. */
void hud_select_ring_slot_pal(UiHud *object, int enabled, float value)
{
    int *result;
    UiSprite *child;
    if (g_menu_input_flags & 0xF000)
        math_ping_pong_blend_values_pal(0, 0, 1, 0, 1);
    child = &object->ring_cursor;
    result = (int *)widget_get_colors((unsigned char *)child);
    *result = math_ping_pong_blend_values_pal(0x60442D00, 0x70FFFEED, 20, 0, 0);
    *sprite_get_frame(child) = value;
    widget_set_visible(child, enabled);
}


extern void F076896f4_FUN_00349AB8(void *, int);

/* Stores a value and, if its flag is set, clears it and restarts four widgets' fades. (PAL) */
void hud_show_bolts_pal(UiHud *self, int value)
{
    self->bolt_timer = value;
    if (self->bolts_hidden != 0) {
        self->bolts_hidden = 0;
        F076896f4_FUN_00349AB8(&self->bolt_panel_morph, 0);
        F076896f4_FUN_00349AB8(&self->bolt_frame_morph, 0);
        F076896f4_FUN_00349AB8(&self->bolt_label_morph, 0);
        F076896f4_FUN_00349AB8(&self->bolt_icon_morph, 0);
    }
}



extern void *bar_construct(void *p);
extern s32 hud_construct_pal(void *p);
extern void *icon_construct(void *p);
extern void *text_panel_shutdown(void *p);

/* walks 26 consecutive 72-byte records calling one leaf per record, then calls four more leaves on fixed offsets of the same object and returns the object pointer */
unsigned char *hud_parts_construct_pal(UiHudParts *menu)
{
    unsigned char *slot;
    int i;

    for (i = 25, slot = menu; i != -1; i--) {
        bar_construct(slot);
        slot += 72;
    }
    bar_construct(&menu->extra_bar);
    hud_construct_pal(&menu->hud);
    icon_construct(&menu->icon);
    text_panel_shutdown(&menu->help_box);
    text_panel_shutdown(&menu->message_box);
    return menu;
}

