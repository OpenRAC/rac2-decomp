#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(int a);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int setup_run_three_return_zero_5_l00_us2(void)
{
    SetupGifPaging(0);
    ui_draw_small_list_menu_l00();
    DoGifPaging();
    return 0;
}

extern int D_L00_001A904C_3 __attribute__((sda));
extern MenuSystem g_menu_system_l00;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} InputCallbackSendRequest2Entry;

/* The same guarded callback update with its own setup call and pending-request reader. */
int input_callback_send_request_2_l00_us2(void)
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
        ui_update_list_menu_l00(flags);
        if (((int)state->pressed_unmasked & PAD_CROSS) && D_L00_001A904C_3) {
            InputCallbackSendRequest2Entry *entry = (char *)list_menu_get_selected_record(D_L00_001A904C_3 + 0x3E760);
            struct { short unused; unsigned short id; int value; } request;

            request.id = entry->unk_08;
            request.value = entry->unk_0C;
            menu_start_action(&request);
        }
    }
    return result;
}
