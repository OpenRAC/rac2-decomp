#include "common.h"
#include "structs/menu.h"
#include "structs/ui_us2.h"
#include "structs/pad.h"
#include "game/ui.h"

typedef struct { char reserved00[0x10]; int flags; } FlagTarget;

extern MenuSystem g_menu_system;
extern UiState *g_ui;
extern short g_sequence_active_flag[];
extern char g_page_start[];
extern MenuGrid g_menu_cursor_fields;
extern FlagTarget *g_menu_flag_target_list[];
extern void tex_upload_queued_blocks(void *);
extern int resident_weapon_screen_update(int);

/* Handles button input for a menu page: confirm picks the selected item, back closes the page, and the cursor highlight flag stays in step with the selection. */
int weapons_page_update_us2(void)
{
    int result = 0;
    int old = menu_get_setting_value();
    int flags = (int)g_pad_state.pressed_unmasked;

    if (flags & 0x10) {
        g_menu_system.next = g_page_start;
        if (g_ui != 0 && g_ui->preview != 0)
            tex_upload_queued_blocks(g_ui->preview);
    } else if (flags & 0x900) {
        if (g_ui != 0 && g_ui->preview != 0)
            tex_upload_queued_blocks(g_ui->preview);
        result = 1;
    } else
        resident_weapon_screen_update(flags);
    if (g_ui != 0) {
        int cur = menu_get_setting_value();
        if (old == cur && g_sequence_active_flag[0] == 0
            && ((g_menu_cursor_fields.down == cur && g_menu_cursor_fields.cols == 2) || (g_menu_cursor_fields.left == cur && g_menu_cursor_fields.cols == 4)))
            g_menu_flag_target_list[0]->flags &= -5;
        else
            g_menu_flag_target_list[0]->flags |= 4;
        g_menu_cursor_fields.right = cur;
    }
    return result;
}
