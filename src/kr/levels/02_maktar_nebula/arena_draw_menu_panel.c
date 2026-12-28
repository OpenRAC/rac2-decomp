#include "common.h"
#include "structs/arena.h"
#include "enums/text_id_kr.h"
#include "hud_scale.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/moby.h"

extern void text_draw_window_small_3_kr(void *layout, u64 style, void *text, int length);

/* func_KR_L02_00403A48: v2.00's copy of arena_draw_menu_panel (src/levels/02_maktar_nebula/
 * arena_draw_menu_panel.c), the Maktar Nebula menu panel, with the same flags and helpers. v2.00 moved the
 * text ids down by 0x16A, draws the header text with text_draw_window_small when language_at_least_two_kr
 * returns nonzero, and takes three label x positions from per-language tables indexed by
 * g_language. Each table starts where v1.01 kept that label's single x, and keeps its name. */
extern void arena_draw_menu_help_prompts(char *,int);
extern int arena_get_challenge_name_text_kr(int), arena_get_challenge_save_index(int);
extern int sprintf(char *,char *,...);
extern int language_at_least_two_kr(void);
extern unsigned char g_language MACRO_ADDR;
extern float g_hud_scale_l02;
extern int g_arena_panel_box_y;
extern int g_arena_panel_window_left;
extern int g_arena_panel_window_top;
extern char g_str_arena_panel_format[], g_str_arena_value_format[];
extern unsigned char g_game_flag_table[], g_item_slot_to_record[];
extern MaktarChallenge *g_arena_challenge_table_2[] SDATA(D_L02_001B1190);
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
HUD_SCALE_Y(g_hud_scale_l02, g_hud_mode_l02)
HUD_LABEL_Y(g_hud_scale_l02, g_hud_mode_l02)

/* Draws the arena challenge menu panel: the challenge name, its best result, play count and the hints. */
void arena_draw_menu_panel_kr(Moby *moby) {
    unsigned char box[32]; char buffer[64];
    unsigned char *state; char *text,*unit,*str; int *x5; int x6,x7,x8; int i,value,score_y,y3,hint_y,note_y,y6,footer_y,extra_y,box_x,box_y,box_height; u64 title_color,score_color,value_color,hint_color,note_color,label_color,footer_color,extra_color; float half,h;
    arena_draw_menu_help_prompts(moby,1);
    state=moby->pvars;
    text=((char *)GetLocalizedString(arena_get_challenge_name_text_kr(SEL)));
    box_x=hud_scale_y((float)g_arena_panel_box_x);
    box_y=hud_scale_y((float)g_arena_panel_box_y);
    box_height=hud_scale_y((float)g_arena_panel_box_height);
    FontSetWindow(box,box_x,box_y,g_arena_panel_window_left,g_arena_panel_window_top,g_arena_panel_window_height,box_height,g_arena_panel_window_flags,3);
    if(language_at_least_two_kr()) { title_color=g_arena_panel_title_color; text_draw_window_small(box,title_color,text,strlen(text)); }
    else { title_color=g_arena_panel_title_color; text_draw_window_small_3_kr(box,title_color,text,strlen(text)); }
    if (SEL != 0 || g_game_flag_table[arena_get_challenge_save_index(MAKTAR_CHALLENGE_ELECTROLYZER)]) {
        {
            text=((char *)GetLocalizedString(TEXT_PRIZE)); unit=((char *)GetLocalizedString(TEXT_BOLTS)); value=arena_get_prize(SEL);
            if(value<10000) { sprintf(buffer,g_str_arena_panel_format,text,(u64)value,unit); str=buffer; }
            else { sprintf(buffer,g_str_arena_value_format,text,(u64)value); str=buffer; }
            score_y=hud_scale_y((float)g_arena_panel_line_y); score_color=g_arena_panel_line_color; text_draw_small_l00_kr(g_arena_panel_line_x,score_y,score_color,str,strlen(str));
        }
    }
    if(g_game_flag_table[arena_get_challenge_save_index(SEL)]) {
        text=((char *)GetLocalizedString(TEXT_VICTORIES));
        sprintf(buffer,g_str_arena_value_format,text,g_game_flag_table[arena_get_challenge_save_index(SEL)]); str=buffer;
        y3=(int)((float)g_arena_panel_value_y * g_hud_scale_l02 + 0.5f); do { value_color=g_arena_panel_value_color; } while(0); text_draw_small_l00_kr(g_arena_panel_value_x,y3,value_color,str,strlen(str));
    }
    if(SEL!=0) { text=((char *)GetLocalizedString(TEXT_PREV)); hint_y=hud_scale_y((float)(int)(g_arena_panel_hint_y + 2)); hint_color=g_arena_panel_hint_color; text_draw_small(g_arena_panel_hint_x,hint_y,hint_color,text,strlen(text)); }
    for(i=SEL+1;i<14;i++) {
        if(!g_game_flag_table[arena_get_challenge_save_index(g_arena_challenge_table_2[i]->needs)]) continue;
        if(i>=12 && !is_challenge_mode()) continue;
        if(i==7 && !(&g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]])->level) continue;
        if(i==8 && !(&g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]])->level) continue;
        text=((char *)GetLocalizedString(TEXT_NEXT)); x5=&g_arena_panel_note_x[g_language]; note_y=hud_label_y((void *)1, (float)(g_arena_panel_note_y + 2)); do { note_color=g_arena_panel_note_color; } while(0); text_draw_small(*x5,note_y,note_color,text,strlen(text)); break;
    }
    half=0.5f;
    text=((char *)GetLocalizedString(TEXT_SELECT_2F3F)); x6=g_arena_panel_label_x+4; y6=hud_scale_y((float)(g_arena_panel_label_y + 2)); label_color=g_arena_panel_label_color; text_draw_small(x6,y6,label_color,text,strlen(text));
    text=((char *)GetLocalizedString(TEXT_EXIT_2F42)); x7=g_arena_panel_footer_x[0]+52; footer_y=hud_scale_y( (float)(g_arena_panel_footer_y + 2)); footer_color=g_arena_panel_footer_color; text_draw_right_aligned_small(x7,footer_y,footer_color,text,strlen(text));
    text=((char *)GetLocalizedString(TEXT_VENDOR)); x8=g_arena_panel_extra_x[g_language]+50; extra_y=hud_scale_y((float)(g_arena_panel_extra_y + 2)); extra_color=g_arena_panel_extra_color; text_draw_centered_small(x8,extra_y,extra_color,text,strlen(text));
}
