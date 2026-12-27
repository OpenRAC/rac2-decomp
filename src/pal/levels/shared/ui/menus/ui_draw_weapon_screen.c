#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void weapon_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_weapon_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        weapon_screen_draw(&ui->weapon_screen);
}

extern void gadget_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_gadget_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        gadget_screen_draw(&ui->gadget_screen);
}

extern int weapon_screen_update_pal(int, int);

/* Reads the object base from a shared global and, when it is non-zero, returns the handler's
 * result at a fixed byte offset in it; otherwise returns 0. */
int ui_update_weapon_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return weapon_screen_update_pal(&ui->weapon_screen, argument);
    return 0;
}

extern int mission_screen_place_parts_pal(int, int);

/* Reads the object base from a shared global and, when it is non-zero, returns the handler's
 * result at a fixed byte offset in it; otherwise returns 0. */
int ui_update_mission_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return mission_screen_place_parts_pal(&ui->mission_screen, argument);
    return 0;
}

extern void mission_screen_draw_parts(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_mission_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        mission_screen_draw_parts(&ui->mission_screen);
}

extern int list_screen_layout_pal(int, int);

/* Reads the object base from a shared global and, when it is non-zero, returns the handler's
 * result at a fixed byte offset in it; otherwise returns 0. */
int ui_update_list_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return list_screen_layout_pal(&ui->list_screen, argument);
    return 0;
}
