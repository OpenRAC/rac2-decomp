#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

int ui_update_mission_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return mission_screen_place_parts(&ui->mission_screen, argument);
    return 0;
}
