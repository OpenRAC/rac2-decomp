#include "common.h"
#include "structs/music.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "globals/menu_flag_target.h"

extern UiState *g_ui[] __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern MenuGrid g_menu_cursor_object;
extern MenuFlagTarget *g_menu_flag_target;
extern int ui_update_gadget_screen(int first, void *second);

/* Handles the menu input flags and updates the cursor flags of the highlighted entry (PAL). */
int gadgets_page_update_pal(void)
{
    int scratch[4];
    int first = menu_get_setting_value();
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        return menu_go_back();
    }

    if (pressed & 0x900) {
        result = 1;
    } else {
        ui_update_gadget_screen(pressed, scratch);
    }

    if (g_ui[0] != 0) {
        int after = menu_get_setting_value();
        if (first == after && g_music_state.read_state == 0 &&
            ((g_menu_cursor_object.down == after && g_menu_cursor_object.cols == 2) ||
             (g_menu_cursor_object.left == after && g_menu_cursor_object.cols == 4))) {
            g_menu_flag_target->flags &= -5;
        } else {
            g_menu_flag_target->flags |= 4;
        }
        g_menu_cursor_object.right = after;
    }
    return result;
}
