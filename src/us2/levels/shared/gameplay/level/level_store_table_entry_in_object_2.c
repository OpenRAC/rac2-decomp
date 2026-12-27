#include "common.h"
#include "game/ui.h"

extern int D_L00_001A904C_3 __attribute__((sda));

/* Shows the text of the chosen tab in the widget. */
int widget_show_selected_tab_l00_us2(int *obj)
{
    if (D_L00_001A904C_3 != 0)
        obj[13] = tab_screen_get_selected_value(D_L00_001A904C_3 + 0x3C160);
    return 0;
}
