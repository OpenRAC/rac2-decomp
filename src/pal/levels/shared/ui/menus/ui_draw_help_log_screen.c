#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui_l00 __attribute__((sda));
extern void help_log_screen_draw_l00(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_help_log_screen_l00_pal(void)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        help_log_screen_draw_l00(&ui->help_log_screen);
}
