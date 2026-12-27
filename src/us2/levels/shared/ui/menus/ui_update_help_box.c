#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void hud_update_help_box_l00(int);

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void ui_update_help_box_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        hud_update_help_box_l00(&ui->hud);
}
