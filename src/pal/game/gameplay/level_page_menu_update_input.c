#include "include_asm.h"
#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"


typedef struct {
    u8 pad[0x230];
    int page;               /* 0x230: current page, 0..27 */
} PageMap;


typedef struct {
    u8 pad[0x30];
    int selection[28];      /* 0x30: selected row per page */
    int count;              /* 0xA0: rows on the current page */
} PageMenu;

typedef struct {
    char pad[0x34];
    int item;               /* 0x34 */
    int pad38;
    int timer;              /* 0x3C */
} PagePreview;

extern char g_map_overlay_state[];
extern PadState g_pad_state;

extern PagePreview g_page_preview;
extern u8 g_page_planet_missions[];
extern u8 g_map_visited_flags[] MACRO_ADDR;  /* page available, one byte per page */
extern int g_request_flag_table[];            /* flag bits: bit (n & 31) of word n >> 2 */
extern int g_level_page_entry_value[];
extern int g_loader_state_word;
extern int g_current_map_index __attribute__((sda));
extern int g_vram_frame_base __attribute__((sda));
extern char g_loader_movie[];

extern int map_find_table_index(int);
extern void map_set_current_and_refresh(int);
extern int snd_play_from_global_bank(int, int, void *);
extern int menu_update_entry_states(void);
extern int menu_list_active_entries(int *, int *, int *, int);
extern void menu_restore_saved_screen_image(int);
extern int req_push_queue(char *, int);
extern int req_launch_queued(char *);

/* Handles buttons on the page list: moves between pages and rows, goes back, or opens the page's own screen. */
int mission_list_update_pal(PageMenu *menu)
{
    int previous, count, old, next, mapped;

    previous = ((PageMap *)g_map_overlay_state)->page;
    if (g_menu_system.current->focus != menu) {
        if (((PageMap *)g_map_overlay_state)->page < 28)
            menu->selection[((PageMap *)g_map_overlay_state)->page] = -1;
        return 0;
    }
    if ((g_pad_state.pressed_unmasked & (PAD_SELECT | PAD_R3 | PAD_START)) && !g_menu_system.close_locked && (s32)g_menu_system.current != g_page_planet_missions)
        return 1;

    /* Next and previous available page. */
    if (g_pad_state.pressed_unmasked & PAD_R1) {
        for (next = ((PageMap *)g_map_overlay_state)->page + 1; next < 28; next++) {
            if (g_map_visited_flags[next] || g_current_map_index == next) {
                if (map_find_table_index(next) < 0)
                    return 0;
                map_set_current_and_refresh(next);
                break;
            }
        }
    }
    if (g_pad_state.pressed_unmasked & PAD_L1) {
        for (next = ((PageMap *)g_map_overlay_state)->page - 1; next >= 0; next--) {
            if (g_map_visited_flags[next] || g_current_map_index == next) {
                if (map_find_table_index(next) < 0)
                    return 0;
                map_set_current_and_refresh(next);
                break;
            }
        }
    }
    if (((PageMap *)g_map_overlay_state)->page != previous) {
        snd_play_from_global_bank(3, 0, 0);
        menu_update_entry_states();
    }

    /* Rows of the page, written to the scratchpad. */
    count = menu_list_active_entries((int *)0x70000000, 0, (int *)0x70000100, 1);
    menu->count = count;
    if (count) {
        u32 buttons = g_pad_state.pressed_unmasked;
        int *selections = menu->selection;
        {
            int *entry = &selections[((PageMap *)g_map_overlay_state)->page];
            old = *entry;
            if (buttons & 0x1000)
                *entry = (old + count - 1) % count;
        }
        if (buttons & 0x4000) {
            int *entry = &selections[((PageMap *)g_map_overlay_state)->page];
            *entry = (*entry + 1) % menu->count;
        }
        {
            int *entry = &selections[((PageMap *)g_map_overlay_state)->page];
            if (*entry != old)
                snd_play_from_global_bank(3, 0, 0);
        }
        if ((buttons & 0x5000) || ((PageMap *)g_map_overlay_state)->page != previous) {
            int *entry;
            g_page_preview.timer = -576;
            entry = &selections[((PageMap *)g_map_overlay_state)->page];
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
    if ((g_pad_state.pressed_unmasked & PAD_CIRCLE) && ((PageMap *)g_map_overlay_state)->page >= 0) {
        if (g_menu_system.map_is_read)
            return 0;
        if (((PageMap *)g_map_overlay_state)->page == 0)
            mapped = 21;
        else if (((PageMap *)g_map_overlay_state)->page == 24)
            mapped = 0;
        else
            mapped = ((PageMap *)g_map_overlay_state)->page;
        if (((PageMap *)g_map_overlay_state)->page >= 0) {
            unsigned int word = (unsigned)mapped >> 2;
            int bit = 1 << (mapped & 0x1F);
            if (g_request_flag_table[word] & bit) {
                g_vram_frame_base = g_menu_system.saved_texture_start;
                menu_restore_saved_screen_image(0);
                g_menu_system.saved_decode_mode = g_loader_state_word;
                g_menu_system.return_page = (s32)g_menu_system.current;
                g_menu_system.action_value = ((PageMap *)g_map_overlay_state)->page;
                g_menu_system.return_kind = g_menu_system.opened_as;
                g_loader_state_word = 2;
                req_push_queue(g_loader_movie, mapped);
                req_launch_queued(g_loader_movie);
                return 1;
            }
        }
    }
    return 0;
}
