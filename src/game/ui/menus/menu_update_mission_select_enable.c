#include "common.h"
#include "structs/ui.h"
#include "game/render.h"

extern UiState *g_ui[] __attribute__((sda));
extern int g_ship_weapon_menu_enabled __attribute__((sda));
extern char g_ship_weapon_menu_list __attribute__((sda));
extern char g_ship_weapon_menu_circle __attribute__((sda));
extern char g_ship_weapon_menu_items[];
extern void menu_clear_level_choice(void), refresh_ship_weapon_menu_items(void);
extern void menu_set_field_144(void *, int);
extern void circle_menu_init_entries(void *,void *,void *);
extern void circle_menu_set_radius(void *,float);
extern void circle_menu_set_selection(void *,int);
/* Switches the ship's weapon wheel on or off when the setting changes, and builds its list when it turns on. */
void update_ship_weapon_menu_enable(void) {
 int enabled;
 if (g_ui[0] != 0) {
  enabled=0;
  if(stub_empty_23()) enabled=stub_empty_24()!=0;
  if(g_ship_weapon_menu_enabled != enabled) {
   menu_clear_level_choice();
   g_ship_weapon_menu_enabled=enabled;
   if(enabled==1) {
    menu_set_field_144(&g_ui[0]->direction_list,(int)&g_ship_weapon_menu_list);
    circle_menu_init_entries(&g_ui[0]->circle_menu,&g_ship_weapon_menu_circle,g_ship_weapon_menu_items);
    circle_menu_set_radius(&g_ui[0]->circle_menu,36.0f);
    circle_menu_set_selection(&g_ui[0]->circle_menu,-1);
    refresh_ship_weapon_menu_items();
   }
  }
 }
}
