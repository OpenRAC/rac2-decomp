#include "common.h"
#include "game/ui.h"

extern int g_ui_l00 __attribute__((sda));

/* Shows the text of the chosen tab in the widget. */
int widget_show_selected_tab_l00_pal(int *obj)
{
    if (g_ui_l00 != 0)
        obj[13] = tab_screen_get_selected_value(g_ui_l00 + 0x3C210);
    return 0;
}
