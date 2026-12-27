#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void mission_screen_draw_parts(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_mission_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        mission_screen_draw_parts(&ui->mission_screen);
}

extern UiState *D_L00_001A904C_1 __attribute__((sda));

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_list_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return list_screen_layout(&ui->list_screen, argument);
    }
    return 0;
}

extern void list_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_list_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        list_screen_draw(&ui->list_screen);
}

extern void map_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_map_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        map_screen_draw(&ui->map_screen);
}
