#include "common.h"
#include "structs/arena.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/text.h"

/* arena_draw_menu_help_prompts: the help-prompt HUD lines (labels 0x49/0x48, then a pulsing colour from
   FastTweenColor, the 0x4b line when the selection is nonzero and the first available 0x4a entry after it).
   Twin of joba_menu_draw_help_prompts. */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/pad.h"
#include "game/render.h"
#include "enums/item_id.h"

extern UiState *g_ui_l02;
extern float g_hud_scale_l02;
extern int g_level_frame_count_l02;
extern u8 g_item_slot_to_record[], g_game_flag_table[];
extern WeaponRow g_weapon_table_l02[];
extern MaktarChallenge *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);

extern int arena_get_challenge_save_index(int);

extern float g_help_prompt_scale __attribute__((sda));
extern int g_help_prompt_x __attribute__((sda));
extern int g_help_prompt_y __attribute__((sda));
extern int g_help_prompt_button_x __attribute__((sda));
extern int g_help_prompt_button_y __attribute__((sda));
extern int g_help_prompt_next_x_l02 __attribute__((sda));
extern int g_help_prompt_next_y_l02 __attribute__((sda));
extern unsigned int g_help_prompt_color_a_l02 __attribute__((sda));
extern unsigned int g_help_prompt_color_b_l02 __attribute__((sda));
extern unsigned int g_help_prompt_pressed_color __attribute__((sda));
extern unsigned int g_help_prompt_alt_color __attribute__((sda));

extern int g_hud_mode_l02;

HUD_SCALE_Y(g_hud_scale_l02, g_hud_mode_l02)

/* Draws the button help lines at the bottom of the challenge menu. */
void arena_draw_menu_help_prompts(Moby *object, int enabled)
{
    MaktarNebulaArenaVars *state;
    char *label;
    int phase, i;
    unsigned int color, button_color;
    float x3, next_x, x, fy, pulse;
    WeaponRow *entry_record;

    if ((unsigned char *)g_ui_l02 == 0) return;
    gfx_append_draw_list_packet_c();
    state = object->pvars;
    label = (char *)image_table_find((unsigned char *)((u8 *)g_ui_l02 + 0x8710), 0x49);
    x = (float)g_help_prompt_x;
    fy = (float)hud_scale_y((float)g_help_prompt_y);
    gfx_draw_scaled_object_two_axes(label, g_help_prompt_color_b_l02, x, fy, g_help_prompt_scale, 1.0f, 0.0f);
    label = (char *)image_table_find((unsigned char *)((u8 *)g_ui_l02 + 0x8710), 0x48);
    x = (float)g_help_prompt_x;
    fy = (float)hud_scale_y((float)g_help_prompt_y);
    gfx_draw_scaled_object_two_axes(label, g_help_prompt_color_a_l02, x, fy, g_help_prompt_scale, 1.0f, 0.0f);
    phase = g_level_frame_count_l02 % 50;
    if (phase >= 25) pulse = 1.0f - (float)(phase - 25) * 0.04f;
    else pulse = (float)phase * 0.04f;
    color = FastTweenColor(g_help_prompt_color_a_l02, g_help_prompt_color_b_l02, pulse);
    if (enabled) {
        if (state->selected_challenge != MAKTAR_CHALLENGE_ELECTROLYZER) {
            label = (char *)image_table_find(g_ui_l02->images, 0x4b);
            x3 = (float)g_help_prompt_button_x;
            if (g_pad_state.held & PAD_LEFT) button_color = g_help_prompt_pressed_color; else button_color = color;
            fy = (float)hud_scale_y((float)g_help_prompt_button_y);
            gfx_draw_scaled_object_two_axes(label, button_color, x3, fy, g_help_prompt_scale, 1.0f, 0.0f);
        }
        for (i = state->selected_challenge + 1; i < 14; i++) {
            if (g_game_flag_table[arena_get_challenge_save_index(g_arena_challenge_table_2[i]->needs)] == 0) continue;
            if (i >= 12 && !is_challenge_mode()) continue;
            if (i == 7) {
                entry_record = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                if (entry_record->level == 0) continue;
            }
            if (i == 8) {
                entry_record = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                if (entry_record->level == 0) continue;
            }
            label = (char *)image_table_find(g_ui_l02->images, 0x4a);
            button_color = (g_pad_state.held & PAD_RIGHT) ? g_help_prompt_alt_color : color;
            next_x = (float)g_help_prompt_next_x_l02;
            fy = (float)hud_scale_y((float)g_help_prompt_next_y_l02);
            gfx_draw_scaled_object_two_axes(label, button_color, next_x, fy, g_help_prompt_scale, 1.0f, 0.0f);
            break;
        }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
