#include "names.h"
/* func_US2_0034BDB0, the USA v2.00 copy of func_0034B070: the same C, where the
 * object's fields sit 0x10 and 0x20 further along. */
#include "common.h"
#include "structs/ui_us2.h"

extern void *object_init_type_pointer();
extern void *sprite_construct();
extern void *icon_construct();
extern char *label_construct();
extern u8 *keyframes_construct();
extern u8 *morph_construct();
extern char *meter_construct();

extern s8 g_meter_vtable_a[];
extern s8 g_meter_vtable_b[];
/* Constructs all of the HUD's sub widgets (labels, icons, fades, meters), clears the effect tables and returns
   the HUD. (USA v2.00) */
s32 hud_construct_us2(UiHud *hud) {
    UiMorph *effect_1214;
    UiMorph *effect_133c;
    s32 vtable_slot_a;
    UiKeyframes *words_e2c;
    s32 vtable_slot_b;
    UiMorph *effect_fd0;
    UiKeyframes *words_146c;
    UiKeyframes *words_10f8;
    UiKeyframes *words_eb4;
    UiKeyframes *words_14f4;
    UiMorph *effect_1180;
    UiMorph *effect_12a8;
    UiMorph *effect_13d0;
    UiMorph *effect_f3c;
    UiMorph *effect_1064;
    s32 label_ptr;
    s32 icon_ptr;
    s32 label_count;
    s32 icon_count;

    label_count = 7;
    label_ptr = (int)hud->ring_slots;
    sprite_construct(&hud->ammo_panel);
    sprite_construct(&hud->ammo_frame);
    sprite_construct(&hud->ammo_bar);
    label_construct(&hud->ammo_label);
    icon_construct(&hud->weapon_icon);
    sprite_construct(&hud->bolt_panel);
    sprite_construct(&hud->bolt_frame);
    label_construct(&hud->bolt_label);
    icon_construct(&hud->bolt_icon);
    sprite_construct(&hud->ring_back);
    sprite_construct(&hud->ring_frame);
    do {
        label_count -= 1;
        sprite_construct(label_ptr);
        label_ptr += 0x4C;
    } while (label_count != -1);
    icon_ptr = (int)hud->ring_icons;
    sprite_construct(&hud->ring_cursor);
    icon_count = 7;
    words_e2c = &hud->ring_icon_fade;
    words_eb4 = &hud->ring_show;
    effect_f3c = &hud->ammo_panel_morph;
    effect_fd0 = &hud->ammo_frame_morph;
    effect_1064 = &hud->ammo_label_morph;
    words_10f8 = &hud->ammo_bar_fade;
    effect_1180 = &hud->weapon_icon_morph;
    effect_1214 = &hud->bolt_panel_morph;
    effect_12a8 = &hud->bolt_frame_morph;
    effect_133c = &hud->bolt_label_morph;
    effect_13d0 = &hud->bolt_icon_morph;
    vtable_slot_a = (int)&hud->float_setter;
    vtable_slot_b = (int)&hud->color_setter;
    words_146c = &hud->low_ammo_color;
    words_14f4 = &hud->low_ammo_scale;
    do {
        icon_count -= 1;
        icon_construct(icon_ptr);
        icon_ptr += 0x3C;
    } while (icon_count != -1);
    meter_construct(&hud->meter);
    keyframes_construct(&hud->ring_slot_fade);
    keyframes_construct(&hud->ring_slot_scale);
    keyframes_construct(&hud->ring_frame_fade);
    keyframes_construct(&hud->ring_frame_scale);
    keyframes_construct(words_e2c);
    keyframes_construct(words_eb4);
    morph_construct(effect_f3c);
    morph_construct(effect_fd0);
    morph_construct(effect_1064);
    keyframes_construct(words_10f8);
    morph_construct(effect_1180);
    morph_construct(effect_1214);
    morph_construct(effect_12a8);
    morph_construct(effect_133c);
    morph_construct(effect_13d0);
    object_init_type_pointer(vtable_slot_a);
    ((s32)hud->float_setter) = ((s32)g_meter_vtable_a);
    object_init_type_pointer(vtable_slot_b);
    ((s32)hud->color_setter) = ((s32)g_meter_vtable_b);
    keyframes_construct(words_146c);
    keyframes_construct(words_14f4);
    return hud;
}
