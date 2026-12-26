#include "common.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/text.h"

extern void VU1_addGSregister(u32 final_word, u64 value);
extern void gfx_append_draw_list_packet_c(void);
/* joba_menu_draw_help_prompts: the help-prompt HUD lines (labels 0x49/0x48, then a pulsing colour
 * from FastTweenColor, the 0x4b line when the selection is nonzero and the first available
 * 0x4a entry after it). Twin of arena_draw_menu_help_prompts.
 * one/k3 are set-once label_y actives (k3 only in the 0x4b draw, which local-alloc keeps beside
 * the label copy); x3 is that draw's own x. The label_y dead-test helper, set-once constant
 * locals and gfx_draw_scaled_object_two_axes's bank-preserving argument order (x before colour) are allowed by
 * owner rulings (2026-11-08/09). */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaMenuDraw2Vars {
    /* 0x00 */ u8 pad_00[0x1E8];
    /* 0x1E8 */ s16 unk_1E8;
} JobaMenuDraw2Vars;

extern u8 *g_help_prompt_table;
extern float g_hud_label_y_param;
extern int g_arena_progress_level;
extern unsigned char g_item_slot_to_record[], g_game_flag_table[];
extern WeaponRow g_weapon_l11_table[];
/* The class pointer table is addressed through gp. */
extern int *g_arena_challenge_table[] SDATA(D_L11_001B14F8);
extern void gfx_draw_scaled_object_two_axes(char *, int, float, float, float, float, float);
extern int arena_get_challenge_flag_index(unsigned int);
extern float g_help_prompt_label_scale __attribute__((sda));
extern int g_help_prompt_label_x __attribute__((sda));
extern int g_help_prompt_label_y __attribute__((sda));
extern int g_help_prompt_confirm_x __attribute__((sda));
extern int g_help_prompt_confirm_y __attribute__((sda));
extern int g_help_l11_prompt_next_x __attribute__((sda));
extern int g_help_l11_prompt_next_y __attribute__((sda));
extern unsigned int g_help_l11_prompt_color_a __attribute__((sda));
extern unsigned int g_help_l11_prompt_color_b __attribute__((sda));
extern unsigned int g_help_prompt_pressed_color_a __attribute__((sda));
extern unsigned int g_help_prompt_pressed_color_b __attribute__((sda));

extern int g_hud_coord_mode;

/* label_y: dead-test HUD helper allowed by owner ruling (7 November 2026; precedent
   src/levels/15_gorn/gorn_hud_draw_sprites.c); `one` as active per the hud_draw_overlay ruling. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_coord_mode;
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

/* Draws the help prompts of the Joba menu: the two button labels and the arrows for the previous and next entry. */
void joba_menu_draw_help_prompts(Moby *moby, int enabled)
{
    JobaMenuDraw2Vars *state;
    int label, phase, i, one, k3, entry;
    unsigned int color, label_color;
    float confirm_x, next_x, label_x, labelY, pulse, half, scale, zero;
    if (g_help_prompt_table == 0) return;
    gfx_append_draw_list_packet_c();
    entry = 0x8710;
    state = moby->pvars;
    half = 0.5f;

    label = image_table_find(g_help_prompt_table + entry, 0x49);
    label_x = (float)g_help_prompt_label_x;
    one = 1;
    labelY = (float)label_y((void *)label, (float)g_help_prompt_label_y, g_hud_label_y_param, half, one);
    scale = 1.0f;
    zero = 0.0f;
    gfx_draw_scaled_object_two_axes((char *)label, g_help_l11_prompt_color_b, label_x, labelY, g_help_prompt_label_scale, scale, zero);
    label = image_table_find(g_help_prompt_table + entry, 0x48);
    label_x = (float)g_help_prompt_label_x;
    labelY = (float)label_y((void *)label, (float)g_help_prompt_label_y, g_hud_label_y_param, half, 1);
    gfx_draw_scaled_object_two_axes((char *)label, g_help_l11_prompt_color_a, label_x, labelY, g_help_prompt_label_scale, scale, zero);
    phase = g_arena_progress_level % 50;
    if (phase >= 25) pulse = scale - (float)(phase - 25) * 0.04f;
    else pulse = (float)phase * 0.04f;
    color = FastTweenColor(g_help_l11_prompt_color_a, g_help_l11_prompt_color_b, pulse);
    if (enabled) {
        if (state->unk_1E8 != 0) {
            label = image_table_find(g_help_prompt_table + 0x8710, 0x4b);
            k3 = 1;
            confirm_x = (float)g_help_prompt_confirm_x;
            label_color = (g_pad_state.held & PAD_LEFT) ? g_help_prompt_pressed_color_a : color;
            labelY = (float)label_y((void *)label, (float)g_help_prompt_confirm_y, g_hud_label_y_param, 0.5f, k3);
            gfx_draw_scaled_object_two_axes((char *)label, label_color, confirm_x, labelY, g_help_prompt_label_scale, 1.0f, 0.0f);
        }
        for (i = state->unk_1E8 + 1; i < 13; i++) {
            if (!g_game_flag_table[arena_get_challenge_flag_index(g_arena_challenge_table[i][2])]) continue;
            if (i >= 11 && !flag_is_byte_set()) continue;
            if (i == 8) {
                WeaponRow *choice = (WeaponRow *)&g_weapon_l11_table[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                if (!choice->level) continue;
            }
            label = image_table_find(g_help_prompt_table + 0x8710, 0x4a);
            one = 1;
            label_color = (g_pad_state.held & PAD_RIGHT) ? g_help_prompt_pressed_color_b : color;
            next_x = (float)g_help_l11_prompt_next_x;
            labelY = (float)label_y((void *)label, (float)g_help_l11_prompt_next_y, g_hud_label_y_param, 0.5f, one);
            gfx_draw_scaled_object_two_axes((char *)label, label_color, next_x, labelY, g_help_prompt_label_scale, 1.0f, 0.0f);
            break;
        }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
