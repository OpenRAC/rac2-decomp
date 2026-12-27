#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_planet_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return planet_screen_update(&ui->planet_screen, argument);
    }
    return 0;
}
