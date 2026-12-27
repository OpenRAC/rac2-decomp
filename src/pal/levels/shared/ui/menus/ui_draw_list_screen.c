#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void list_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_list_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        list_screen_draw(&ui->list_screen);
}

extern void map_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_map_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        map_screen_draw(&ui->map_screen);
}

extern int map_screen_update_layout_pal(int, int);

/* ui_update_map_screen_l00_pal, the PAL copy of ui_update_map_screen_l00: the same C, where the offset 0x3B490
 * becomes 0x3B7A8 and the callee map_screen_update_layout becomes map_screen_update_layout_pal. */
int ui_update_map_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0) {
        return map_screen_update_layout_pal(&ui->map_screen, argument);
    }
    return 0;
}
