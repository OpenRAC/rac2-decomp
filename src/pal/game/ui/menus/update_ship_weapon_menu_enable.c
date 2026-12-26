#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui[] __attribute__((sda));
extern int g_ship_weapon_menu_enabled __attribute__((sda));
extern char g_ship_weapon_menu_list __attribute__((sda));
extern char g_ship_weapon_menu_circle __attribute__((sda));
extern char g_ship_weapon_menu_items[];
extern int level_is_mode_in_set(void), level_run_mode_update_zero(void);
extern void menu_clear_level_choice(void), refresh_ship_weapon_menu_items_pal(void);
extern void menu_set_field_144(void *, int);
extern void circle_menu_init_entries_pal(void *,void *,void *);
extern void circle_menu_set_radius_pal(void *,float);
extern void circle_menu_set_selection_pal(void *,int);

/* Turns the mission select menu on or off to match the current mode, setting up the circle menu when it turns on. */
void update_ship_weapon_menu_enable_pal(void) {
 int enabled;
 if (g_ui[0] != 0) {
  enabled=0;
  if(level_is_mode_in_set()) enabled=level_run_mode_update_zero()!=0;
  if(g_ship_weapon_menu_enabled != enabled) {
   menu_clear_level_choice();
   g_ship_weapon_menu_enabled=enabled;
   if(enabled==1) {
    menu_set_field_144(&g_ui[0]->direction_list,(int)&g_ship_weapon_menu_list);
    circle_menu_init_entries_pal(&g_ui[0]->circle_menu,&g_ship_weapon_menu_circle,g_ship_weapon_menu_items);
    circle_menu_set_radius_pal(&g_ui[0]->circle_menu,36.0f);
    circle_menu_set_selection_pal(&g_ui[0]->circle_menu,-1);
    refresh_ship_weapon_menu_items_pal();
   }
  }
 }
}
