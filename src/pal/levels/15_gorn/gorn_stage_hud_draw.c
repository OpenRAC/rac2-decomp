/* func_PAL_L15_004334B0, the PAL copy of func_L15_0042E1B0: the same C, where rename func_L15_00431590 becomes func_PAL_L15_004371B0; rename func_002ED578 becomes func_PAL_002EE490; rename func_L05_003263F8 becomes func_PAL_L05_00328198; rename func_L00_0030CF60 becomes func_PAL_0029C7F0. */
#include "common.h"

/* func_PAL_L15_004334B0 (DrawGornStageHud): the Gorn stage HUD, ported from func_L10_00421790
   (L10_00421790-g8.c). The mission text for the current stage, the ship's health and ammo bars,
   the weapon icons and the three corner sprites.

   Every text and sprite label y goes through label_y, the HUD label idiom (see its comment). Its tests
   have no effect on the result and leave no instruction, but retail shows them: after each y
   conversion retail ends a block (the x and y conversions are made before it, the remaining draw
   arguments after it), and the display-mode compare holds the 1 that is set up at entry. */

typedef struct { u8 bytes[16]; } Block;

typedef struct {
    s32 active;
    u8 pad04[8];
    s32 maxLevel;
    s32 maxAmmo;
    s32 value;
    u8 pad18[4];
    s16 icon;
    u8 pad1E[10];
} HudWeapon;

typedef struct {
    u8 pad00[0x10];
    s32 count;
    u8 pad14[0x14];
    s32 health;
} HudMissionState;

/* The HUD object's variables: the health bar blinks while health is low. */
typedef struct {
    u8 pad00[0x34];
    s32 blinkTimer;
    s32 blinkOn;
} HudBlinkVars;

extern u8 *g_gorn_hud_moby __attribute__((sda));
extern s32 g_challenge_menu_choice __attribute__((sda));
extern s32 g_gorn_hud_text_x __attribute__((sda));
extern s32 g_gorn_hud_icon_x __attribute__((sda));
extern s32 g_gorn_weapon_slot_index __attribute__((sda));
extern s32 g_gorn_course_miss_count __attribute__((sda));
extern void *g_label_sprite_a __attribute__((sda));
extern void *g_label_sprite_b __attribute__((sda));
extern void *g_label_sprite_c __attribute__((sda));
extern void *g_label_sprite_d __attribute__((sda));
extern void *g_label_sprite_e __attribute__((sda));
extern void *g_label_sprite_f __attribute__((sda));
extern u8 *g_challenge_menu_data MACRO_ADDR;
extern s32 g_gorn_hud_text_y MACRO_ADDR;
extern s32 g_gorn_hud_icon_y MACRO_ADDR;
extern f32 g_screen_l15_scale;
extern s32 g_screen_l15_mode MACRO_ADDR;
extern s32 g_screen_width MACRO_ADDR;
extern s32 g_gorn_course_timer MACRO_ADDR;
extern HudMissionState g_gorn_challenge_vars;
extern f32 g_label_offset_x, g_label_offset_y;
extern char g_str_gorn_label_count[], g_str_gorn_label_time[], g_str_gorn_label_value[];
extern Block g_gorn_hud_color_a, g_gorn_hud_color_b, g_gorn_hud_color_c;
extern HudWeapon g_weapon_l15_table[];

extern void gorn_hud_draw_sprites_pal(s32, s32, s32, s32);
extern void *level_find_object_by_class_id(s32);
extern s32 group_count_alive(void *);
extern s32 CountActiveLinkedListObjects(void *);
extern char *GetLocalizedString(s32);
extern s32 sprintf(char *, char *, ...);
extern void text_draw_medium(s32, s32, u64, char *, s32);
extern s32 fast_dec_word_timer(s32 *);
extern void math_split_time_into_parts_pal(s32, s32 *, s32 *, s32 *);
extern void *image_table_find(void *, s32);
extern f32 IntToFloat(s32);
/* (sprite, x, y, color, scale, angle): the EE passes the integer and float arguments in their own
   register banks. */
extern void gfx_draw_scaled_object(void *, f32, f32, s32, f32, f32);
extern s32 table_find_last_used_entry(s32);
extern s32 FastTweenColor(u32, u32, f32);
extern void gfx_draw_screen_rectangle(s32, s32, s32, s32, s32, u32 *);
extern int GetIconFrame(s32, s32);
extern void hud_draw_sprite_gradient(void *, s32, s32, s32, s32, Block *);
extern void text_draw_small(s32, s32, u64, char *, s32);
extern void level_set_counter_plus_one_pal(s32);
extern s32 level_lookup_step_table(void);
extern void menu_draw_top_panel_pal(void), hud_draw_object_markers(void);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_screen_l15_scale + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

/* label_y, the HUD label idiom for text and sprite label y coordinates (accepted 7 November 2026; one
   shared definition, `active` the literal 1 at every call). Its tests do not change the result: flow
   deletes their stores and jump2 their jumps, but only after allocation and both scheduling passes,
   which see the block they end. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_screen_l15_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
    void *copy;

    if (mode == active)
        scaled = scale;
    if (handle != 0)
        scaled = scale;
    copy = handle;
    if (copy != 0)
        scaled = half;
    return result;
}

s32 gorn_stage_hud_draw_pal(void) {
    char text[128];
    char *label;
    u32 colors[2], colors2[2];
    Block color_a, color_b, color_c;
    s32 minutes, seconds, hundredths, weapon_index, new_slot, color, text_x;
    HudBlinkVars *data = *(HudBlinkVars **)(g_gorn_hud_moby + 0x68);
    f32 x, y, ratio, bar_end, bar_start, bar_length, fill, bar_color;
    void *sprite0, *sprite2;

    switch (g_challenge_menu_choice) {
    case 0: {
        s32 text_x2;

        gorn_hud_draw_sprites_pal(0, 1, 0, 1);
        label = GetLocalizedString(0x10e9);
        sprintf(text, g_str_gorn_label_count, label, group_count_alive(level_find_object_by_class_id(0x1211)));
        text_x2 = g_gorn_hud_text_x - 60;
        text_draw_medium(text_x2, label_y((void *)text_x2, g_gorn_hud_text_y - 8, g_screen_l15_scale, 0.5f, 1), 0x80808080, text, 128);
        break;
    }
    case 1: {
        s32 text_x2;

        gorn_hud_draw_sprites_pal(0, 1, 0, 1);
        label = GetLocalizedString(0x10e9);
        sprintf(text, g_str_gorn_label_count, label, g_gorn_challenge_vars.count);
        text_x2 = g_gorn_hud_text_x - 60;
        text_draw_medium(text_x2, label_y((void *)text_x2, g_gorn_hud_text_y - 8, g_screen_l15_scale, 0.5f, 1), 0x80808080, text, 128);
        break;
    }
    case 2: {
        s32 text_x2;

        gorn_hud_draw_sprites_pal(0, 1, 0, 1);
        label = GetLocalizedString(0x10e9);
        sprintf(text, g_str_gorn_label_count, label, CountActiveLinkedListObjects(level_find_object_by_class_id(0x1211)));
        text_x2 = g_gorn_hud_text_x - 60;
        text_draw_medium(text_x2, label_y((void *)text_x2, g_gorn_hud_text_y - 8, g_screen_l15_scale, 0.5f, 1), 0x80808080, text, 128);
        break;
    }
    case 3: {
        f32 half = 0.5f;
        s32 text_x2;

        gorn_hud_draw_sprites_pal(1, 1, 0, 1);
        label = GetLocalizedString(0x10ef);
        sprintf(text, g_str_gorn_label_count, label, g_gorn_course_miss_count);
        text_x = g_gorn_hud_text_x - 60;
        text_draw_medium(text_x, label_y((void *)text_x, g_gorn_hud_text_y - 8, g_screen_l15_scale, half, 1), 0x80808080, text, 128);
        math_split_time_into_parts_pal(g_gorn_course_timer, &minutes, &seconds, &hundredths);
        label = GetLocalizedString(0xea8);
        sprintf(text, g_str_gorn_label_time, label, minutes, seconds, hundredths);
        text_x2 = g_gorn_hud_icon_x - 80;
        text_draw_medium(text_x2, label_y((void *)text_x2, g_gorn_hud_icon_y - 8, g_screen_l15_scale, half, 1), 0x80808080, text, 128);
        break;
    }
    }

    if (g_challenge_menu_data) {
        g_label_sprite_a = image_table_find(g_challenge_menu_data + 0x8710, 128);
        g_label_sprite_b = image_table_find(g_challenge_menu_data + 0x8710, 129);
        g_label_sprite_c = image_table_find(g_challenge_menu_data + 0x8710, 130);
        g_label_sprite_d = image_table_find(g_challenge_menu_data + 0x8710, 131);
        g_label_sprite_e = image_table_find(g_challenge_menu_data + 0x8710, 132);
        g_label_sprite_f = image_table_find(g_challenge_menu_data + 0x8710, 133);
        x = IntToFloat(g_screen_width) * 0.5f;
        y = screen_coord(g_screen_l15_mode, 200.0f, 4.0f);
        gfx_draw_scaled_object(g_label_sprite_a, x, y, 0x60442d00, 1.0f, 0.0f);
        gfx_draw_scaled_object(g_label_sprite_b, x, y, 0x55f0c070, 1.0f, 0.0f);

        /* The weapon's level gauge, red to green in one, two or three segments. */
        weapon_index = table_find_last_used_entry(6);
        ratio = IntToFloat(g_weapon_l15_table[weapon_index].value) / IntToFloat(g_weapon_l15_table[weapon_index].maxLevel);
        switch (weapon_index) {
        case 6:
            if (ratio > 0.0f) {
                bar_color = FastTweenColor(0x800000ff, 0x8000ff00, ratio);
                gfx_draw_scaled_object(g_label_sprite_d, x, y, (s32)bar_color, 1.0f, 0.0f);
            }
            break;
        case 12:
            if (ratio > 0.5f) {
                ratio -= 0.5f;
                bar_color = FastTweenColor(0x800000ff, 0x8000ff00, ratio + ratio);
                gfx_draw_scaled_object(g_label_sprite_e, x, y, (s32)bar_color, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_label_sprite_d, x, y, 0x8000ff00, 1.0f, 0.0f);
            } else if (ratio > 0.0f) {
                bar_color = FastTweenColor(0x800000ff, 0x8000ff00, ratio + ratio);
                gfx_draw_scaled_object(g_label_sprite_d, x, y, (s32)bar_color, 1.0f, 0.0f);
            }
            break;
        case 14:
            if (ratio > 0.6666667f) {
                ratio -= 0.6666667f;
                bar_color = FastTweenColor(0x800000ff, 0x8000ff00, ratio * 3.0f);
                gfx_draw_scaled_object(g_label_sprite_f, x, y, (s32)bar_color, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_label_sprite_e, x, y, 0x8000ff00, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_label_sprite_d, x, y, 0x8000ff00, 1.0f, 0.0f);
            } else if (ratio > 0.33333334f) {
                ratio -= 0.33333334f;
                bar_color = FastTweenColor(0x800000ff, 0x8000ff00, ratio * 3.0f);
                gfx_draw_scaled_object(g_label_sprite_e, x, y, (s32)bar_color, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_label_sprite_d, x, y, 0x8000ff00, 1.0f, 0.0f);
            } else if (ratio > 0.0f) {
                bar_color = FastTweenColor(0x800000ff, 0x8000ff00, ratio * 3.0f);
                gfx_draw_scaled_object(g_label_sprite_d, x, y, (s32)bar_color, 1.0f, 0.0f);
            }
            break;
        }

        /* Health bar: blinks below 30%. */
        fill = g_gorn_challenge_vars.health * 0.01f;
        if (fill > 0.3f) {
            data->blinkOn = 1;
        } else if (fast_dec_word_timer(&data->blinkTimer)) {
            data->blinkTimer = 4;
            data->blinkOn ^= 1;
        }
        colors[1] = FastTweenColor(0x800000ff, 0x8000ff00, fill);
        colors[0] = 0x800000ff;
        bar_end = fill * 200.0f + 156.0f;
        if (data->blinkOn)
            gfx_draw_screen_rectangle(156, 14, (s32)bar_end, 27, 1, colors);

        /* Ammo bar. */
        weapon_index = table_find_last_used_entry(7);
        ratio = IntToFloat(g_weapon_l15_table[weapon_index].value);
        fill = ratio / IntToFloat(g_weapon_l15_table[weapon_index].maxAmmo);
        color = FastTweenColor(0x800000ff, 0x8000ff00, fill);
        bar_start = IntToFloat(450);
        bar_length = IntToFloat(386);
        bar_length -= IntToFloat(450);
        colors2[0] = 0x800000ff;
        colors2[1] = color;
        bar_length = bar_length * fill;
        bar_end = bar_start + bar_length;
        if (fill > 0.0f)
            gfx_draw_screen_rectangle(450, 8, (s32)bar_end, 19, 1, colors2);

        /* Weapon icons and the fill count. */
        color_a = g_gorn_hud_color_a;
        color_b = g_gorn_hud_color_b;
        color_c = g_gorn_hud_color_c;
        hud_draw_sprite_gradient(GetIconFrame(0xea97, 1), 21, 7, 30, 30, &color_b);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, 0), 21, 7, 30, 30, &color_a);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, g_weapon_l15_table[table_find_last_used_entry(g_gorn_weapon_slot_index)].icon), 21, 7, 30, 30, &color_c);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, 1), 462, 9, 30, 30, &color_b);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, g_weapon_l15_table[table_find_last_used_entry(7)].icon), 462, 9, 30, 30, &color_c);
        sprintf(text, g_str_gorn_label_value, g_weapon_l15_table[table_find_last_used_entry(g_gorn_weapon_slot_index)].value,
                      g_weapon_l15_table[table_find_last_used_entry(g_gorn_weapon_slot_index)].maxAmmo);
        text_draw_small(67, 5, 0x80808080, text, 128);

        /* Weapon switch. */
        level_set_counter_plus_one_pal(2);
        new_slot = level_lookup_step_table();
        if (new_slot >= 0) {
            g_weapon_l15_table[table_find_last_used_entry(g_gorn_weapon_slot_index)].active = 0;
            g_gorn_weapon_slot_index = new_slot;
            g_weapon_l15_table[table_find_last_used_entry(new_slot)].active = 1;
        }
        gfx_draw_scaled_object(g_label_sprite_c, x, y, 0x80f0f0f0, 1.0f, 0.0f);
    }

    menu_draw_top_panel_pal();
    sprite0 = image_table_find(g_challenge_menu_data + 0x8710, 186);
    /* data, done with, holds the second sprite. */
    data = image_table_find(g_challenge_menu_data + 0x8710, 187);
    sprite2 = image_table_find(g_challenge_menu_data + 0x8710, 188);
    gfx_draw_scaled_object(sprite0, g_label_offset_x + 4.0f, label_y(sprite0, g_label_offset_y + 4.0f, g_screen_l15_scale, 0.5f, 1), 0x60442d00, 0.8f, 0.0f);
    gfx_draw_scaled_object(data, g_label_offset_x + 4.0f, label_y(data, g_label_offset_y + 4.0f, g_screen_l15_scale, 0.5f, 1), 0x60241700, 0.8f, 0.0f);
    gfx_draw_scaled_object(sprite2, g_label_offset_x + 4.0f, label_y(sprite2, g_label_offset_y + 4.0f, g_screen_l15_scale, 0.5f, 1), 0x55f0c070, 0.8f, 0.0f);
    hud_draw_object_markers();
    return 1;
}
