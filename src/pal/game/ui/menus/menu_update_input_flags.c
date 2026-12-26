#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern MenuSystem g_menu_system;
extern int g_menu_input_flags;
typedef struct {
    char reserved00[0x44];
    int state;
    char reserved48[0x8];
    int handle;
    int last;
    int current;
} MenuObject;
typedef struct {
    char reserved00[0x10];
    int flags;
} ToggleState;
extern int g_menu_input_flags;
extern short g_sequence_active_flag;
extern MenuObject g_menu_cursor_object;
extern ToggleState *g_menu_flag_target;
extern int resident_gadget_screen_update(int first, void *second);
extern int menu_get_setting_value(void);

/* Handles the menu input flags and updates the cursor flags of the highlighted entry (PAL). */
int gadgets_page_update_pal(void)
{
    int local[4];
    int first = menu_get_setting_value();
    int result = 0;
    int flags = g_menu_input_flags;

    if (flags & 0x10) {
        return menu_go_back();
    }

    if (flags & 0x900) {
        result = 1;
    } else {
        resident_gadget_screen_update(flags, local);
    }

    if (g_ui[0] != 0) {
        int second = menu_get_setting_value();
        if (first == second && g_sequence_active_flag == 0 &&
            ((g_menu_cursor_object.handle == second && g_menu_cursor_object.state == 2) ||
             (g_menu_cursor_object.last == second && g_menu_cursor_object.state == 4))) {
            g_menu_flag_target->flags &= -5;
        } else {
            g_menu_flag_target->flags |= 4;
        }
        g_menu_cursor_object.current = second;
    }
    return result;
}

