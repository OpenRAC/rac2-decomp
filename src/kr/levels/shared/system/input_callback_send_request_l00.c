#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"
#include "game/gameplay.h"

extern int ui_update_list_page_l00_kr(int argument);
extern int list_page_get_selected_record_kr(struct UiListPage *owner);
extern void menu_start_action_kr(void *args);
extern int D_L00_001A904C_3 __attribute__((sda));
extern MenuSystem g_menu_system_l00;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} InputCallbackSendRequestEntry;

/* The same guarded callback update with its own setup call and pending-request reader. */
int input_callback_send_request_l00_kr(void)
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
        ui_update_list_page_l00_kr(flags);
        if (((int)state->pressed_unmasked & (PAD_CROSS | PAD_CIRCLE)) && D_L00_001A904C_3) {
            InputCallbackSendRequestEntry *entry = (char *)list_page_get_selected_record_kr(D_L00_001A904C_3 + 0x3F3F0);
            struct { short unused; unsigned short id; int value; } request;

            request.id = entry->unk_08;
            request.value = entry->unk_0C;
            menu_start_action_kr(&request);
        }
    }
    return result;
}
