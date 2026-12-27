#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));

/* Calls the menu handler of the level module with the given argument. */
void ui_show_meter_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0)
        meter_show((char *)ui + 0x37ED0, argument);
}
