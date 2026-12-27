#include "names.h"
/* DrawHrugisMissionHud_pal, the PAL copy of DrawHrugisMissionHud: the same C, where rename DrawFadingHudIconPairs becomes draw_fading_hud_icon_pairs_pal; rename ui_show_help_short_l00 becomes ui_show_help_short_l00_pal; rename math_split_time_into_parts becomes math_split_time_into_parts_pal; rename level_set_counter_plus_one becomes level_set_counter_plus_one_pal; rename ui_draw_help_box_l00 becomes menu_draw_top_panel_pal. */
#include "common.h"
#include "structs/ui_pal.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/math.h"
#include "globals/mission_state.h"
#include "structs/moby.h"

typedef struct { u8 bytes[16]; } HrugisMissionHudBlock;

typedef struct {
    u8 pad00[0x34];
    s32 blinkTimer;
    s32 blinkOn;
} HudBlinkVars;

/* DrawHrugisMissionHud_pal (DrawHrugisMissionHud): the Hrugis Cloud mission HUD. The mission text for the
   current stage, the ship's health and ammo bars, the weapon icons and the three corner sprites.

   Every text and sprite label y goes through label_y, the HUD label idiom (see its comment). Its tests
   have no effect on the result and leave no instruction, but retail shows them: after each y
   conversion retail ends a block (the x and y conversions are made before it, the remaining draw
   arguments after it), and the display-mode compare holds the 1 that is set up at entry. */

/* The HUD object's variables: the health bar blinks while health is low. */

extern u8 *g_hud_blink_moby __attribute__((sda));
extern s32 g_selected_mission_kind __attribute__((sda));
extern s32 g_hud_boss_flag_latched __attribute__((sda));
extern s32 g_hud_blink_timer_first __attribute__((sda));
extern s32 g_hud_blink_timer_second __attribute__((sda));
extern s32 g_hud_panel_third_x __attribute__((sda));
extern s32 g_hud_panel_second_x __attribute__((sda));
extern s32 g_hud_panel_first_x __attribute__((sda));
extern s32 g_mission_record_index __attribute__((sda));
extern s32 g_gate_frame_counter __attribute__((sda));
extern void *g_hud_label_sprite_first __attribute__((sda));
extern void *g_hud_label_sprite_second __attribute__((sda));
extern void *g_hud_label_sprite_third __attribute__((sda));
extern void *g_hud_blink_sprite_first __attribute__((sda));
extern void *g_hud_blink_sprite_second __attribute__((sda));
extern void *g_hud_blink_sprite_third __attribute__((sda));
extern UiState *g_ui_l10 MACRO_ADDR;
extern s32 g_hud_panel_third_y MACRO_ADDR;
extern s32 g_hud_panel_second_y MACRO_ADDR;
extern s32 g_hud_panel_first_y MACRO_ADDR;
extern f32 g_hud_scale_l10;
extern s32 g_hud_mode_l10 MACRO_ADDR;
extern s32 g_screen_width MACRO_ADDR;
extern s32 g_mission_time_value MACRO_ADDR;
extern MissionState g_level_challenge_state_l10;
extern f32 g_hud_marker_x_l10, g_hud_marker_y_l10;
extern char g_str_hud_score_format[], g_str_hud_time_format[], g_str_hud_value_format[];
extern HrugisMissionHudBlock g_hud_color_block_first, g_hud_color_block_second, g_hud_color_block_third;
extern ShipItem g_ship_items_l10[];

extern void draw_fading_hud_icon_pairs_pal(s32, s32, s32, s32);
extern s32 sprintf(char *, char *, ...);
extern s32 hrugis_take_boss_flag_a(void), hrugis_take_boss_flag_b(void);
extern int ui_show_help_short_l00_pal(char *, s32);
extern void math_split_time_into_parts_pal(s32, s32 *, s32 *, s32 *);
/* (sprite, x, y, color, scale, angle): the EE passes the integer and float arguments in their own
   register banks. */
extern void level_set_counter_plus_one_pal(s32);
extern void menu_draw_top_panel_pal(void);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l10 + 0.5f;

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
    int mode = g_hud_mode_l10;
    float scaled = value * scale + half;
    int result = scaled;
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

s32 DrawHrugisMissionHud_pal(void) {
    char text[128];
    char *label;
    u32 colors[2], colors2[2];
    HrugisMissionHudBlock gradient_first, gradient_second, gradient_third;
    s32 time_part0, time_part1, time_part2, score, idx, newidx, color, textX;
    void *object;
    HudBlinkVars *data = ((Moby *)(u8 *)g_hud_blink_moby)->pvars;
    f32 x, y, ratio, bar_right, base, end, fill, tweenColor;
    void *sprite0, *sprite2;

    switch (g_selected_mission_kind) {
    case 0:
        draw_fading_hud_icon_pairs_pal(0, 1, 0, 1);
        object = level_find_object_by_class_id(MOBY_CLASS_HRUGIS_BOSS);
        if (object)
            score = group_count_alive(object);
        else
            score = 0;
        label = GetLocalizedString(0x10f0);
        sprintf(text, g_str_hud_score_format, label, score);
        textX = g_hud_panel_third_x - 65;
        text_draw_medium(textX, label_y((void *)textX, g_hud_panel_third_y - 8, g_hud_scale_l10, 0.5f, 1), 0x80808080, text, 128);
        if (hrugis_take_boss_flag_a() && g_hud_boss_flag_latched) {
            g_hud_boss_flag_latched = 0;
            g_hud_blink_timer_first = 150;
        }
        if (hrugis_take_boss_flag_b()) {
            g_hud_boss_flag_latched = 1;
            g_hud_blink_timer_second = 150;
        }
        if (g_hud_blink_timer_first)
            ui_show_help_short_l00_pal(GetLocalizedString(0x10f1), -1);
        if (g_hud_blink_timer_second)
            ui_show_help_short_l00_pal(GetLocalizedString(0x10f2), -1);
        fast_dec_word_timer(&g_hud_blink_timer_first);
        fast_dec_word_timer(&g_hud_blink_timer_second);
        break;
    case 1: {
        f32 half = 0.5f;
        char *fmt;

        draw_fading_hud_icon_pairs_pal(0, 1, 1, 1);
        label = GetLocalizedString(0x10f3);
        fmt = g_str_hud_score_format;
        sprintf(text, fmt, label, list_count_ready_objects(level_find_object_by_class_id(MOBY_CLASS_FLYING_ENEMY_4)));
        textX = g_hud_panel_second_x - 65;
        text_draw_medium(textX, label_y((void *)textX, g_hud_panel_second_y - 8, g_hud_scale_l10, half, 1), 0x80808080, text, 128);
        label = GetLocalizedString(0x10f4);
        sprintf(text, fmt, label, list_count_ready_objects(level_find_object_by_class_id(MOBY_CLASS_HRUGIS_BEAM)));
        textX = g_hud_panel_third_x - 65;
        text_draw_medium(textX, label_y((void *)textX, g_hud_panel_third_y - 8, g_hud_scale_l10, half, 1), 0x80808080, text, 128);
        break;
    }
    case 2: {
        char *fmt;
        s32 textX2;

        draw_fading_hud_icon_pairs_pal(0, 1, 0, 1);
        label = GetLocalizedString(0x10f5);
        fmt = g_str_hud_score_format;
        sprintf(text, fmt, label, list_count_ready_objects(level_find_object_by_class_id(MOBY_CLASS_MISSION_TARGET_SHIP)));
        textX2 = g_hud_panel_third_x - 70;
        text_draw_medium(textX2, label_y((void *)textX2, g_hud_panel_third_y - 8, g_hud_scale_l10, 0.5f, 1), 0x80808080, text, 128);
        break;
    }
    case 3: {
        f32 half = 0.5f;
        s32 textX2;

        draw_fading_hud_icon_pairs_pal(1, 1, 0, 1);
        label = GetLocalizedString(0x10ef);
        sprintf(text, g_str_hud_score_format, label, g_gate_frame_counter);
        textX = g_hud_panel_third_x - 65;
        text_draw_medium(textX, label_y((void *)textX, g_hud_panel_third_y - 8, g_hud_scale_l10, half, 1), 0x80808080, text, 128);
        math_split_time_into_parts_pal(g_mission_time_value, &time_part0, &time_part1, &time_part2);
        label = GetLocalizedString(0xea8);
        sprintf(text, g_str_hud_time_format, label, time_part0, time_part1, time_part2);
        textX2 = g_hud_panel_first_x - 80;
        text_draw_medium(textX2, label_y((void *)textX2, g_hud_panel_first_y - 8, g_hud_scale_l10, half, 1), 0x80808080, text, 128);
        break;
    }
    }

    if (g_ui_l10) {
        g_hud_label_sprite_first = image_table_find(g_ui_l10->images, 128);
        g_hud_label_sprite_second = image_table_find(g_ui_l10->images, 129);
        g_hud_label_sprite_third = image_table_find(g_ui_l10->images, 130);
        g_hud_blink_sprite_first = image_table_find(g_ui_l10->images, 131);
        g_hud_blink_sprite_second = image_table_find(g_ui_l10->images, 132);
        g_hud_blink_sprite_third = image_table_find(g_ui_l10->images, 133);
        x = IntToFloat(g_screen_width) * 0.5f;
        y = screen_coord(g_hud_mode_l10, 200.0f, 4.0f);
        gfx_draw_scaled_object(g_hud_label_sprite_first, x, y, 0x60442d00, 1.0f, 0.0f);
        gfx_draw_scaled_object(g_hud_label_sprite_second, x, y, 0x55f0c070, 1.0f, 0.0f);

        /* The weapon's level gauge, red to green in one, two or three segments. */
        idx = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
        ratio = IntToFloat(g_ship_items_l10[idx].ammo) / IntToFloat(g_ship_items_l10[idx].start_ammo);
        switch (idx) {
        case 6:
            if (ratio > 0.0f) {
                tweenColor = FastTweenColor(0x800000ff, 0x8000ff00, ratio);
                gfx_draw_scaled_object(g_hud_blink_sprite_first, x, y, (s32)tweenColor, 1.0f, 0.0f);
            }
            break;
        case 12:
            if (ratio > 0.5f) {
                ratio -= 0.5f;
                tweenColor = FastTweenColor(0x800000ff, 0x8000ff00, ratio + ratio);
                gfx_draw_scaled_object(g_hud_blink_sprite_second, x, y, (s32)tweenColor, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_hud_blink_sprite_first, x, y, 0x8000ff00, 1.0f, 0.0f);
            } else if (ratio > 0.0f) {
                tweenColor = FastTweenColor(0x800000ff, 0x8000ff00, ratio + ratio);
                gfx_draw_scaled_object(g_hud_blink_sprite_first, x, y, (s32)tweenColor, 1.0f, 0.0f);
            }
            break;
        case 14:
            if (ratio > PER_SEC(40)) {
                ratio -= PER_SEC(40);
                tweenColor = FastTweenColor(0x800000ff, 0x8000ff00, ratio * 3.0f);
                gfx_draw_scaled_object(g_hud_blink_sprite_third, x, y, (s32)tweenColor, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_hud_blink_sprite_second, x, y, 0x8000ff00, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_hud_blink_sprite_first, x, y, 0x8000ff00, 1.0f, 0.0f);
            } else if (ratio > PER_SEC(20)) {
                ratio -= PER_SEC(20);
                tweenColor = FastTweenColor(0x800000ff, 0x8000ff00, ratio * 3.0f);
                gfx_draw_scaled_object(g_hud_blink_sprite_second, x, y, (s32)tweenColor, 1.0f, 0.0f);
                gfx_draw_scaled_object(g_hud_blink_sprite_first, x, y, 0x8000ff00, 1.0f, 0.0f);
            } else if (ratio > 0.0f) {
                tweenColor = FastTweenColor(0x800000ff, 0x8000ff00, ratio * 3.0f);
                gfx_draw_scaled_object(g_hud_blink_sprite_first, x, y, (s32)tweenColor, 1.0f, 0.0f);
            }
            break;
        }

        /* Health bar: blinks below 30%. */
        fill = g_level_challenge_state_l10.health * 0.01f;
        if (fill > 0.3f) {
            data->blinkOn = 1;
        } else if (fast_dec_word_timer(&data->blinkTimer)) {
            data->blinkTimer = 4;
            data->blinkOn ^= 1;
        }
        colors[1] = FastTweenColor(0x800000ff, 0x8000ff00, fill);
        colors[0] = 0x800000ff;
        bar_right = fill * 200.0f + 156.0f;
        if (data->blinkOn)
            gfx_draw_screen_rectangle(156, 14, (s32)bar_right, 27, 1, colors);

        /* Ammo bar. */
        idx = ship_item_get_owned_level(SHIP_ITEM_BOOST);
        ratio = IntToFloat(g_ship_items_l10[idx].ammo);
        fill = ratio / IntToFloat(g_ship_items_l10[idx].max_ammo);
        color = FastTweenColor(0x800000ff, 0x8000ff00, fill);
        base = IntToFloat(450);
        end = IntToFloat(386);
        end -= IntToFloat(450);
        colors2[0] = 0x800000ff;
        colors2[1] = color;
        end = end * fill;
        bar_right = base + end;
        if (fill > 0.0f)
            gfx_draw_screen_rectangle(450, 8, (s32)bar_right, 19, 1, colors2);

        /* Weapon icons and the fill count. */
        gradient_first = g_hud_color_block_first;
        gradient_second = g_hud_color_block_second;
        gradient_third = g_hud_color_block_third;
        hud_draw_sprite_gradient(GetIconFrame(0xea97, 1), 21, 7, 30, 30, &gradient_second);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, 0), 21, 7, 30, 30, &gradient_first);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, g_ship_items_l10[ship_item_get_owned_level(g_mission_record_index)].icon), 21, 7, 30, 30, &gradient_third);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, 1), 462, 9, 30, 30, &gradient_second);
        hud_draw_sprite_gradient(GetIconFrame(0xea97, g_ship_items_l10[ship_item_get_owned_level(SHIP_ITEM_BOOST)].icon), 462, 9, 30, 30, &gradient_third);
        sprintf(text, g_str_hud_value_format, g_ship_items_l10[ship_item_get_owned_level(g_mission_record_index)].ammo,
                      g_ship_items_l10[ship_item_get_owned_level(g_mission_record_index)].max_ammo);
        text_draw_small(67, 5, 0x80808080, text, 128);

        /* Weapon switch. */
        level_set_counter_plus_one_pal(2);
        newidx = level_lookup_step_table();
        if (newidx >= 0) {
            g_ship_items_l10[ship_item_get_owned_level(g_mission_record_index)].is_active = 0;
            g_mission_record_index = newidx;
            g_ship_items_l10[ship_item_get_owned_level(newidx)].is_active = 1;
        }
        gfx_draw_scaled_object(g_hud_label_sprite_third, x, y, 0x80f0f0f0, 1.0f, 0.0f);
    }

    menu_draw_top_panel_pal();
    sprite0 = image_table_find(g_ui_l10->images, 186);
    /* data, done with, holds the second sprite. */
    data = image_table_find(g_ui_l10->images, 187);
    sprite2 = image_table_find(g_ui_l10->images, 188);
    gfx_draw_scaled_object(sprite0, g_hud_marker_x_l10 + 4.0f, label_y(sprite0, g_hud_marker_y_l10 + 4.0f, g_hud_scale_l10, 0.5f, 1), 0x60442d00, 0.8f, 0.0f);
    gfx_draw_scaled_object(data, g_hud_marker_x_l10 + 4.0f, label_y(data, g_hud_marker_y_l10 + 4.0f, g_hud_scale_l10, 0.5f, 1), 0x60241700, 0.8f, 0.0f);
    gfx_draw_scaled_object(sprite2, g_hud_marker_x_l10 + 4.0f, label_y(sprite2, g_hud_marker_y_l10 + 4.0f, g_hud_scale_l10, 0.5f, 1), 0x55f0c070, 0.8f, 0.0f);
    hud_draw_object_markers();
    return 1;
}
