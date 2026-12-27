#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/moby.h"

/* arena_draw_menu_panel_us2: v2.00's copy of arena_draw_menu_panel (src/levels/02_maktar_nebula/
 * arena_draw_menu_panel.c), the Maktar Nebula menu panel, with the same flags and helpers. v2.00 moved the
 * text ids down by 0x16A, draws the header text with text_draw_window_small when language_at_least_two_us2
 * returns nonzero, and takes three label x positions from per-language tables indexed by
 * g_language. Each table starts where v1.01 kept that label's single x, and keeps its name. */
extern void arena_draw_menu_help_prompts(char *,int);
extern int arena_get_challenge_name_text(int), arena_get_challenge_save_index(int);
extern int sprintf(char *,char *,...);
extern int language_at_least_two_us2(void);
extern unsigned char g_language MACRO_ADDR;
extern float g_hud_scale_l02;
extern int g_arena_panel_box_y;
extern int g_arena_panel_window_left;
extern int g_arena_panel_window_top;
extern char g_str_arena_panel_format[], g_str_arena_value_format[];
extern unsigned char g_game_flag_table[], g_item_slot_to_record[];
extern int *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);
extern WeaponRow g_weapon_table_l02[];
extern int g_arena_panel_title_color __attribute__((sda));
extern int g_arena_panel_window_height __attribute__((sda));
extern int g_arena_panel_box_height __attribute__((sda));
extern int g_arena_panel_box_x __attribute__((sda));
extern int g_arena_panel_window_flags __attribute__((sda));
extern int g_arena_panel_line_x __attribute__((sda));
extern int g_arena_panel_line_y __attribute__((sda));
extern int g_arena_panel_line_color __attribute__((sda));
extern int g_arena_panel_hint_x __attribute__((sda));
extern int g_arena_panel_hint_y __attribute__((sda));
extern int g_arena_panel_hint_color __attribute__((sda));
extern int g_arena_panel_note_x[] SDATA(D_L02_001B12D8);
extern int g_arena_panel_note_y __attribute__((sda));
extern int g_arena_panel_note_color __attribute__((sda));
extern int g_arena_panel_value_x __attribute__((sda));
extern int g_arena_panel_value_y __attribute__((sda));
extern int g_arena_panel_value_color __attribute__((sda));
extern int g_arena_panel_label_x __attribute__((sda));
extern int g_arena_panel_label_y __attribute__((sda));
extern int g_arena_panel_label_color __attribute__((sda));
extern int g_arena_panel_extra_x[] SDATA(D_L02_001B1308);
extern int g_arena_panel_extra_y __attribute__((sda));
extern int g_arena_panel_extra_color __attribute__((sda));
extern int g_arena_panel_footer_x[] SDATA(D_L02_001B1318);
extern int g_arena_panel_footer_y __attribute__((sda));
extern int g_arena_panel_footer_color __attribute__((sda));
extern int g_hud_mode_l02;
#define SEL (*(short *)(state+0x118))
/* Dead-test HUD coordinate helper (owner ruling 8 November 2026, as in hud_draw_object_markers.c). */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l02;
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
    int mode = g_hud_mode_l02;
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

/* Draws the arena challenge menu panel: the challenge name, its best result, play count and the hints. */
void arena_draw_menu_panel_us2(Moby *moby) {
    unsigned char box[32]; char buffer[64];
    unsigned char *state; char *text,*unit,*str; int *x5,*x7,*x8; int i,value,score_y,y3,hint_y,note_y,y6,footer_y,extra_y,box_x,box_y,box_height; u64 title_color,score_color,value_color,hint_color,note_color,label_color,footer_color,extra_color; float half,h;
    arena_draw_menu_help_prompts(moby,1);
    state=moby->pvars;
    text=((char *)GetLocalizedString(arena_get_challenge_name_text(SEL)));
    box_x=hud_coord((float)g_arena_panel_box_x, g_hud_scale_l02, 0.5f);
    box_y=hud_coord((float)g_arena_panel_box_y, g_hud_scale_l02, 0.5f);
    box_height=hud_coord((float)g_arena_panel_box_height, g_hud_scale_l02, 0.5f);
    FontSetWindow(box,box_x,box_y,g_arena_panel_window_left,g_arena_panel_window_top,g_arena_panel_window_height,box_height,g_arena_panel_window_flags,3);
    if(language_at_least_two_us2()) { title_color=g_arena_panel_title_color; text_draw_window_small(box,title_color,text,strlen(text)); }
    else { title_color=g_arena_panel_title_color; text_draw_window_large(box,title_color,text,strlen(text)); }
    if (SEL != 0 || g_game_flag_table[arena_get_challenge_save_index(0)]) {
        {
            text=((char *)GetLocalizedString(0x2dda)); unit=((char *)GetLocalizedString(0x2df4)); value=moby_compute_scaled_entry_value(SEL);
            if(value<10000) { sprintf(buffer,g_str_arena_panel_format,text,(u64)value,unit); str=buffer; }
            else { sprintf(buffer,g_str_arena_value_format,text,(u64)value); str=buffer; }
            score_y=hud_coord((float)g_arena_panel_line_y, g_hud_scale_l02, 0.5f); score_color=g_arena_panel_line_color; text_draw_medium(g_arena_panel_line_x,score_y,score_color,str,strlen(str));
        }
    }
    if(g_game_flag_table[arena_get_challenge_save_index(SEL)]) {
        text=((char *)GetLocalizedString(0x2dd4));
        sprintf(buffer,g_str_arena_value_format,text,g_game_flag_table[arena_get_challenge_save_index(SEL)]); str=buffer;
        y3=(int)((float)g_arena_panel_value_y * g_hud_scale_l02 + 0.5f); do { value_color=g_arena_panel_value_color; } while(0); text_draw_medium(g_arena_panel_value_x,y3,value_color,str,strlen(str));
    }
    if(SEL!=0) { text=((char *)GetLocalizedString(0x2dd6)); h=0.5f; hint_y=hud_coord((float)g_arena_panel_hint_y, g_hud_scale_l02, h); hint_color=g_arena_panel_hint_color; text_draw_small(g_arena_panel_hint_x,hint_y,hint_color,text,strlen(text)); }
    for(i=SEL+1;i<14;i++) {
        if(!g_game_flag_table[arena_get_challenge_save_index(g_arena_challenge_table_2[i][2])]) continue;
        if(i>=12 && !flag_is_byte_set()) continue;
        if(i==7 && !(&g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]])->level) continue;
        if(i==8 && !(&g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]])->level) continue;
        text=((char *)GetLocalizedString(0x2dd7)); x5=&g_arena_panel_note_x[g_language]; h=0.5f; note_y=hud_coord((float)g_arena_panel_note_y, g_hud_scale_l02, h); note_color=g_arena_panel_note_color; text_draw_small(*x5,note_y,note_color,text,strlen(text)); break;
    }
    half=0.5f;
    text=((char *)GetLocalizedString(0x2dd5)); y6=hud_coord((float)g_arena_panel_label_y, g_hud_scale_l02, half); label_color=g_arena_panel_label_color; text_draw_small(g_arena_panel_label_x,y6,label_color,text,strlen(text));
    text=((char *)GetLocalizedString(0x2dd8)); x7=&g_arena_panel_footer_x[g_language]; footer_y=label_y(x7, (float)g_arena_panel_footer_y, g_hud_scale_l02, half, 1); footer_color=g_arena_panel_footer_color; text_draw_small(*x7,footer_y,footer_color,text,strlen(text));
    text=((char *)GetLocalizedString(0x2dd9)); x8=&g_arena_panel_extra_x[g_language]; extra_y=hud_coord((float)g_arena_panel_extra_y, g_hud_scale_l02, half); extra_color=g_arena_panel_extra_color; text_draw_small(*x8,extra_y,extra_color,text,strlen(text));
}
