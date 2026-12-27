#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));

void ui_show_meter_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0)
        meter_show((char *)ui + 0x37ED0, argument);
}
