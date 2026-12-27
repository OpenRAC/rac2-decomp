#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/moby.h"

/* joba_menu_draw_selection_panel_us2: the Joba copy of arena_draw_menu_panel_us2 (src/us2/levels/02_maktar_nebula/
 * arena_draw_menu_panel.c), v2.00's menu panel, with this level's data (named as in v1.01's
 * joba_menu_draw_selection_panel), its 0x1E8 selection, the extra test for selection 1 and its 13-row list.
 * Its loop label differs from the twin's in two ways. The label's y goes through hud_coord1, the
 * display-mode test of hud_coord alone, and its colour is read in a one-pass group like the count
 * line's. With the full hud_coord the loop is three insns longer, loop.c keeps the constant 8 of
 * `i == 8` inside it, and the colour load is scheduled into the label's y. */
extern void joba_menu_draw_help_prompts(char *,int);
extern int arena_get_challenge_title_text_id(int), arena_get_challenge_flag_index(int);
extern int sprintf(char *,char *,...);
extern int language_at_least_two_us2(void);
extern unsigned char g_language MACRO_ADDR;
extern float g_hud_scale_l11;
extern int g_selection_panel_y;
extern int g_selection_panel_window_arg_a;
extern int g_selection_panel_window_arg_b;
extern char g_str_count_line_format[], g_str_challenge_label_format[];
extern unsigned char g_game_flag_table[], g_item_slot_to_record[];
extern int *g_arena_challenge_table_2_l11[] SDATA(D_L11_001B14F8);
extern WeaponRow g_weapon_table_l11[];
extern int g_selection_panel_header_color __attribute__((sda));
extern int g_selection_panel_window_arg_d __attribute__((sda));
extern int g_selection_panel_height __attribute__((sda));
extern int g_selection_panel_x __attribute__((sda));
extern int g_selection_panel_window_arg_c __attribute__((sda));
extern int g_selection_panel_value_x __attribute__((sda));
extern int g_selection_panel_value_y __attribute__((sda));
extern int g_selection_panel_value_color __attribute__((sda));
extern int g_selection_panel_prev_hint_x __attribute__((sda));
extern int g_selection_panel_prev_hint_y __attribute__((sda));
extern int g_selection_panel_prev_hint_color __attribute__((sda));
extern int g_selection_panel_next_hint_x[] SDATA(D_L11_001B1698);
extern int g_selection_panel_next_hint_y __attribute__((sda));
extern int g_selection_panel_next_hint_color __attribute__((sda));
extern int g_selection_panel_count_x __attribute__((sda));
extern int g_selection_panel_count_y __attribute__((sda));
extern int g_selection_panel_count_color __attribute__((sda));
extern int g_selection_panel_hint_a_x __attribute__((sda));
extern int g_selection_panel_hint_a_y __attribute__((sda));
extern int g_selection_panel_hint_a_color __attribute__((sda));
extern int g_selection_panel_hint_c_x[] SDATA(D_L11_001B16C8);
extern int g_selection_panel_hint_c_y __attribute__((sda));
extern int g_selection_panel_hint_c_color __attribute__((sda));
extern int g_selection_panel_hint_b_x[] SDATA(D_L11_001B16D8);
extern int g_selection_panel_hint_b_y __attribute__((sda));
extern int g_selection_panel_hint_b_color __attribute__((sda));
extern int g_hud_coord_mode;
#define SEL (*(short *)(state+0x1e8))
/* Dead-test HUD coordinate helper (owner ruling 8 November 2026, as in hud_draw_object_markers.c). */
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
static __inline__ int hud_coord(float value, float scale, float half)
{
    int mode = g_hud_coord_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;
    int copy;

    if (mode == 1)
        scaled = scale;
    if (result != 0)
        scaled = scale;
    copy = result;
    if (copy != 0)
        scaled = half;
    return result;
}
/* hud_coord1: hud_coord with its display-mode test only (the same kind of dead test). */
static __inline__ int hud_coord1(float value, float scale, float half)
{
    int mode = g_hud_coord_mode;
    float scaled = value * scale + half;
    int result = (int)scaled;

    if (mode == 1)
        scaled = scale;
    return result;
}

/* Draws the Joba menu's selection panel: the challenge title, its best score and count, and the previous and next hints. (USA v2.00) */
/* Draws the Joba menu's selection panel: the challenge title, its best score and count, and the previous and next hints. (USA v2.00) */
void joba_menu_draw_selection_panel_us2(Moby *moby) {
    unsigned char box[32]; char buffer[64];
    unsigned char *state; char *text,*unit,*str; int *x5,*x7,*x8; int i,value,y2,y3,y4,y5,y6,y7,y8,window_x,window_y,window_height; u64 header_color,value_color,count_color,prev_hint_color,next_hint_color,hint_color1,hint_color2,hint_color3; float half,h;
    joba_menu_draw_help_prompts(moby,1);
    state=moby->pvars;
    text=((char *)GetLocalizedString(arena_get_challenge_title_text_id(SEL)));
    window_x=hud_coord((float)g_selection_panel_x, g_hud_scale_l11, 0.5f);
    window_y=hud_coord((float)g_selection_panel_y, g_hud_scale_l11, 0.5f);
    window_height=hud_coord((float)g_selection_panel_height, g_hud_scale_l11, 0.5f);
    FontSetWindow(box,window_x,window_y,g_selection_panel_window_arg_a,g_selection_panel_window_arg_b,g_selection_panel_window_arg_d,window_height,g_selection_panel_window_arg_c,3);
    if(language_at_least_two_us2()) { header_color=g_selection_panel_header_color; text_draw_window_small(box,header_color,text,strlen(text)); }
    else { header_color=g_selection_panel_header_color; text_draw_window_large(box,header_color,text,strlen(text)); }
    if (SEL != 0 || g_game_flag_table[arena_get_challenge_flag_index(0)]) {
        if (SEL != 1 || g_game_flag_table[arena_get_challenge_flag_index(1)]) {
            {
                text=((char *)GetLocalizedString(0x2dda)); unit=((char *)GetLocalizedString(0x2df4)); value=moby_compute_scaled_entry_value(SEL);
                if(value<10000) { sprintf(buffer,g_str_count_line_format,text,(u64)value,unit); str=buffer; }
                else { sprintf(buffer,g_str_challenge_label_format,text,(u64)value); str=buffer; }
                y2=hud_coord((float)g_selection_panel_value_y, g_hud_scale_l11, 0.5f); value_color=g_selection_panel_value_color; text_draw_medium(g_selection_panel_value_x,y2,value_color,str,strlen(str));
            }
        }
    }
    if(g_game_flag_table[arena_get_challenge_flag_index(SEL)]) {
        text=((char *)GetLocalizedString(0x2dd4));
        sprintf(buffer,g_str_challenge_label_format,text,g_game_flag_table[arena_get_challenge_flag_index(SEL)]); str=buffer;
        y3=(int)((float)g_selection_panel_count_y * g_hud_scale_l11 + 0.5f); do { count_color=g_selection_panel_count_color; } while(0); text_draw_medium(g_selection_panel_count_x,y3,count_color,str,strlen(str));
    }
    if(SEL!=0) { text=((char *)GetLocalizedString(0x2dd6)); h=0.5f; y4=hud_coord((float)g_selection_panel_prev_hint_y, g_hud_scale_l11, h); prev_hint_color=g_selection_panel_prev_hint_color; text_draw_small(g_selection_panel_prev_hint_x,y4,prev_hint_color,text,strlen(text)); }
    for(i=SEL+1;i<13;i++) {
        if(!g_game_flag_table[arena_get_challenge_flag_index(g_arena_challenge_table_2_l11[i][2])]) continue;
        if(i>=11 && !flag_is_byte_set()) continue;
        if(i==8 && !(&g_weapon_table_l11[g_item_slot_to_record[ITEM_LANCER]])->level) continue;
        text=((char *)GetLocalizedString(0x2dd7)); x5=&g_selection_panel_next_hint_x[g_language]; h=0.5f; y5=hud_coord1((float)g_selection_panel_next_hint_y, g_hud_scale_l11, h); do { next_hint_color=g_selection_panel_next_hint_color; } while(0); text_draw_small(*x5,y5,next_hint_color,text,strlen(text)); break;
    }
    half=0.5f;
    text=((char *)GetLocalizedString(0x2dd5)); y6=hud_coord((float)g_selection_panel_hint_a_y, g_hud_scale_l11, half); hint_color1=g_selection_panel_hint_a_color; text_draw_small(g_selection_panel_hint_a_x,y6,hint_color1,text,strlen(text));
    text=((char *)GetLocalizedString(0x2dd8)); x7=&g_selection_panel_hint_b_x[g_language]; y7=label_y(x7, (float)g_selection_panel_hint_b_y, g_hud_scale_l11, half, 1); hint_color2=g_selection_panel_hint_b_color; text_draw_small(*x7,y7,hint_color2,text,strlen(text));
    text=((char *)GetLocalizedString(0x2dd9)); x8=&g_selection_panel_hint_c_x[g_language]; y8=hud_coord((float)g_selection_panel_hint_c_y, g_hud_scale_l11, half); hint_color3=g_selection_panel_hint_c_color; text_draw_small(*x8,y8,hint_color3,text,strlen(text));
}
