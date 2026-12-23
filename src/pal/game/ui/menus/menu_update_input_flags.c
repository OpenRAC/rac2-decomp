#include "include_asm.h"
#include "names.h"

extern char *g_resident_data_base[] __attribute__((sda));
extern char *g_resident_data_base[] __attribute__((sda));
extern char g_pause_menu_state[];
typedef struct {
    char reserved00[0x14];
    char *source;
    int value;
    char reserved1c[0x118];
    int fallback;
} CallbackState;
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
extern int resident_selection_menu_update_layout(int first, void *second);
extern int menu_get_setting_value(void);

/* Handles the menu input flags and updates the cursor flags of the highlighted entry (PAL). */
int menu_update_input_flags_pal(void)
{
    int local[4];
    int first = menu_get_setting_value();
    int result = 0;
    int flags = g_menu_input_flags;

    if (flags & 0x10) {
        int value = *(int *)(((CallbackState *)g_pause_menu_state)->source + 0xE0);
        if (value != 0)
            ((CallbackState *)g_pause_menu_state)->value = value;
        else if (((CallbackState *)g_pause_menu_state)->fallback == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }

    if (flags & 0x900) {
        result = 1;
    } else {
        resident_selection_menu_update_layout(flags, local);
    }

    if (g_resident_data_base[0] != 0) {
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

