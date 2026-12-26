#include "common.h"
#include "structs/weapon_row.h"

/* Weapon wheel. One scratch int holds the colour and then the name's length: the reassignment is why cprop leaves retail's copy into the colour register. */
extern float IntToFloat(int);
extern int FloatToInt(float);
extern float FastAddRotations(float,float);
extern void menu_show_colored_label(void *,int,float);
extern int hud_is_open_done(void);
extern int hud_screen_position(void *,int *,int *);
extern int sprintf(char *,char *,...);
extern unsigned int FastTweenColor(unsigned int,unsigned int,float);
extern int text_draw_centered_small(int,int,unsigned int,char *,int);
extern char *GetLocalizedString(int);
extern unsigned int func_001157AC(const char *);
extern int g_radial_slot_count;
extern char **g_radial_menu_pages;
extern int g_radial_menu_page_index __attribute__((sda));
extern int g_notice_owner __attribute__((sda));
extern char *g_resident_data_base __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern int g_weapon_menu_slots[] MACRO_ADDR;
extern int g_item_ammo_counts[];
typedef struct { int active; char reserved04[0x44]; short localizedName; char reserved4A[0x3E]; unsigned short sellsAmmo; char reserved8A[4]; unsigned short ammoCapacity; char reserved90[0x50]; } WheelWeaponRecord;
extern WeaponRow g_weapon_l00_table[];
extern char g_str_ammo_format[];
/* Draws the weapon wheel: highlights the selected slot and prints its ammo count and name (v2.00). */
int weapon_wheel_draw_us2(char *o)
{
    float a,b;
    int alpha,x,y,i,selected,split,j,len,yy;
    unsigned int scratch;
    char buffer[80], *text,*tail;
    WheelWeaponRecord *record;
    unsigned char *fade=(unsigned char *)o+0x70;
    a=IntToFloat(fade[0])/IntToFloat(8);
    if(a>1.0f) a=1.0f; else if(a<0.0f) a=0.0f;
    b=IntToFloat(fade[1])/IntToFloat(8);
    if(b>1.0f) b=1.0f; else if(b<0.0f) b=0.0f;
    alpha=FloatToInt(a*128.0f);
    i=0;
    x=(*(int *)((char *)(o)+0x50)); y=(*(int *)((char *)(o)+0x54));
    hud_screen_position(o,&x,&y);
    for(;i<g_radial_slot_count;i++) {
        FastAddRotations(((float)i*2.0f*3.1415927f)/(float)g_radial_slot_count-3.1415927f,1.5707964f);
        if((*(int *)((char *)(o)+0x74))==i && (*(int *)((char *)(g_radial_menu_pages[g_radial_menu_page_index]+i*28)+0)) && g_resident_data_base) {
            float f=(float)(i+7);
            if(f>7.0f) f-=8.0f;
            menu_show_colored_label(g_resident_data_base+0x376c8,1,f);
        }
        if((*(int *)((char *)(g_radial_menu_pages[g_radial_menu_page_index]+i*28)+0)) && g_resident_data_base) {
            char *p=g_resident_data_base+0x38000;
            (*(int *)((char *)(p)+0x79DC))=hud_is_open_done()?FloatToInt((float)alpha*0.5f):0;
        }
    }
    selected=(*(int *)((char *)(o)+0x74));
    if(selected>=0 && (*(int *)((char *)(g_radial_menu_pages[g_radial_menu_page_index]+selected*28)+0)) && !g_notice_owner) {
        int n=g_weapon_menu_slots[selected], value;
        float opacity;
        record=(WheelWeaponRecord *)&g_weapon_l00_table[g_item_slot_to_record[n]].is_weapon;
        opacity=a*b;

        if(record->active && record->sellsAmmo) {
            value=g_item_ammo_counts[n];
            sprintf(buffer,g_str_ammo_format,value,record->ammoCapacity);
            {
                unsigned int c;
                if (value) c=FastTweenColor(0x00f0f0f0,0x80f0f0f0,opacity);
                else c=FastTweenColor(0x004040ff,0x804040ff,opacity);
                text_draw_centered_small(x+105,y+112,c,buffer,-1);
            }
        }
        scratch=FastTweenColor(0x00f0f0f0,0x80f0f0f0,opacity);
        split=0;
        text=GetLocalizedString(g_weapon_l00_table[g_item_slot_to_record[(*(int *)((char *)(g_radial_menu_pages[g_radial_menu_page_index]+selected*28)+0x18))]].tier_text);
        if(text && func_001157AC(text)) {
            unsigned int color=scratch;
            scratch=func_001157AC(text);
            len=scratch;
            tail=text;
            for(j=0;j<len;j++) {
                tail++;
                if(*(unsigned char *)tail=='-') {tail++;split=j+2;break;}
            }
            if(!split) {
                tail=text;
                for(j=0;j<len;j++) {
                    tail++;
                    if(*(unsigned char *)tail==' ') {tail++;split=j+1;break;}
                }
            }
            yy=y+100;
            if(g_weapon_l00_table[g_item_slot_to_record[g_weapon_menu_slots[selected]]].round_price) yy=y+75;
            else { int splitY=y+85; yy=split ? splitY : yy; }
            if(split) {
                text_draw_centered_small(x+105,yy,color,text,split);
                text_draw_centered_small(x+105,yy+16,color,tail,-1);
            } else text_draw_centered_small(x+105,yy,color,text,-1);
        }
    }
    return (*(int *)((char *)(o)+0x58));
}
