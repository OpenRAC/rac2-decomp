#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/ui.h"

extern MenuSystem g_menu_system;
extern char g_page_level_select[];
extern char g_page_empty[];
extern char g_page_map_missions[];
extern char g_page_map[];
extern char g_page_quick_select[];
extern char g_page_gadgets[];
extern volatile int g_pause_menu_busy_flag __attribute__((sda));
extern int (*g_menu_page_input_handlers[])(int);
extern int mission_screen_place_parts_call_us2(int);
extern int map_page_update_us2(int);
extern int list_screen_layout_call_us2(int);

/* Checks the current menu page and reacts to button presses on it. */
int menu_update_page_input_us2(void)
{
    int result = 0;

    if (g_menu_system.current == g_page_level_select) {
        if (g_pad_state.pressed_unmasked & (PAD_TRIANGLE | PAD_SELECT | PAD_START)) {
            g_menu_system.close_request = g_menu_system.opened_as == MENU_PLANETS ? MENU_CLOSE_TRAVEL : MENU_CLOSE;
            result = 1;
        } else if (g_menu_page_input_handlers[0]((int)g_pad_state.pressed_unmasked) >= 0) {
            result = 1;
        }
    } else if (g_menu_system.current == g_page_empty) {
        menu_start_notice_if_unpaused();
    } else if (g_menu_system.current == g_page_map_missions && !g_pause_menu_busy_flag) {
        mission_screen_place_parts_call_us2(0);
    } else if (g_menu_system.current == g_page_map && !g_pause_menu_busy_flag) {
        if (map_page_update_us2(0))
            g_menu_system.close_request = g_menu_system.opened_as == MENU_PLANETS ? MENU_CLOSE_TRAVEL : MENU_CLOSE;
        list_screen_layout_call_us2((int)g_pad_state.pressed_unmasked);
        result = g_menu_system.next != g_page_map_missions;
    } else if ((g_menu_system.current == g_page_quick_select && !g_pause_menu_busy_flag)
               || (g_menu_system.current == g_page_gadgets && !g_pause_menu_busy_flag)) {
        /* nothing: only the tests remain */
    }
    return result;
}
