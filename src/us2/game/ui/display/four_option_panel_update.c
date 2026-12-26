#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int UpdateFourOptionMenuInput(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int camera_screen_panel_update_us2(int value) {
    if (g_ui != 0)
        return UpdateFourOptionMenuInput(&g_ui->camera_screen, value);
    return 0;
}

extern void camera_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void camera_screen_panel_draw_us2(void) {
    if (g_ui != 0)
        camera_screen_draw(&g_ui->camera_screen);
}

extern int helpdesk_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int helpdesk_screen_panel_update_us2(int value) {
    if (g_ui != 0)
        return helpdesk_screen_update(&g_ui->helpdesk_screen, value);
    return 0;
}

extern void helpdesk_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void helpdesk_screen_panel_draw_us2(void) {
    if (g_ui != 0)
        helpdesk_screen_draw(&g_ui->helpdesk_screen);
}

extern int subtitles_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int subtitles_screen_panel_update_us2(int value) {
    if (g_ui != 0)
        return subtitles_screen_update(&g_ui->subtitles_screen, value);
    return 0;
}

extern void subtitles_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void subtitles_screen_panel_draw_us2(void) {
    if (g_ui != 0)
        subtitles_screen_draw(&g_ui->subtitles_screen);
}

extern int progressive_scan_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int progressive_scan_screen_panel_update_us2(int value) {
    if (g_ui != 0)
        return progressive_scan_screen_update(&g_ui->progressive_scan_screen, value);
    return 0;
}

extern void progressive_scan_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void progressive_scan_screen_panel_draw_us2(void) {
    if (g_ui != 0)
        progressive_scan_screen_draw(&g_ui->progressive_scan_screen);
}

extern int widescreen_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int widescreen_screen_panel_update_us2(int value) {
    if (g_ui != 0)
        return widescreen_screen_update(&g_ui->widescreen_screen, value);
    return 0;
}

extern void widescreen_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void widescreen_screen_panel_draw_us2(void) {
    if (g_ui != 0)
        widescreen_screen_draw(&g_ui->widescreen_screen);
}
