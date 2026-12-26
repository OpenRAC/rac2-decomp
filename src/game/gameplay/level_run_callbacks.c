#include "common.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "globals/map_overlay_state.h"
#include "globals/ref_l000030cfe001.h"
extern int g_skip_frame_updates[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern char *g_ui[] __attribute__((sda));
extern int update_ship_weapon_menu(void);
extern unsigned int menu_get_saved_state(void);
extern void level_run_update(void);

typedef int (*Fn)(void);

/* The part of UiState (structs/ui.h) from 0x38000 on: the compiler reaches the hooks from there. */
typedef struct { void *update; int pad; } Slot;
typedef struct {
    char pad0[0x7350];
    void *update;
    char pad1[0x7368 - 0x7354];
    void *update_hook;
    char pad2[0x7370 - 0x736C];
    Slot hooks[4];
    Slot late_hooks[2];
} Sub;

/* Runs the per-frame level callbacks and draws or updates the level, unless a callback asks to stop. */
void level_run_callbacks(void)
{
    int i;
    int result;
    Sub *sub;
    Fn fn;
    char *g;

    if (g_skip_frame_updates[0] != 0)
        return;

    if (g_ui[0] != 0) {
        update_ship_weapon_menu();
        fn = (Fn)((Sub *)(g_ui[0] + 0x38000))->update_hook;
        if (fn != 0) {
            if (fn() != 0)
                return;
        }
        result = 0;
        for (i = 0; i < 4; i++) {
            sub = (Sub *)(g_ui[0] + 0x38000);
            if (sub->hooks[i].update != 0)
                result |= ((Fn *)(g_ui[0] + 0x3F370))[i * 2]();
        }
        if (result != 0)
            return;
        for (i = 0; i < 2; i++) {
            sub = (Sub *)(g_ui[0] + 0x38000);
            if (sub->late_hooks[i].update != 0)
                result |= ((Fn *)(g_ui[0] + 0x3F390))[i * 2]();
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
    g = g_ui[0];
    if (g != 0) {
        Sub *b = g + 0x38000;
        g = (char *)b->update;
        ((Fn)g)();
        level_run_update();
    }
}

/* level_run_callbacks_and_draw: the same level-object callback tables as level_run_callbacks, but at
   different offsets, plus a camera projection scale written around a call. */
extern int ref_L00_0030CFE0_00[] __attribute__((sda));
extern void hud_update_letterbox_bars(void);
extern void resident_circle_menu_draw(void);
extern void resident_hud_update_subobject_alt(void);

typedef unsigned int (*Cb)(void);

typedef struct { void *draw; int pad; } SlotBf;
typedef struct {
    char pad0[0x734C];
    void *draw;
    char pad1[0x736C - 0x7350];
    void *draw_hook;
    char pad2[0x7374 - 0x7370];
    SlotBf hooks[4];
    SlotBf late_hooks[2];
} SubBf;

/* The same table seen from its other end: the callback pointer is the second word. */
typedef struct { int pad; void *fn; } FnBf;

/* The camera object: its projection scale is at +0xB0. */
extern RefL000030cfe001 ref_L00_0030CFE0_01;

/* Like the previous routine, but also draws the level with a temporary camera scale. */
void level_run_callbacks_and_draw(void)
{
    int result;
    int i;
    Cb fn;
    SubBf *sub;
    char *g;
    float saved;

    if (ref_L00_0030CFE0_00[0] != 0)
        return;

    if (g_ui[0] != 0) {
        hud_update_letterbox_bars();
        result = 0;
        resident_circle_menu_draw();

        fn = (Cb)((SubBf *)(g_ui[0] + 0x38000))->draw_hook;
        if (fn != 0)
            result = fn() != 0;

        for (i = 0; i < 4; i++) {
            sub = (SubBf *)(g_ui[0] + 0x38000);
            if (sub->hooks[i].draw != 0)
                result |= ((Cb)((FnBf *)(g_ui[0] + 0x3F370))[i].fn)();
        }

        for (i = 0; i < 2; i++) {
            sub = (SubBf *)(g_ui[0] + 0x38000);
            if (sub->late_hooks[i].draw != 0)
                result |= ((Cb)((FnBf *)(g_ui[0] + 0x3F390))[i].fn)();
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

    g = g_ui[0];
    if (g != 0) {
        SubBf *b = g + 0x38000;
        g = (char *)b->draw;
        ((Cb)g)();
        saved = ref_L00_0030CFE0_01.scale;
        ref_L00_0030CFE0_01.scale = 0.62f;
        UpdateViewContext();
        resident_hud_update_subobject_alt();
        ref_L00_0030CFE0_01.scale = saved;
        UpdateViewContext();
    }
}

typedef struct Entry {
    short id;
    short a;
    int ka;
    short b;
    short pad0A;
    int kb;
    unsigned short flags;
    char pad12[10];
    int (*fn)(int);
    int arg;
    short state;
    short result;
} Entry;
extern MapOverlayState g_map_overlay_state;
extern Entry *g_level_mission_lists[];
typedef struct { int unused; int count; Entry *list; } State;
extern State g_menu_entry_list_state[] __attribute__((sda));
extern unsigned char g_map_unlocked_flags[] MACRO_ADDR;
extern int progress_condition_met(int, int);

/* Updates the state of each entry in the current list, runs their checks, and returns 1 when none are still pending. */
int menu_update_entry_states(void)
{
    Entry *e;

    g_menu_entry_list_state[0].list = g_level_mission_lists[g_map_overlay_state.level];
    if (g_menu_entry_list_state[0].list == 0)
        return 0;
    e = g_menu_entry_list_state[0].list;
    for (; e->id != 0; e++) {
        if ((e->flags & 4) && g_map_unlocked_flags[g_map_overlay_state.level] == 0) {
            e->state = 0;
            continue;
        }
        if (progress_condition_met(e->a, e->ka) == 0)
            e->state = 0;
        else if (progress_condition_met(e->b, e->kb) == 0)
            e->state = 1;
        else
            e->state = 2;
    }
    for (e = g_menu_entry_list_state[0].list; e->id != 0; e++) {
        if (e->fn != 0)
            e->result = e->fn(e->arg);
    }
    g_menu_entry_list_state[0].count = 0;
    for (e = g_menu_entry_list_state[0].list; e->id != 0; e++) {
        if (e->state == 1 && (e->flags & 2) == 0)
            g_menu_entry_list_state[0].count++;
    }
    return g_menu_entry_list_state[0].count == 0;
}
