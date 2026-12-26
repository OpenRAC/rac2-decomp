#include "names.h"
/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "common.h"
#include "structs/ui_us2.h"

/* func_PAL_0034D238, the PAL copy of func_0034B070: the same C, where the members after +0x100 move
 * and the spilled pointers take their stack slots in a different declaration order. */

extern void *object_init_type_pointer();
extern void *sprite_construct();
extern void *icon_construct();
extern char *label_construct();
extern u8 *keyframes_construct();
extern u8 *morph_construct();
extern char *meter_construct();

extern s8 g_meter_vtable_a[];
extern s8 g_meter_vtable_b[];
/* Builds the empty HUD object: starts every text, sprite, meter and animation part so the HUD can be filled in later (PAL: same as hud_construct_us2, with a different layout after +0x100). */
s32 hud_construct_us2(UiHud *hud) {
    UiMorph *part_1214;
    UiMorph *part_133c;
    s32 part_1464;
    UiKeyframes *part_e2c;
    s32 part_1468;
    UiMorph *part_fd0;
    UiKeyframes *part_146c;
    UiKeyframes *part_10f8;
    UiKeyframes *part_eb4;
    UiKeyframes *part_14f4;
    UiMorph *part_1180;
    UiMorph *part_12a8;
    UiMorph *part_13d0;
    UiMorph *part_f3c;
    UiMorph *part_1064;
    s32 text_ptr;
    s32 sprite_ptr;
    s32 text_count;
    s32 sprite_count;

    text_count = 7;
    text_ptr = (int)hud->ring_slots;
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
        text_count -= 1;
        sprite_construct(text_ptr);
        text_ptr += 0x4C;
    } while (text_count != -1);
    sprite_ptr = (int)hud->ring_icons;
    sprite_construct(&hud->ring_cursor);
    sprite_count = 7;
    part_e2c = &hud->ring_icon_fade;
    part_eb4 = &hud->ring_show;
    part_f3c = &hud->ammo_panel_morph;
    part_fd0 = &hud->ammo_frame_morph;
    part_1064 = &hud->ammo_label_morph;
    part_10f8 = &hud->ammo_bar_fade;
    part_1180 = &hud->weapon_icon_morph;
    part_1214 = &hud->bolt_panel_morph;
    part_12a8 = &hud->bolt_frame_morph;
    part_133c = &hud->bolt_label_morph;
    part_13d0 = &hud->bolt_icon_morph;
    part_1464 = (int)&hud->float_setter;
    part_1468 = (int)&hud->color_setter;
    part_146c = &hud->low_ammo_color;
    part_14f4 = &hud->low_ammo_scale;
    do {
        sprite_count -= 1;
        icon_construct(sprite_ptr);
        sprite_ptr += 0x3C;
    } while (sprite_count != -1);
    meter_construct(&hud->meter);
    keyframes_construct(&hud->ring_slot_fade);
    keyframes_construct(&hud->ring_slot_scale);
    keyframes_construct(&hud->ring_frame_fade);
    keyframes_construct(&hud->ring_frame_scale);
    keyframes_construct(part_e2c);
    keyframes_construct(part_eb4);
    morph_construct(part_f3c);
    morph_construct(part_fd0);
    morph_construct(part_1064);
    keyframes_construct(part_10f8);
    morph_construct(part_1180);
    morph_construct(part_1214);
    morph_construct(part_12a8);
    morph_construct(part_133c);
    morph_construct(part_13d0);
    object_init_type_pointer(part_1464);
    ((s32)hud->float_setter) = ((s32)g_meter_vtable_a);
    object_init_type_pointer(part_1468);
    ((s32)hud->color_setter) = ((s32)g_meter_vtable_b);
    keyframes_construct(part_146c);
    keyframes_construct(part_14f4);
    return hud;
}
