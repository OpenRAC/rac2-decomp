#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void planet_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_planet_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        planet_screen_draw(&ui->planet_screen);
}

extern int planet_screen_update_pal(char *, int);

/* ui_update_planet_screen_l00_pal, the PAL copy of ui_update_planet_screen_l00: the same C, where the object offset
 * 0x3B7C0 becomes 0x3BB08. */
int ui_update_planet_screen_l00_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0) {
        return planet_screen_update_pal((char *)value + 0x3BB08, argument);
    }
    return 0;
}

extern void item_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_item_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        item_screen_draw(&ui->item_screen);
}
