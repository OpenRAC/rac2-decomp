#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_help_log_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return help_log_screen_update(&ui->help_log_screen, argument);
    }
    return 0;
}

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void controls_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_controls_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        controls_screen_draw(&ui->controls_screen);
}

extern int controls_screen_update_l00(int, int);

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_controls_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return controls_screen_update_l00(&ui->controls_screen, argument);
    }
    return 0;
}
