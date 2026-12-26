#include "common.h"
#include "structs/menu.h"

/* menu_update_page_input_pal: PAL copy of menu_update_page_input (src/game/particles/part_update_falling_drift.c).
 * Menu-source dispatcher. The C logic is identical to USA v1.01 and USA v2.00
 * (src/us2/game/ui/menus/menu_update_page_input.c) with PAL symbol names. */
typedef struct { char pad[0x1C4]; int flags; } InputState_PAL;
extern MenuSystem g_menu_system;
extern InputState_PAL g_pause_pad_input;
extern char g_pause_page_main[];
extern char g_pause_page_sixth[];
extern char g_pause_page_fifth[];
extern char g_pause_page_fourth[];
extern char g_pause_page_third[];
extern char g_pause_page_options[];
extern volatile int g_pause_menu_busy_flag __attribute__((sda));
extern int (*g_pad_poll_funcs[])(int);
extern void resident_notice_timers_update(void);
extern int menu_update_mission_screen_pal(int);
extern int map_page_update_pal(int);
extern int menu_update_list_screen_pal(int);

int menu_update_page_input_pal(void)
{
    int result = 0;

    if (g_menu_system.current == g_pause_page_main) {
        if (g_pause_pad_input.flags & 0x910) {
            g_menu_system.close_request = g_menu_system.opened_as == 4 ? 2 : 1;
            result = 1;
        } else if (g_pad_poll_funcs[0](g_pause_pad_input.flags) >= 0) {
            result = 1;
        }
    } else if (g_menu_system.current == g_pause_page_sixth) {
        resident_notice_timers_update();
    } else if (g_menu_system.current == g_pause_page_fifth && !g_pause_menu_busy_flag) {
        menu_update_mission_screen_pal(0);
    } else if (g_menu_system.current == g_pause_page_fourth && !g_pause_menu_busy_flag) {
        if (map_page_update_pal(0))
            g_menu_system.close_request = g_menu_system.opened_as == 4 ? 2 : 1;
        menu_update_list_screen_pal(g_pause_pad_input.flags);
        result = g_menu_system.next != g_pause_page_fifth;
    } else if ((g_menu_system.current == g_pause_page_third && !g_pause_menu_busy_flag)
               || (g_menu_system.current == g_pause_page_options && !g_pause_menu_busy_flag)) {
        /* nothing: only the tests remain */
    }
    return result;
}
