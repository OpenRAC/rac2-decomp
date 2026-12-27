#include "common.h"
#include "structs/hud.h"
#include "units.h"
#include "structs/ui_pal.h"
#include "structs/weapon_row.h"
#include "vector_math.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"

/* weapon_wheel_draw_pal, the PAL copy of weapon_wheel_draw: the same C, where the text draws take a scale.
 * The ammo line is drawn at 0.9f and the weapon's name at 0.8f; a name split in two lines is fitted
 * to 80 wide by text_calc_fit_scale, line by line, never below 0.8f.
 * One scratch int holds the colour and then the name's length: the reassignment is why cprop leaves
 * retail's copy into the colour register. */
extern void hud_select_ring_slot_pal(void *,int,float);
extern int sprintf(char *,char *,...);
extern void text_draw_centered_small_scaled(int,int,unsigned int,char *,int,float);
extern float text_calc_fit_scale(char *,int,int,float);
extern int g_radial_slot_count;
extern HudRingSlot **g_radial_menu_pages;
extern int g_radial_menu_page_index __attribute__((sda));
extern int g_notice_owner __attribute__((sda));
extern UiState *g_ui __attribute__((sda));
extern int g_quick_select_items[] MACRO_ADDR;
extern int g_item_ammo_counts[];
extern char g_str_ammo_format[];
/* Draws the round weapon-select menu: the selected weapon's ammo count and its name, fitted to 80 wide (PAL: scaled text). */
int weapon_wheel_draw_pal(HudElement *element)
{
    float menu_fade,selection_fade;
    int alpha,x,y,i,selected,split,char_index,name_length,text_y;
    unsigned int scratch;
    char buffer[80], *text,*tail;
    WeaponRow *record;
    unsigned char *fade=element->fade;
    menu_fade=IntToFloat(fade[0])/IntToFloat(8);
    if(menu_fade>1.0f) menu_fade=1.0f; else if(menu_fade<0.0f) menu_fade=0.0f;
    selection_fade=IntToFloat(fade[1])/IntToFloat(8);
    if(selection_fade>1.0f) selection_fade=1.0f; else if(selection_fade<0.0f) selection_fade=0.0f;
    alpha=FloatToInt(menu_fade*128.0f);
    i=0;
    x=element->x; y=element->y;
    hud_screen_position(element,&x,&y);
    for(;i<g_radial_slot_count;i++) {
        FastAddRotations(((float)i*2.0f*PI)/(float)g_radial_slot_count-PI,(PI / 2));
        if(element->shown==i && g_radial_menu_pages[g_radial_menu_page_index][i].icon && g_ui) {
            float label_slot=(float)(i+7);
            if(label_slot>7.0f) label_slot-=8.0f;
            hud_select_ring_slot_pal(&g_ui->hud.hud,1,label_slot);
        }
        if(g_radial_menu_pages[g_radial_menu_page_index][i].icon && g_ui) {
            g_ui->wheel_alpha=hud_is_open_done()?FloatToInt((float)alpha*0.5f):0;
        }
    }
    selected=element->shown;
    if(selected>=0 && g_radial_menu_pages[g_radial_menu_page_index][selected].icon && !g_notice_owner) {
        int item_id=g_quick_select_items[selected], value;
        float opacity;
        record=(WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item_id]].is_weapon;
        opacity=menu_fade*selection_fade;

        if(record->is_weapon && record->round_price) {
            value=g_item_ammo_counts[item_id];
            sprintf(buffer,g_str_ammo_format,value,record->max_ammo);
            {
                unsigned int ammo_color;
                if (value) ammo_color=FastTweenColor(0x00f0f0f0,0x80f0f0f0,opacity);
                else ammo_color=FastTweenColor(0x004040ff,0x804040ff,opacity);
                text_draw_centered_small_scaled(x+105,y+112,ammo_color,buffer,-1,0.9f);
            }
        }
        scratch=FastTweenColor(0x00f0f0f0,0x80f0f0f0,opacity);
        split=0;
        text=GetLocalizedString(g_weapon_table_l00[g_item_slot_to_record[g_radial_menu_pages[g_radial_menu_page_index][selected].choice]].tier_text);
        if(text && strlen(text)) {
            unsigned int color=scratch;
            scratch=strlen(text);
            name_length=scratch;
            tail=text;
            for(char_index=0;char_index<name_length;char_index++) {
                tail++;
                if(*(unsigned char *)tail=='-') {tail++;split=char_index+2;break;}
            }
            if(!split) {
                tail=text;
                for(char_index=0;char_index<name_length;char_index++) {
                    tail++;
                    if(*(unsigned char *)tail==' ') {tail++;split=char_index+1;break;}
                }
            }
            text_y=y+100;
            if(g_weapon_table_l00[g_item_slot_to_record[g_quick_select_items[selected]]].round_price) text_y=y+75;
            else { int split_y=y+85; text_y=split ? split_y : text_y; }
            if(split) {
                float min_scale=0.8f;
                float scale=text_calc_fit_scale(text,split,80,min_scale);
                text_draw_centered_small_scaled(x+105,text_y,color,text,split,scale);
                text_y+=16;
                scale=text_calc_fit_scale(tail,-1,80,min_scale);
                text_draw_centered_small_scaled(x+105,text_y,color,tail,-1,scale);
            } else text_draw_centered_small_scaled(x+105,text_y,color,text,-1,0.8f);
        }
    }
    return element->w;
}
