#include "common.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/ui.h"

#include "structs/pad.h"
#include "structs/ui_kr.h"

/* Draws a right-aligned button hint text at a screen position that also moves in display mode 1. */
extern float g_hud_scale[] __attribute__((sda));
extern int g_hud_mode[] __attribute__((sda));

static __inline__ int scaled_screen_coord(float value, float offset)
{
    float scaled = value * g_hud_scale[0] + 0.5f;
    if (g_hud_mode[0] == 1)
        return (int)(scaled + offset);
    return (int)scaled;
}

extern UiState *g_ui[] __attribute__((sda));
extern void tab_screen_set_tables_jp(char *, char *, char *, char *);
extern void tab_screen_switch_tab_jp(char *, int);
extern char g_help_rows[], g_options_rows[], g_special_rows[];

/* Sets up the tab tables of the open menu and switches it to the second tab. */
int options_page_enter_jp(void)
{
    menu_clear_counter();
    if (g_ui[0] != 0) {
        tab_screen_set_tables_jp(&g_ui[0]->tab_screen, g_help_rows, g_options_rows, g_special_rows);
        tab_screen_switch_tab_jp(&g_ui[0]->tab_screen, 1);
    }
    return 0;
}
