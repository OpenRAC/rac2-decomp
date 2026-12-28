#include "common.h"
#include "enums/progress_flag.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "structs/ui.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/player_stats.h"

extern void SetupGifPaging(long);

extern void ui_draw_item_screen_jp(void);

extern void SetupGifPaging(long arg0);

extern void SetupGifPaging(long param_1);

extern int ui_update_help_log_screen_jp(int);

extern void ui_draw_help_log_screen_jp(void);

extern int ui_update_controls_screen_jp(int);

void SetupGifPaging(long);

void DoGifPaging(void);

/* Draws the items page of the menu. */
long long items_page_draw_jp(void)
{
    SetupGifPaging(0LL);
    ui_draw_item_screen_jp();
    DoGifPaging();
    return 0LL;
}

extern int g_special_items_unlock_flag __asm__("D_001AA438__gp") __attribute__((section(".sdata")));
extern unsigned char g_special_item_collected_flags __asm__("D_001ABA30__gp") __attribute__((section(".sdata")));

/* Passes the current pad buttons to the menu update helper. */
int help_log_page_update_jp(void) {
    ui_update_help_log_screen_jp(g_pad_state.pressed_unmasked);
    return 0;
}

/* Draws the help log page of the menu. */
int help_log_page_draw_jp(void) {
    SetupGifPaging(0);
    ui_draw_help_log_screen_jp();
    DoGifPaging();
    return 0;
}

/* Handles menu input: closes on cancel, otherwise passes the buttons on to the page handler. */
int controls_page_update_jp(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_controls_screen_jp(flags);
    return result;
}
