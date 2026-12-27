#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));
extern int help_log_screen_update_pal(int, int);

/* ui_update_help_log_screen_l00_pal, the PAL copy of ui_update_help_log_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_help_log_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return help_log_screen_update_pal(&ui->help_log_screen, argument);
    }
    return 0;
}

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void controls_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_controls_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        controls_screen_draw(&ui->controls_screen);
}

extern int controls_screen_update_l00_pal(int, int);

/* ui_update_controls_screen_l00_pal, the PAL copy of ui_update_controls_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_controls_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return controls_screen_update_l00_pal(&ui->controls_screen, argument);
    }
    return 0;
}

extern int camera_screen_update_pal(int, int);

/* ui_update_camera_screen_l00_pal, the PAL copy of ui_update_camera_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_camera_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return camera_screen_update_pal(&ui->camera_screen, argument);
    return 0;
}

extern void camera_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_camera_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        camera_screen_draw(&ui->camera_screen);
}

extern int helpdesk_screen_update_l00_pal(int, int);

/* ui_update_helpdesk_screen_l00_pal, the PAL copy of ui_update_helpdesk_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_helpdesk_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return helpdesk_screen_update_l00_pal(&ui->helpdesk_screen, argument);
    return 0;
}

extern void helpdesk_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_helpdesk_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        helpdesk_screen_draw(&ui->helpdesk_screen);
}

extern int subtitles_screen_update_pal(int, int);

/* ui_update_subtitles_screen_l00_pal, the PAL copy of ui_update_subtitles_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_subtitles_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return subtitles_screen_update_pal(&ui->subtitles_screen, argument);
    return 0;
}

extern void subtitles_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_subtitles_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        subtitles_screen_draw(&ui->subtitles_screen);
}

extern int progressive_scan_screen_update_pal(int, int);

/* ui_update_progressive_scan_screen_l00_pal, the PAL copy of ui_update_progressive_scan_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_progressive_scan_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return progressive_scan_screen_update_pal(&ui->progressive_scan_screen, argument);
    return 0;
}

extern void progressive_scan_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_progressive_scan_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        progressive_scan_screen_draw(&ui->progressive_scan_screen);
}

extern int widescreen_screen_update_pal(int, int);

/* ui_update_widescreen_screen_l00_pal, the PAL copy of ui_update_widescreen_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_widescreen_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return widescreen_screen_update_pal(&ui->widescreen_screen, argument);
    return 0;
}

extern void widescreen_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_widescreen_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        widescreen_screen_draw(&ui->widescreen_screen);
}

extern int list_page_update_pal(int, int);

/* ui_update_list_page_l00_pal, the PAL copy of ui_update_list_page_l00: the same C with its own offset and
 * handler. */
int ui_update_list_page_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return list_page_update_pal(&ui->list_page, argument);
    return 0;
}

void ui_draw_list_page_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        list_page_draw(&ui->list_page);
}

extern int sound_screen_update_pal(int, int);

/* ui_update_sound_screen_l00_pal, the PAL copy of ui_update_sound_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_sound_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return sound_screen_update_pal(&ui->sound_screen, argument);
    return 0;
}

void ui_draw_sound_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        sound_screen_draw(&ui->sound_screen);
}

extern int vibration_screen_update_l00_pal(int, int);

/* ui_update_vibration_screen_l00_pal, the PAL copy of ui_update_vibration_screen_l00: the same C with its own offset and
 * handler. */
int ui_update_vibration_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return vibration_screen_update_l00_pal(&ui->vibration_screen, argument);
    return 0;
}

void ui_draw_vibration_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        vibration_screen_draw(&ui->vibration_screen);
}
