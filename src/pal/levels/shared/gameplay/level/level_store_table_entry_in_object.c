#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern int g_ui_l00 __attribute__((sda));

/* Shows the text of the chosen item in the widget. */
int widget_show_selected_item_l00_pal(int *obj)
{
    if (g_ui_l00 != 0)
        obj[13] = item_screen_get_selected_text(g_ui_l00 + 0x3A0B0);
    return 0;
}

extern void SetupGifPaging(long);

/* Draws the items page of the menu. */
long long items_page_draw_l00_pal(void)
{
    SetupGifPaging(0LL);
    ui_draw_item_screen_l00();
    DoGifPaging();
    return 0LL;
}

extern MenuSystem g_menu_system_l00;

/* Handles menu input like the other level callbacks, and when the select bit is set starts a menu action built from the selected entry's id and value. */
int pad_update_input_callback_with_request_pal(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;

    if (flags & PAD_TRIANGLE) {
        int value = *(int *)((char *)g_menu_system_l00.current + 0xE0);

        if (value != 0)
            *(int *)&g_menu_system_l00.next = value;
        else if (g_menu_system_l00.close_locked == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }
    if (flags & 0x900)
        result = 1;
    else {
        ui_update_tab_screen_l00(flags);
        if (((int)state->pressed_unmasked & PAD_CROSS) && g_ui_l00) {
            char *entry = (char *)tab_screen_get_selected_entry(g_ui_l00 + 0x3C210);
            struct { short unused; unsigned short id; int value; } request;

            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action(&request);
        }
    }
    return result;
}
