#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern MenuSystem g_menu_system_l00;

/* Guarded callback update: with the pending-input bit set, refreshes the value from its source and reports it (or the fallback's -1), otherwise reports a configured input or runs the setup call. */
int pad_update_input_callback_6_l00_pal(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto return_value;
        }
        close = 0;
return_value:
        return close;
    }
    if (pressed & 0x900)
        result = 1;
    else
        ui_update_widescreen_screen_l00(pressed);
    return result;
}

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
/* Implementation matching decompiled output */
long setup_run_three_return_zero_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_widescreen_screen_l00();
  DoGifPaging();
  return 0;
}

extern int D_L00_001A904C_3 __attribute__((sda));

/* The same guarded callback update with its own setup call and pending-request reader. */
int input_callback_send_request_l00_pal(void)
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
        ui_update_list_page_l00(flags);
        if (((int)state->pressed_unmasked & PAD_CROSS) && D_L00_001A904C_3) {
            char *entry = (char *)list_page_get_selected_record(D_L00_001A904C_3 + 0x3F4A0);
            struct { short unused; unsigned short id; int value; } request;

            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action(&request);
        }
    }
    return result;
}

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
/* Candidate function: FUN_002d3390 */
unsigned long long setup_run_three_return_zero_2_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_list_page_l00();
    DoGifPaging();
    return 0;
}

extern void SetupGifPaging(int a);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int setup_run_three_return_zero_3_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_item_list_screen_l00();
    DoGifPaging();
    return 0;
}

/* When a global flag is set, derives a pointer from that global plus a fixed offset, runs it through one callee and stores the callee result into a field of the argument. */
int table_store_entry_in_object_pal(int *obj)
{
    if (D_L00_001A904C_3 != 0)
        obj[13] = tab_screen_get_selected_value(D_L00_001A904C_3 + 0x3C210);
    return 0;
}
