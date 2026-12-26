#include "common.h"
#include "structs/pad.h"

/* func_US2_002CCAA0: v2.00's copy of func_002CBAE0 (src/game/particles/part_update_falling_drift.c), the
 * menu-source dispatcher. The code is v1.01's with every address moved; it is the
 * release's own function because three of its callees changed in v2.00.
 * D_001AB910 is declared volatile as in func_002CBAE0 and func_002CBC58: retail
 * rereads it for every test and keeps one load whose value it discards (the empty
 * D_0025A058/D_00259B48 arm). Without the qualifier the body is 328 bytes, not 376. */
typedef struct {
    int mode, pad4, value;
    int padC[2];
    char *source;
    char *destination;
    int state;
} MenuState_US2;
extern MenuState_US2 g_menu_system;
extern PadState g_pad_state;
extern char g_page_level_select[];
extern char g_page_empty[];
extern char g_page_map_missions[];
extern char g_page_map[];
extern char g_page_quick_select[];
extern char g_page_gadgets[];
extern volatile int g_pause_menu_busy_flag __attribute__((sda));
extern int (*g_menu_page_input_handlers[])(int);
extern void menu_start_notice_if_unpaused(void);
extern int mission_screen_place_parts_call_us2(int);
extern int map_page_update_us2(int);
extern int list_screen_layout_call_us2(int);

/* Checks the current menu page and reacts to button presses on it. */
int menu_update_page_input_us2(void)
{
    int result = 0;

    if (g_menu_system.source == g_page_level_select) {
        if (g_pad_state.pressed_unmasked & (PAD_TRIANGLE | PAD_SELECT | PAD_START)) {
            g_menu_system.state = g_menu_system.value == 4 ? 2 : 1;
            result = 1;
        } else if (g_menu_page_input_handlers[0]((int)g_pad_state.pressed_unmasked) >= 0) {
            result = 1;
        }
    } else if (g_menu_system.source == g_page_empty) {
        menu_start_notice_if_unpaused();
    } else if (g_menu_system.source == g_page_map_missions && !g_pause_menu_busy_flag) {
        mission_screen_place_parts_call_us2(0);
    } else if (g_menu_system.source == g_page_map && !g_pause_menu_busy_flag) {
        if (map_page_update_us2(0))
            g_menu_system.state = g_menu_system.value == 4 ? 2 : 1;
        list_screen_layout_call_us2((int)g_pad_state.pressed_unmasked);
        result = g_menu_system.destination != g_page_map_missions;
    } else if ((g_menu_system.source == g_page_quick_select && !g_pause_menu_busy_flag)
               || (g_menu_system.source == g_page_gadgets && !g_pause_menu_busy_flag)) {
        /* nothing: only the tests remain */
    }
    return result;
}
