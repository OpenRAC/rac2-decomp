#include "common.h"
#include "game/particles.h"
#include "game/ui.h"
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
#include "structs/ui_us2.h"

/* hud_construct_pal, the PAL copy of hud_construct: the same C, where the members after +0x100 move
 * and the spilled pointers take their stack slots in a different declaration order. */

extern void *object_init_type_pointer();
extern u8 *keyframes_construct();
extern u8 *morph_construct();
extern char *meter_construct();

extern s8 g_meter_vtable_a[];
extern s8 g_meter_vtable_b[];
/* Builds the empty HUD object: starts every text, sprite, meter and animation part so the HUD can be filled in later (PAL: same as hud_construct_us2, with a different layout after +0x100). */
s32 hud_construct_us2(UiHud *hud) {
    UiMorph *fade11F4;
    UiMorph *fade131C;
    s32 link1444;
    UiKeyframes *anim_e0_c;
    s32 link1448;
    UiMorph *fade_fb0;
    UiKeyframes *anim144C;
    UiKeyframes *anim10D8;
    UiKeyframes *anim_e94;
    UiKeyframes *anim14D4;
    UiMorph *fade1160;
    UiMorph *fade1288;
    UiMorph *fade13B0;
    UiMorph *fade_f1_c;
    UiMorph *fade1044;
    s32 slot_ptr;
    s32 icon_ptr;
    s32 slot_left;
    s32 icon_left;

    slot_left = 7;
    slot_ptr = (int)hud->ring_slots;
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
        slot_left -= 1;
        sprite_construct(slot_ptr);
        slot_ptr += 0x4C;
    } while (slot_left != -1);
    icon_ptr = (int)hud->ring_icons;
    sprite_construct(&hud->ring_cursor);
    icon_left = 7;
    anim_e0_c = &hud->ring_icon_fade;
    anim_e94 = &hud->ring_show;
    fade_f1_c = &hud->ammo_panel_morph;
    fade_fb0 = &hud->ammo_frame_morph;
    fade1044 = &hud->ammo_label_morph;
    anim10D8 = &hud->ammo_bar_fade;
    fade1160 = &hud->weapon_icon_morph;
    fade11F4 = &hud->bolt_panel_morph;
    fade1288 = &hud->bolt_frame_morph;
    fade131C = &hud->bolt_label_morph;
    fade13B0 = &hud->bolt_icon_morph;
    link1444 = (int)&hud->float_setter;
    link1448 = (int)&hud->color_setter;
    anim144C = &hud->low_ammo_color;
    anim14D4 = &hud->low_ammo_scale;
    do {
        icon_left -= 1;
        icon_construct(icon_ptr);
        icon_ptr += 0x3C;
    } while (icon_left != -1);
    meter_construct(&hud->meter);
    keyframes_construct(&hud->ring_slot_fade);
    keyframes_construct(&hud->ring_slot_scale);
    keyframes_construct(&hud->ring_frame_fade);
    keyframes_construct(&hud->ring_frame_scale);
    keyframes_construct(anim_e0_c);
    keyframes_construct(anim_e94);
    morph_construct(fade_f1_c);
    morph_construct(fade_fb0);
    morph_construct(fade1044);
    keyframes_construct(anim10D8);
    morph_construct(fade1160);
    morph_construct(fade11F4);
    morph_construct(fade1288);
    morph_construct(fade131C);
    morph_construct(fade13B0);
    object_init_type_pointer(link1444);
    ((s32)hud->float_setter) = ((s32)g_meter_vtable_a);
    object_init_type_pointer(link1448);
    ((s32)hud->color_setter) = ((s32)g_meter_vtable_b);
    keyframes_construct(anim144C);
    keyframes_construct(anim14D4);
    return hud;
}
