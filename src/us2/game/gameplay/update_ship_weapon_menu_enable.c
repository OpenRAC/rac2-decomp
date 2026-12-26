#include "common.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/hero.h"
#include "game/ui.h"
#include "game/render.h"

extern char *g_ui[] __attribute__((sda));
extern int g_ship_weapon_menu_enabled __attribute__((sda));
extern char g_ship_weapon_menu_list __attribute__((sda));
extern char g_ship_weapon_menu_circle __attribute__((sda));
extern char g_ship_weapon_menu_items[];
extern void mission_select_reset_us2(void), refresh_ship_weapon_menu_items_us2(void);
extern void menu_set_field_144(void *, int);
extern void circle_menu_init_entries_us2(void *,void *,void *);
extern void circle_menu_set_radius_us2(void *,float);
extern void circle_menu_set_selection_us2(void *,int);

extern int ref_US2_0029C818_00(void), ref_US2_0029C818_00(void);
extern int ref_US2_0029C818_01(void), ref_US2_0029C818_01(void);

/* Checks whether mission select should be on; when that changes, resets it and, when turning on, sets up the circle menu and its items. */
void update_ship_weapon_menu_enable_us2(void) {
 int enabled;
 if (g_ui[0] != 0) {
  enabled=0;
  if(ref_US2_0029C818_00()) enabled=ref_US2_0029C818_01()!=0;
  if(g_ship_weapon_menu_enabled != enabled) {
   mission_select_reset_us2();
   g_ship_weapon_menu_enabled=enabled;
   if(enabled==1) {
    menu_set_field_144(g_ui[0]+0x3CD48,(int)&g_ship_weapon_menu_list);
    circle_menu_init_entries_us2(g_ui[0]+0x3F7B0,&g_ship_weapon_menu_circle,g_ship_weapon_menu_items);
    circle_menu_set_radius_us2(g_ui[0]+0x3F7B0,36.0f);
    circle_menu_set_selection_us2(g_ui[0]+0x3F7B0,-1);
    refresh_ship_weapon_menu_items_us2();
   }
  }
 }
}

extern int g_skip_frame_updates[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern int update_ship_weapon_menu_us2(void);
extern unsigned int menu_get_saved_state(void);
extern void level_run_update_us2(void);
typedef int (*Fn)(void);
typedef struct { void *update; int pad; } Slot;
typedef struct {
    char pad0[0x79D8];
    void *update;
    char pad1[0x7368 - 0x7354];
    void *update_hook;
    char pad2[0x7370 - 0x736C];
    Slot hooks[4];
    Slot late_hooks[2];
} Sub;

/* Runs the resident menu callbacks and then the level update; stops early when a callback or the game mode says so. */
void resident_menus_update_us2(void)
{
    int i;
    int result;
    Sub *sub;
    Fn fn;
    char *resident;

    if (g_skip_frame_updates[0] != 0)
        return;

    if (g_ui[0] != 0) {
        update_ship_weapon_menu_us2();
        fn = (Fn)((Sub *)(g_ui[0] + 0x38000))->update_hook;
        if (fn != 0) {
            if (fn() != 0)
                return;
        }
        result = 0;
        for (i = 0; i < 4; i++) {
            sub = (Sub *)(g_ui[0] + 0x38000);
            if (sub->hooks[i].update != 0)
                result |= ((Fn *)(g_ui[0] + 0x3F9F8))[i * 2]();
        }
        if (result != 0)
            return;
        for (i = 0; i < 2; i++) {
            sub = (Sub *)(g_ui[0] + 0x38000);
            if (sub->late_hooks[i].update != 0)
                result |= ((Fn *)(g_ui[0] + 0x3FA18))[i * 2]();
        }
        if (result != 0)
            return;
    }
    if (g_current_game_mode[0] != GAME_MODE_PLAY && g_current_game_mode[0] != GAME_MODE_VENDOR) {
        if (g_current_game_mode[0] == GAME_MODE_MESSAGE) {
            if (menu_get_saved_state() != 7)
                return;
        }
    }
    resident = g_ui[0];
    if (resident != 0) {
        Sub *b = resident + 0x38000;
        resident = (char *)b->update;
        ((Fn)resident)();
        level_run_update_us2();
    }
}

/* ship_weapon_menu_draw_us2, the v2.00 copy of resident_circle_menu_draw: the same C with one more test and the menu's new offset. */
extern int g_ship_weapon_menu_depth __attribute__((sda));
extern int g_notice_owner;
extern void circle_menu_draw_us2(void *);

void ship_weapon_menu_draw_us2(void) {
    if (g_ship_weapon_menu_depth != 0 && g_hero.move_lock_timer == 0 && g_notice_owner == 0 && g_ship_weapon_menu_enabled != 0 && g_ui[0] != 0)
        circle_menu_draw_us2(g_ui[0] + 0x3F7B0);
}

/* resident_menus_draw_us2, the v2.00 copy of level_run_callbacks_and_draw: the callback tables at their new offsets,
   a menu test before them and the camera scale moved out to hud_draw_scaled_us2. */
extern int g_current_map_index[] __attribute__((sda));
extern void hud_update_letterbox_bars(void);
extern void hud_draw_scaled_us2(void);
extern int ref_US2_0029CD18_00(int);

typedef unsigned int (*CbCd)(void);
typedef struct { void *update; int pad; } SlotCd;
typedef struct {
    char pad0[0x79D4];
    void *update;
    char pad1[0x79F4 - 0x79D8];
    void *update_hook;
    char pad2[0x79FC - 0x79F8];
    SlotCd hooks[4];
    SlotCd late_hooks[2];
} SubCd;

/* The same table seen from its other end: the callback pointer is the second word. */
typedef struct { int pad; void *fn; } FnCd;

void resident_menus_draw_us2(void)
{
    int result;
    int i;
    CbCd fn;
    SubCd *sub;
    char *resident;

    if (g_skip_frame_updates[0] != 0)
        return;

    if (g_ui[0] != 0) {
        if (g_current_game_mode[0] == GAME_MODE_MESSAGE) {
            if (menu_get_mode() == 8)
                return;
        }

        hud_update_letterbox_bars();
        result = 0;
        ship_weapon_menu_draw_us2();

        fn = (CbCd)((SubCd *)(g_ui[0] + 0x38000))->update_hook;
        if (fn != 0)
            result = fn() != 0;

        for (i = 0; i < 4; i++) {
            sub = (SubCd *)(g_ui[0] + 0x38000);
            if (sub->hooks[i].update != 0)
                result |= ((CbCd)((FnCd *)(g_ui[0] + 0x3F9F8))[i].fn)();
        }

        for (i = 0; i < 2; i++) {
            sub = (SubCd *)(g_ui[0] + 0x38000);
            if (sub->late_hooks[i].update != 0)
                result |= ((CbCd)((FnCd *)(g_ui[0] + 0x3FA18))[i].fn)();
        }

        if (result != 0) {
            if (g_current_map_index[0] == LEVEL_TABORA || g_current_map_index[0] == LEVEL_GRELBIN) {
                if (ref_US2_0029CD18_00(2))
                    hud_draw_scaled_us2();
            }
        }

        if (result != 0)
            return;
    }
    if (g_current_game_mode[0] != GAME_MODE_PLAY && g_current_game_mode[0] != GAME_MODE_VENDOR) {
        if (g_current_game_mode[0] == GAME_MODE_MESSAGE) {
            if (menu_get_saved_state() != 7)
                return;
        }
    }

    resident = g_ui[0];
    if (resident != 0) {
        SubCd *b = resident + 0x38000;
        resident = (char *)b->update;
        ((CbCd)resident)();
        hud_draw_scaled_us2();
    }
}
