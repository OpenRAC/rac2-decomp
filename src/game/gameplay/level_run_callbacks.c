#include "common.h"
/* func_0029BCD8 is in 0029BCC8-g8.c (it reaches small data through $gp). */

extern int g_skip_frame_updates[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern char *g_resident_data_base[] __attribute__((sda));
extern int UpdateMissionSelectionMenu(void);
extern unsigned int menu_get_saved_state(void);
extern void level_run_update(void);

typedef int (*Fn)(void);

/* The level object D_001A8CFC points at: the callback tables live at +0x38000. */
typedef struct { void *cb; int pad; } Slot;
typedef struct {
    char pad0[0x7350];
    void *cb1;
    char pad1[0x7368 - 0x7354];
    void *cb2;
    char pad2[0x7370 - 0x736C];
    Slot slot[4];
    Slot slot2[2];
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

    if (g_resident_data_base[0] == 0)
        goto states;
    UpdateMissionSelectionMenu();
    fn = (Fn)((Sub *)(g_resident_data_base[0] + 0x38000))->cb2;
    if (fn != 0) {
        if (fn() != 0)
            return;
    }
    result = 0;
    for (i = 0; i < 4; i++) {
        sub = (Sub *)(g_resident_data_base[0] + 0x38000);
        if (sub->slot[i].cb != 0)
            result |= ((Fn *)(g_resident_data_base[0] + 0x3F370))[i * 2]();
    }
    if (result != 0)
        return;
    for (i = 0; i < 2; i++) {
        sub = (Sub *)(g_resident_data_base[0] + 0x38000);
        if (sub->slot2[i].cb != 0)
            result |= ((Fn *)(g_resident_data_base[0] + 0x3F390))[i * 2]();
    }
    if (result != 0)
        return;
states:
    if (g_current_game_mode[0] != 0 && g_current_game_mode[0] != 5) {
        if (g_current_game_mode[0] == 4) {
            if (menu_get_saved_state() != 7)
                return;
        }
    }
    g = g_resident_data_base[0];
    if (g != 0) {
        char *b = g + 0x38000;
        g = (char *)((Sub *)b)->cb1;
        ((Fn)g)();
        level_run_update();
    }
}

/* func_0029BF08: the same level-object callback tables as func_0029BCD8, but at
   different offsets, plus a camera projection scale written around a call. */
extern int ref_L00_0030CFE0_00[] __attribute__((sda));
extern void hud_update_letterbox_bars(void);
extern void resident_circle_menu_draw(void);
extern void resident_hud_update_subobject_alt(void);
extern void UpdateViewContext(void);

typedef unsigned int (*Cb)(void);

typedef struct { void *cb; int pad; } SlotBf;
typedef struct {
    char pad0[0x734C];
    void *cb1;
    char pad1[0x736C - 0x7350];
    void *cb2;
    char pad2[0x7374 - 0x7370];
    SlotBf slot[4];
    SlotBf slot2[2];
} SubBf;

/* The same table seen from its other end: the callback pointer is the second word. */
typedef struct { int pad; void *fn; } FnBf;

typedef struct { char pad[0xB0]; float scale; } CamBf;

/* The camera object: its projection scale is at +0xB0. */
extern CamBf ref_L00_0030CFE0_01;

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

    if (g_resident_data_base[0] == 0)
        goto states;

    hud_update_letterbox_bars();
    result = 0;
    resident_circle_menu_draw();

    fn = (Cb)((SubBf *)(g_resident_data_base[0] + 0x38000))->cb2;
    if (fn != 0)
        result = fn() != 0;

    for (i = 0; i < 4; i++) {
        sub = (SubBf *)(g_resident_data_base[0] + 0x38000);
        if (sub->slot[i].cb != 0)
            result |= ((Cb)((FnBf *)(g_resident_data_base[0] + 0x3F370))[i].fn)();
    }

    for (i = 0; i < 2; i++) {
        sub = (SubBf *)(g_resident_data_base[0] + 0x38000);
        if (sub->slot2[i].cb != 0)
            result |= ((Cb)((FnBf *)(g_resident_data_base[0] + 0x3F390))[i].fn)();
    }

    if (result != 0)
        return;

states:
    if (g_current_game_mode[0] != 0 && g_current_game_mode[0] != 5) {
        if (g_current_game_mode[0] == 4) {
            if (menu_get_saved_state() != 7)
                return;
        }
    }

    g = g_resident_data_base[0];
    if (g != 0) {
        char *b = g + 0x38000;
        g = (char *)((SubBf *)b)->cb1;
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
typedef struct { char pad[0x230]; int index; } Base;
extern Base g_map_overlay_state;
extern Entry *g_map_entry_lists[];
typedef struct { int unused; int count; Entry *list; } State;
extern State g_menu_entry_list_state[] __attribute__((sda));
extern unsigned char g_map_unlocked_flags[] MACRO_ADDR;
extern int progress_condition_met(int, int);

/* Updates the state of each entry in the current list, runs their checks, and returns 1 when none are still pending. */
int menu_update_entry_states(void)
{
    Entry *e;

    g_menu_entry_list_state[0].list = g_map_entry_lists[g_map_overlay_state.index];
    if (g_menu_entry_list_state[0].list == 0)
        return 0;
    e = g_menu_entry_list_state[0].list;
    for (; e->id != 0; e++) {
        if ((e->flags & 4) && g_map_unlocked_flags[g_map_overlay_state.index] == 0) {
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
