#include "common.h"
#include "structs/menu.h"
#include "structs/ui_pal.h"
#include "structs/pad.h"

/* func_PAL_002CE218 (368 bytes, boot + 27 levels): Europe/Australia v1.00 (PAL)'s copy of v1.01's func_002CD250
   (src/game/ui/menus/weapons_page_update.c, where its notes are). The field it reads at D_001A8CFC + 0x3F364 in
   v1.01 sits at 0x3FA9C here (a field of the large object moved), so v1.01's C cannot build to both
   and tools/carry.py --demote lists func_002CD250 in config/pal/not_carried.tsv. Every other word
   is v1.01's. Compiled at -G32 like v1.01's unit (config/cflags.txt). */
typedef struct { char reserved00[0x10]; int flags; } FlagTarget;
typedef struct { char reserved00[0x44]; int f44; int f48; int f4c; int f50; int f54; int f58; } MenuFields;

extern MenuSystem g_menu_system;
extern PadState g_pad_state;
extern UiState *g_ui;
extern short g_sequence_active_flag[];
extern char g_page_start[];
extern MenuFields g_menu_cursor_fields;
extern FlagTarget *g_menu_flag_target_list[];
extern int menu_get_setting_value(void);
extern void tex_upload_queued_blocks(void *);
extern int resident_weapon_screen_update(int);

int weapons_page_update_pal(void)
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
            && ((g_menu_cursor_fields.f50 == cur && g_menu_cursor_fields.f44 == 2) || (g_menu_cursor_fields.f54 == cur && g_menu_cursor_fields.f44 == 4)))
            g_menu_flag_target_list[0]->flags &= -5;
        else
            g_menu_flag_target_list[0]->flags |= 4;
        g_menu_cursor_fields.f58 = cur;
    }
    return result;
}
