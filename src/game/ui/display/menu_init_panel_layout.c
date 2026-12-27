#include "common.h"
#include "structs/hud.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"


extern void weapon_menu_init_slots(void);

/* authored C for independently verified level-native body */
/* Sets up a pop-up menu panel with its size and starting values. */
void menu_init_panel_layout(HudElement *panel) {
 weapon_menu_init_slots();
 panel->w=210;
 panel->h=200;
 panel->shown=-2;
 panel->target=30;
 panel->anim.x_offset=0;
 panel->anim.y_offset=0;
 *(s32 *)panel->fade=0;
}


extern int hud_screen_position(void *, int *, int *);
extern void hud_offset_element_for_slide(void *, int *, int *, int, int);
extern int GetIconFrame(int, int);
extern void hud_draw_sprite_sized_texture(int,int,int,int,int,int);
extern void hud_draw_sprite(int,int,int,int,int,int);
/* Draws a progress bar panel whose fill width follows how far along the value is. */
int menu_draw_progress_bar_panel(HudElement *panel) {
 int x=panel->x, y=panel->y;
 int fillWidth;
 panel->w=256; panel->h=64;
 hud_screen_position(panel,&x,&y);
 hud_offset_element_for_slide(panel,&x,&y,panel->slide,0);
 fillWidth=panel->shown*221 / panel->max+27;
 hud_draw_sprite_sized_texture(GetIconFrame(0x7558,1),x,y,fillWidth,64,128);
 hud_draw_sprite(GetIconFrame(0x7558,0),x,y,256,64,128);
 hud_draw_sprite(GetIconFrame(0x7558,2),x,y,32,32,g_hero.vehicle_triangle_cooldown?128:0);
 return panel->w;
}

/* Sets up a small menu panel with its size and timer. */
void hud_init_counter_32x32(HudElement *panel) {
    extern void hud_init_counter_values(HudElement *);

    panel->w = 32;
    panel->timer = 150;
    panel->h = 32;
    hud_init_counter_values(panel);
}

/* Does nothing and returns zero. */
int hud_return_zero(void) {
    return 0;
}


extern HudElement g_hud_elements[];

/* The retail loads this one through a lui/lw pair of its own. */
extern int g_hud_keep_all_visible __attribute__((sda));

extern void hud_finish_element_setup(HudElement *);

extern void weapon_menu_update_entry(void);

/* Walks the records, caps their timers, moves their positions on, and lets a
   record run its own handler. */
/* Counts down the timers of the thirteen HUD records and runs each record's own handler when asked. */
int hud_update_record_timers(int runHandlers)
{
    HudElement *element;
    HudElement *end;
    int count = 0;

    weapon_menu_update_entry();
    element = g_hud_elements;
    end = &g_hud_elements[HUD_ELEMENT_COUNT];
    do {
        int timer;

        if ((element->flags & HUD_KEEP_VISIBLE) || g_hud_keep_all_visible) {
            timer = element->timer;
            if (timer < 10) {
                element->timer = 10;
            }
            timer = element->timer;
        } else {
            timer = element->timer;
        }

        if (timer > 0) {
            timer = timer - 1;
            element->timer = timer;
            if (timer > 0) {
                count++;
                if (element->slide < HUD_SLIDE_MAX) {
                    element->slide = element->slide + 1;
                }
            } else if (element->slide > HUD_SLIDE_HIDDEN) {
                element->slide = element->slide - 1;
            }
        } else if (element->slide > HUD_SLIDE_HIDDEN) {
            element->slide = element->slide - 1;
        }

        if (element->pending != 0) {
            if (element->slide == HUD_SLIDE_HIDDEN) {
                hud_finish_element_setup(element);
            }
        }

        if (runHandlers != 0) {
            HudElementFunc handler = element->update;
            if (handler) {
                handler(element);
            }
        }
        element++;
    } while ((int)element < (int)end);
    return count;
}

extern WeaponRow g_weapon_usable_record_table[];
/* Gives the selected weapon, or zero when it cannot be used right now. */
int weapon_get_usable_selected(void)
{
    int selected = g_hero.items[0].item_id;
    int blocked = g_hero.vehicle_mode;
    unsigned int index = g_item_slot_to_record[selected];
    if (g_weapon_usable_record_table[index].round_price == 0) selected = 0;
    if (blocked) selected = 0;
    return selected;
}
