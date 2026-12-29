#include "common.h"
#include "structs/ui_kr.h"
#include "enums/save_screen.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"

extern int ui_update_small_list_menu_kr(int value);
extern int small_list_menu_get_selected_record_kr(struct UiSmallListMenu *menu);
extern void menu_start_action_kr(void *args);
extern int g_save_menu_flags;
extern int g_save_menu_screen;
extern char *g_ui __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x2];
    /* 0x0C */ s32 unk_0C;
} TitlePageUpdateEntry;

/* Reads the buttons on a menu page: cancel goes back, other keys close it, and confirm sends the chosen entry to the menu request handler. */
int title_page_update_kr(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags;
    g_save_menu_flags = (g_save_menu_flags | SAVE_FLAG_SAVE_PAGE) & ~SAVE_FLAG_LOAD_PAGE;
    flags = state->pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900) result = 1;
    else {
        ui_update_small_list_menu_kr(flags);
        if (((int)state->pressed_unmasked & 0x60) && g_ui) {
            TitlePageUpdateEntry *entry = (char *)small_list_menu_get_selected_record_kr(g_ui + 0x3E9C8);
            struct { short unused; short id; int value; } request;
            request.id = entry->unk_08;
            request.value = entry->unk_0C;
            if ((g_save_menu_screen == SAVE_SCREEN_ASK_FORMAT || g_save_menu_screen == SAVE_SCREEN_ASK_CREATE) && request.id == 5) {
                g_save_menu_screen = SAVE_SCREEN_NO_SAVE_FILE;
                g_save_menu_flags &= ~SAVE_FLAG_SAVE_PAGE;
            }
            menu_start_action_kr(&request);
        }
    }
    return result;
}
