#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

/* Reads a bound global word; when it is non-zero it calls the object's handler with that value
 * plus a fixed base offset as the first argument and the function's own argument as the second,
 * returning the handler's result, otherwise returns 0. */
int ui_update_camera_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return camera_screen_update(&ui->camera_screen, argument);
    return 0;
}

extern void camera_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_camera_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        camera_screen_draw(&ui->camera_screen);
}

extern int helpdesk_screen_update_l00(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_helpdesk_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return helpdesk_screen_update_l00(&ui->helpdesk_screen, argument);
    return 0;
}

extern void helpdesk_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_helpdesk_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        helpdesk_screen_draw(&ui->helpdesk_screen);
}

extern int subtitles_screen_update_l00(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_subtitles_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return subtitles_screen_update_l00(&ui->subtitles_screen, argument);
    return 0;
}

extern void subtitles_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_subtitles_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        subtitles_screen_draw(&ui->subtitles_screen);
}


/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_progressive_scan_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return progressive_scan_screen_update(&ui->progressive_scan_screen, argument);
    return 0;
}

extern void progressive_scan_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_progressive_scan_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        progressive_scan_screen_draw(&ui->progressive_scan_screen);
}


/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_widescreen_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return widescreen_screen_update(&ui->widescreen_screen, argument);
    return 0;
}

extern void widescreen_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_widescreen_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        widescreen_screen_draw(&ui->widescreen_screen);
}
