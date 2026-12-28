/* Two particles, and parts of the pause menu: its actions, the input of its pages and its closing. */
#include "common.h"
#include "structs/draw.h"
#include "structs/menu.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "structs/particles/slowing_fade_2.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/save.h"
#include "structs/pad.h"
#include "structs/collision.h"
#include "structs/hud.h"
#include "game/gameplay.h"
#include "structs/particles/part_update_falling_drift.h"

extern void hud_meter_show_kr(int value);
extern int ui_update_mission_screen_kr(int value);
extern int map_page_update_kr(int arg);
extern int ui_update_list_screen_kr(int value);

#define PAD_TRIANGLE 0x0010
#define PAD_SELECT 0x0100
#define PAD_START 0x0800

/* MenuSystem.close_request */
#define MENU_CLOSE 1
#define MENU_CLOSE_TRAVEL 2 /* to the planet that was chosen */

/* KEPT: only the head is declared, so its later fields need a cast; the object notes the declared size. */
extern PadState g_pad_state;

extern MenuPage g_page_level_select[];
extern MenuPage g_page_empty[];
extern MenuPage g_page_map_missions[];
extern MenuPage g_page_map[];
extern MenuPage g_page_quick_select[];
extern MenuPage g_page_gadgets[];
extern volatile int g_pause_menu_busy_flag __attribute__((sda));
extern int (*g_menu_page_input_handlers[])(int pressed);

/* Checks the current menu page and reacts to button presses on it. */
int menu_update_page_input_kr(void)
{
    int result = 0;

    if (g_menu_system.current == g_page_level_select) {
        if (g_pad_state.pressed_unmasked & (PAD_START | PAD_SELECT | PAD_TRIANGLE)) {
            g_menu_system.close_request = (g_menu_system.opened_as == MENU_PLANETS) ? MENU_CLOSE_TRAVEL : MENU_CLOSE;
            result = 1;
        } else if (g_menu_page_input_handlers[0](g_pad_state.pressed_unmasked) >= 0) {
            result = 1;
        }
    } else if (g_menu_system.current == g_page_empty) {
        menu_start_notice_if_unpaused();
    } else if ((g_menu_system.current == g_page_map_missions) && !g_pause_menu_busy_flag) {
        ui_update_mission_screen_kr(0);
    } else if ((g_menu_system.current == g_page_map) && !g_pause_menu_busy_flag) {
        if (map_page_update_kr(0)) {
            g_menu_system.close_request = (g_menu_system.opened_as == MENU_PLANETS) ? MENU_CLOSE_TRAVEL : MENU_CLOSE;
        }
        ui_update_list_screen_kr(g_pad_state.pressed_unmasked);
        result = g_menu_system.next != g_page_map_missions;
    } else if (((g_menu_system.current == g_page_quick_select) && !g_pause_menu_busy_flag) ||
               ((g_menu_system.current == g_page_gadgets) && !g_pause_menu_busy_flag)) {
        /* KEPT: nothing is done for these two pages, but the tests are there. */
    }
    return result;
}

#define EQUIP_NOTHING 0x77

extern CollisionHit g_collision_hit;
extern int g_chosen_items[] __attribute__((sda)); /* what the hero had before the menu */
extern HudFileHeader *g_hud_group_size_table;
extern Moby *g_vram_frame_base __attribute__((sda));

/* Closes the menu after a short wait and saves any changed choices. */
void menu_close_and_save_choices_kr(void)
{
    int i, j;

    if (g_menu_system.update_count < 10) {
        return;
    }
    VU1_syncChain(CHAIN_END);
    VU1_initChain();
    if (g_menu_system.current) {
        for (i = 0; i < MENU_PANELS; i++) {
            MenuScreen *screen = g_menu_system.current->screens[i];

            if (screen && screen->leave) {
                screen->leave(screen, 0);
            }
        }
        g_menu_system.current = 0;
    }
    for (j = 0; j < 4; j++) {
        int before = g_chosen_items[j];
        int selected = g_menu_system.equipped[j];

        if (before != selected) {
            g_hero.pending_item[j] = selected ? selected : EQUIP_NOTHING;
        }
    }
    g_vram_frame_base = g_menu_system.saved_texture_start;
    /* The menu had used the memory of the HUD's pictures (assumed). */
    Hud_SendResidentBank(0, g_hud_group_size_table->bank_address[0], 0);
    hud_unlink_bank_group(2);
    if (g_hud_group_size_table->bank_address[3]) {
        hud_unlink_bank_group(3);
    }
    if (g_hud_group_size_table->bank_address[4]) {
        hud_unlink_bank_group(4);
    }
    hud_meter_show_kr(360);
    hud_show_bolts_for(180);
    g_menu_system.state = MENU_IS_CLOSING;
    g_menu_system.page_frames = 0;
    g_menu_system.timer = 2;
    ((CollisionHit *)&g_collision_hit)->flags &= 0x7FFFFFFF;
    VU1_sendChain();
    VU1_syncChain(CHAIN_END);
}
