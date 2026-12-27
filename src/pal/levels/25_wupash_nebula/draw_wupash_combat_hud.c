#include "common.h"
#include "structs/ui_pal.h"
#include "units.h"
#include "structs/ship_item.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/math.h"
#include "globals/hud_state_data.h"
#include "structs/moby.h"

typedef struct { u8 r, g, b, a; } Rgba;

typedef struct { char pad[0x10]; int count1, count2; char pad2[0x10]; int health; } HudState;

/* DrawWupashCombatHud_pal, the PAL copy of DrawWupashCombatHud: the same C, where rename hud_draw_fading_icon_pairs becomes hud_draw_fading_icon_pairs_pal; rename level_set_counter_plus_one becomes level_set_counter_plus_one_pal; rename ui_draw_help_box_l00 becomes menu_draw_top_panel_pal. */

extern HudStateData g_level_challenge_state_l25 __attribute__((nosda));
extern char g_str_hud_message_format[] __attribute__((nosda)), g_str_hud_ammo_format_l25[] __attribute__((nosda));
extern char *g_mission_moby __attribute__((sda));
extern char *g_hud_icon_a __attribute__((sda)), *g_hud_icon_b __attribute__((sda));
extern char *g_hud_icon_c __attribute__((sda));
extern UiState *g_ui_l25 MACRO_ADDR;
extern float g_hud_scale_l25 MACRO_ADDR;

extern char *g_hud_fill_icon_a __attribute__((sda)), *g_hud_fill_icon_b __attribute__((sda));
extern char *g_hud_fill_icon_c __attribute__((sda));
extern int g_hud_selected_weapon __attribute__((sda));
extern int g_hud_text_x_left __attribute__((sda)), g_hud_text_x_right __attribute__((sda));
extern int g_hud_text_y_left MACRO_ADDR, g_hud_text_y_right MACRO_ADDR;
extern int g_hud_mode_l25 MACRO_ADDR;
extern float g_hud_marker_x_l25 MACRO_ADDR, g_hud_marker_y_l25 MACRO_ADDR;
extern int g_screen_width MACRO_ADDR;
extern ShipItem g_ship_items_l25[] __attribute__((nosda));
extern void hud_draw_fading_icon_pairs_pal(int,int,int,int);
extern int sprintf(char *,char *,...);
extern void level_set_counter_plus_one_pal(int);
extern void menu_draw_top_panel_pal(void);

/* DrawWupashCombatHud_pal draws this level's HUD: two counters, the gauges of the selected item, its
   icon panels and the last three sprites. A unit of its own: its .rodata holds the panel colours.
   gfx_draw_scaled_object (src/game/gameplay/data_relocate_header_and_pack_rows.c) is declared object, x, y, colour: each register bank keeps
   the definition's order. */

/* A label's y coordinate (a text line or a sprite) scaled for the display and rounded to a whole
   pixel. Its display-mode and handle tests do not change the result: flow deletes them after
   allocation, as with scaled_coord in src/levels/02_maktar_nebula/arena_draw_info_panel.c. */
static __inline__ int label_y(void *handle, float value, float scale, float half, int active)
{
    int mode = g_hud_mode_l25;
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

/* A screen coordinate scaled for the display; mode 1 also takes an offset in unscaled pixels
   (the same shape as scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c). */
static __inline__ int hud_coord(int mode, float value, float half, float offset, int active)
{
    float scaled = value * g_hud_scale_l25 + half;
    if (mode == active)
        return (int)(scaled + offset);
    return (int)scaled;
}

/* Draws the Wupash Nebula combat HUD (PAL): two counters, the gauges of the selected item, its icon panels and the last three sprites. */
int DrawWupashCombatHud_pal(void)
{
    char text[128];
    int health_colors[2], ammo_colors[2];
    char *state=((Moby *)g_mission_moby)->pvars;
    ShipItem *row;
    float icon_x,icon_y,fill_ratio,fill;
    int selection=1, color, result;
    char *message;
    float edge, ammoCount, ammoStart, ammoWidth;
    HudStateData *hud=&g_level_challenge_state_l25;
    char *fmt;
    int textX, textX2;
    hud_draw_fading_icon_pairs_pal(0,selection,selection,selection);
    message=GetLocalizedString(0x10e9);
    sprintf(text,fmt=g_str_hud_message_format,message,hud->paused);
    textX=g_hud_text_x_left-60;
    text_draw_medium(textX,label_y((void *)textX,g_hud_text_y_left-8,g_hud_scale_l25,0.5f,1),0x80808080,text,128);
    message=GetLocalizedString(0x10ea);
    sprintf(text,fmt,message,hud->completed+1);
    textX2=g_hud_text_x_right-60;
    text_draw_medium(textX2,label_y((void *)textX2,g_hud_text_y_right-8,g_hud_scale_l25,0.5f,1),0x80808080,text,128);
    if (g_ui_l25) {
        g_hud_icon_a=image_table_find((char *)g_ui_l25->images,128);
        g_hud_icon_b=image_table_find((char *)g_ui_l25->images,129);
        g_hud_icon_c=image_table_find((char *)g_ui_l25->images,130);
        g_hud_fill_icon_a=image_table_find((char *)g_ui_l25->images,131);
        g_hud_fill_icon_b=image_table_find((char *)g_ui_l25->images,132);
        g_hud_fill_icon_c=image_table_find((char *)g_ui_l25->images,133);
        icon_x=IntToFloat(g_screen_width)*0.5f;
        icon_y=(float)hud_coord(g_hud_mode_l25,200.0f,0.5f,4.0f,selection);
        gfx_draw_scaled_object(g_hud_icon_a,icon_x,icon_y,0x60442d00,1.0f,0.0f);
        gfx_draw_scaled_object(g_hud_icon_b,icon_x,icon_y,0x55f0c070,1.0f,0.0f);
        selection=ship_item_get_owned_level(SHIP_ITEM_SHIELD);
        fill_ratio=IntToFloat(g_ship_items_l25[selection].ammo);
        fill_ratio/=IntToFloat(g_ship_items_l25[selection].start_ammo);
        switch(selection) {
        case 6:
            if(fill_ratio>0.0f) gfx_draw_scaled_object(g_hud_fill_icon_a,icon_x,icon_y,(int)(float)FastTweenColor(0x800000ff,0x8000ff00,fill_ratio),1.0f,0.0f);
            break;
        case 12:
            if(fill_ratio>0.5f) {
                fill_ratio-=0.5f;
                gfx_draw_scaled_object(g_hud_fill_icon_b,icon_x,icon_y,(int)(float)FastTweenColor(0x800000ff,0x8000ff00,fill_ratio+fill_ratio),1.0f,0.0f);
                gfx_draw_scaled_object(g_hud_fill_icon_a,icon_x,icon_y,0x8000ff00,1.0f,0.0f);
            } else if(fill_ratio>0.0f) {
                gfx_draw_scaled_object(g_hud_fill_icon_a,icon_x,icon_y,(int)(float)FastTweenColor(0x800000ff,0x8000ff00,fill_ratio+fill_ratio),1.0f,0.0f);
            }
            break;
        case 14:
            if(fill_ratio>PER_SEC(40)) {
                fill_ratio-=PER_SEC(40);
                gfx_draw_scaled_object(g_hud_fill_icon_c,icon_x,icon_y,(int)(float)FastTweenColor(0x800000ff,0x8000ff00,fill_ratio*3.0f),1.0f,0.0f);
                gfx_draw_scaled_object(g_hud_fill_icon_b,icon_x,icon_y,0x8000ff00,1.0f,0.0f);
                gfx_draw_scaled_object(g_hud_fill_icon_a,icon_x,icon_y,0x8000ff00,1.0f,0.0f);
            } else if(fill_ratio>PER_SEC(20)) {
                fill_ratio-=PER_SEC(20);
                gfx_draw_scaled_object(g_hud_fill_icon_b,icon_x,icon_y,(int)(float)FastTweenColor(0x800000ff,0x8000ff00,fill_ratio*3.0f),1.0f,0.0f);
                gfx_draw_scaled_object(g_hud_fill_icon_a,icon_x,icon_y,0x8000ff00,1.0f,0.0f);
            } else if(fill_ratio>0.0f) {
                gfx_draw_scaled_object(g_hud_fill_icon_a,icon_x,icon_y,(int)(float)FastTweenColor(0x800000ff,0x8000ff00,fill_ratio*3.0f),1.0f,0.0f);
            }
            break;
        }
        fill=(float)((HudState *)&g_level_challenge_state_l25)->health*0.01f;
        if(fill>0.3f) {
            *(int *)((u8 *)state + 0x28)=1;
        } else if(fast_dec_word_timer(state+0x24)) {
            *(int *)((u8 *)state + 0x24)=4; *(int *)((u8 *)state + 0x28)^=1;
        }
        health_colors[1]=FastTweenColor(0x800000ff,0x8000ff00,fill);
        health_colors[0]=0x800000ff;
        edge=fill*200.0f+156.0f;
        if(*(int *)((u8 *)state + 0x28)) gfx_draw_screen_rectangle(156,14,(int)edge,27,1,health_colors);
        selection=ship_item_get_owned_level(SHIP_ITEM_BOOST);
        ammoCount=IntToFloat(g_ship_items_l25[selection].ammo);
        fill=ammoCount/IntToFloat(g_ship_items_l25[selection].max_ammo);
        color=FastTweenColor(0x800000ff,0x8000ff00,fill);
        ammoStart=IntToFloat(450);
        ammoWidth=IntToFloat(386);
        ammoWidth-=IntToFloat(450);
        ammo_colors[0]=0x800000ff; ammo_colors[1]=color;
        ammoWidth*=fill;
        edge=ammoStart+ammoWidth;
        if(fill>0.0f) gfx_draw_screen_rectangle(450,8,(int)edge,19,1,ammo_colors);
        {
        Rgba rect[4]={{0x70,0xc0,0xf0,0x55},{0x70,0xc0,0xf0,0x55},{0x70,0xc0,0xf0,0x55},{0x70,0xc0,0xf0,0x55}};
        Rgba rect1[4]={{0x00,0x2d,0x44,0x60},{0x00,0x2d,0x44,0x60},{0x00,0x2d,0x44,0x60},{0x00,0x2d,0x44,0x60}};
        Rgba rect2[4]={{0x80,0x80,0x80,0x80},{0x80,0x80,0x80,0x80},{0x80,0x80,0x80,0x80},{0x80,0x80,0x80,0x80}};
        hud_draw_sprite_gradient(GetIconFrame(0xea97,1),21,7,30,30,rect1);
        hud_draw_sprite_gradient(GetIconFrame(0xea97,0),21,7,30,30,rect);
        row=&g_ship_items_l25[ship_item_get_owned_level(g_hud_selected_weapon)];
        hud_draw_sprite_gradient(GetIconFrame(0xea97,row->icon),21,7,30,30,rect2);
        hud_draw_sprite_gradient(GetIconFrame(0xea97,1),462,9,30,30,rect1);
        row=&g_ship_items_l25[ship_item_get_owned_level(SHIP_ITEM_BOOST)];
        hud_draw_sprite_gradient(GetIconFrame(0xea97,row->icon),462,9,30,30,rect2);
        }
        sprintf(text,g_str_hud_ammo_format_l25,g_ship_items_l25[ship_item_get_owned_level(g_hud_selected_weapon)].ammo,g_ship_items_l25[ship_item_get_owned_level(g_hud_selected_weapon)].max_ammo);
        text_draw_small(67,5,0x80808080,text,128);
        level_set_counter_plus_one_pal(2);
        result=level_lookup_step_table();
        if(result>=0) {
            g_ship_items_l25[ship_item_get_owned_level(g_hud_selected_weapon)].is_active=0;
            g_hud_selected_weapon=result;
            g_ship_items_l25[ship_item_get_owned_level(result)].is_active=1;
        }
        gfx_draw_scaled_object(g_hud_icon_c,icon_x,icon_y,0x80f0f0f0,1.0f,0.0f);
    }
    menu_draw_top_panel_pal();
    {
    char *dark_sprite, *light_sprite;
    int sprite_y;
    float sprite_x;
    dark_sprite=image_table_find((char *)g_ui_l25->images,186);
    state=image_table_find((char *)g_ui_l25->images,187);   /* the second texture reuses state */
    light_sprite=image_table_find((char *)g_ui_l25->images,188);
    sprite_x=g_hud_marker_x_l25+4.0f;
    sprite_y=label_y(dark_sprite,g_hud_marker_y_l25+4.0f,g_hud_scale_l25,0.5f,1);
    gfx_draw_scaled_object(dark_sprite,sprite_x,(float)sprite_y,0x60442d00,0.8f,0.0f);
    sprite_x=g_hud_marker_x_l25+4.0f;
    sprite_y=label_y(state,g_hud_marker_y_l25+4.0f,g_hud_scale_l25,0.5f,1);
    gfx_draw_scaled_object(state,sprite_x,(float)sprite_y,0x60241700,0.8f,0.0f);
    sprite_x=g_hud_marker_x_l25+4.0f;
    sprite_y=label_y(light_sprite,g_hud_marker_y_l25+4.0f,g_hud_scale_l25,0.5f,1);
    gfx_draw_scaled_object(light_sprite,sprite_x,(float)sprite_y,0x55f0c070,0.8f,0.0f);
    }
    hud_draw_object_markers();
    return 1;
}
