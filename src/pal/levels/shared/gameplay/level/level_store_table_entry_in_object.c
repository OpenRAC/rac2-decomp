#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern int D_L00_001A904C_3 __attribute__((sda));

/* When the global is set, derives a pointer from it plus a fixed offset, runs it through a callee and stores the result into a field of the argument. */
int level_store_table_entry_in_object_l00_pal(int *obj)
{
    if (D_L00_001A904C_3 != 0)
        obj[13] = item_screen_get_selected_text(D_L00_001A904C_3 + 0x3A0B0);
    return 0;
}

extern void SetupGifPaging(long);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
long long level_run_setup_return_zero_long_2_l00_pal(void)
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
        if (((int)state->pressed_unmasked & PAD_CROSS) && D_L00_001A904C_3) {
            char *entry = (char *)tab_screen_get_selected_entry(D_L00_001A904C_3 + 0x3C210);
            struct { short unused; unsigned short id; int value; } request;

            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action(&request);
        }
    }
    return result;
}
