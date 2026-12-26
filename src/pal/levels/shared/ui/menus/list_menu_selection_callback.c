#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"

typedef struct { char reserved[0x1C4]; int flags; } CallbackMenuState;
extern UiState *g_ui;
extern PadState g_pad_state;
extern int level_l00_call_module_handler_with_arg_5_pal(int);
extern char *list_menu_get_selected_record_pal(void *);
extern void menu_start_action_pal(int);
extern int ref_PAL_L00_00350F30_00(int);

/* Menu selection callback: handles the pad flags and sends the selected record's key and value
   as a message when the confirm bit is set. */
int list_menu_selection_callback_pal(void)
{
    struct { short reserved; unsigned short key; int value; } message;
    CallbackMenuState *state = (CallbackMenuState *)&g_pad_state;
    int flags = state->flags;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900) {
        result = 1;
    } else {
        ref_PAL_L00_00350F30_00(flags);
        if ((state->flags & 0x40) && g_ui != 0) {
            char *data = list_menu_get_selected_record_pal(&g_ui->list_menu);
            message.key = *(unsigned short *)(data + 8);
            message.value = *(int *)(data + 0xC);
            menu_start_action_pal((int)&message);
        }
    }
    return result;
}
