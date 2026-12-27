#include "common.h"
#include "globals/request_queue.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/audio.h"
#include "globals/page_preview.h"
#include "globals/map_overlay_state.h"
/* mission_list_update_us2, the USA v2.00 copy of mission_list_update: the same C, where opening a page's
   special screen also requires the active menu to be g_page_planet_missions or g_page_map. */
#include "structs/menu.h"
#include "structs/pad.h"

typedef struct {
    u8 pad0[8];
    int field8;             /* 0x08 */
    u8 padC[8];
    u8 *owner;              /* 0x14: active menu screen */
    int current;            /* 0x18 */
    u8 pad1C[0xC];
    int saved;              /* 0x28 */
    u8 pad2C[0xAF];
    u8 active;              /* 0xDB */
    u8 padDC[0x18];
    int page;               /* 0xF4 */
    u8 padF8[8];
    u8 *savedOwner;         /* 0x100 */
    int savedCurrent;       /* 0x104 */
    u8 pad108[0x2C];
    int lock;               /* 0x134 */
    u8 pad138[8];
    int savedMode;          /* 0x140 */
} PageRoot;

typedef struct {
    u8 pad[0x230];
    int page;               /* 0x230: current page, 0..27 */
} PageMap;

typedef struct {
    u8 pad[0x30];
    int selection[28];      /* 0x30: selected row per page */
    int count;              /* 0xA0: rows on the current page */
} PageMenu;

extern MapOverlayState g_map_overlay_state;

extern PagePreview g_page_preview;
extern u8 g_page_planet_missions[];
extern u8 g_page_map[];
extern u8 g_map_visited_flags[] MACRO_ADDR;  /* page available, one byte per page */
extern int g_scene_played_bits[];            /* flag bits: bit (n & 31) of word n >> 2 */
extern int g_level_page_entry_value[];
extern int g_loader_state_word;
extern int g_current_map_index __attribute__((sda));
extern int g_vram_frame_base __attribute__((sda));
extern RequestQueue g_request_queue;

extern int menu_list_active_entries_us2(int *, int *, int *, int);

/* Handles buttons on the page list: moves between pages and rows, goes back, or opens the page's own screen. */
int mission_list_update_us2(PageMenu *menu)
{
    int previous_page, row_count, old_selection, next_page, mapped;
    MapOverlayState *map;

    previous_page = g_map_overlay_state.level;
    if (g_menu_system.current->focus != menu) {
        if (g_map_overlay_state.level < 28)
            menu->selection[g_map_overlay_state.level] = -1;
        return 0;
    }
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_R3 | PAD_START)) && !g_menu_system.close_locked && (s32)g_menu_system.current != g_page_planet_missions)
        return 1;

    /* Next and previous_page available page. */
    if (g_pad_state.pressed_unmasked & PAD_R1) {
        for (next_page = g_map_overlay_state.level + 1; next_page < 28; next_page++) {
            if (g_map_visited_flags[next_page] || g_current_map_index == next_page) {
                if (map_find_table_index(next_page) < 0)
                    return 0;
                map_set_current_and_refresh(next_page);
                break;
            }
        }
    }
    if (g_pad_state.pressed_unmasked & PAD_L1) {
        for (next_page = g_map_overlay_state.level - 1; next_page >= 0; next_page--) {
            if (g_map_visited_flags[next_page] || g_current_map_index == next_page) {
                if (map_find_table_index(next_page) < 0)
                    return 0;
                map_set_current_and_refresh(next_page);
                break;
            }
        }
    }
    if (g_map_overlay_state.level != previous_page) {
        snd_play_from_global_bank(3, 0, 0);
        menu_update_entry_states();
    }

    /* Rows of the page, written to the scratchpad. */
    row_count = menu_list_active_entries_us2((int *)0x70000000, 0, (int *)0x70000100, 1);
    menu->count = row_count;
    if (row_count) {
        u32 buttons = g_pad_state.pressed_unmasked;
        int *selections = menu->selection;
        {
            int *entry = &selections[g_map_overlay_state.level];
            old_selection = *entry;
            if (buttons & 0x1000)
                *entry = (old_selection + row_count - 1) % row_count;
        }
        if (buttons & 0x4000) {
            int *entry = &selections[g_map_overlay_state.level];
            *entry = (*entry + 1) % menu->count;
        }
        {
            int *entry = &selections[g_map_overlay_state.level];
            if (*entry != old_selection)
                snd_play_from_global_bank(3, 0, 0);
        }
        if ((buttons & 0x5000) || g_map_overlay_state.level != previous_page) {
            int *entry;
            g_page_preview.timer = -576;
            entry = &selections[g_map_overlay_state.level];
            g_page_preview.item = ((int *)0x70000000)[*entry];
            *g_level_page_entry_value = ((int *)0x70000100)[*entry];
        }
    } else {
        g_page_preview.item = 0;
        *g_level_page_entry_value = -1;
    }

    /* Back. */
    if ((g_pad_state.pressed_unmasked & PAD_TRIANGLE) && (s32)g_menu_system.current != g_page_planet_missions) {
        return menu_go_back();
    }

    /* Open the page's special screen. */
    if ((g_pad_state.pressed_unmasked & PAD_CIRCLE) && g_map_overlay_state.level >= 0) {
        if (g_menu_system.map_is_read)
            return 0;
        if (g_map_overlay_state.level == 0)
            mapped = 21;
        else if (g_map_overlay_state.level == 24)
            mapped = 0;
        else
            mapped = g_map_overlay_state.level;
        map = ((PageMap *)&g_map_overlay_state);
        if (map->level >= 0) {
            unsigned int word = (unsigned)mapped >> 2;
            int bit = 1 << (mapped & 0x1F);
            if (g_scene_played_bits[word] & bit) {
                MenuSystem *root = ((PageRoot *)&g_menu_system);
                if ((u8 *)root->current != g_page_planet_missions && (u8 *)root->current != g_page_map)
                    return 0;
                g_vram_frame_base = root->saved_texture_start;
                menu_restore_saved_screen_image(0);
                root->saved_decode_mode = g_loader_state_word;
                root->return_page = root->current;
                root->action_value = map->level;
                root->return_kind = root->opened_as;
                g_loader_state_word = 2;
                req_push_queue(&g_request_queue, mapped);
                req_launch_queued(&g_request_queue);
                return 1;
            }
        }
    }
    return 0;
}
