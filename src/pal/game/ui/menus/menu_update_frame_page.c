#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern int help_log_screen_update(void *, int);

/* Updates the frame page menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_frame_page_pal(int value) {
    if (g_ui != 0)
        return help_log_screen_update(&g_ui->help_log_screen, value);
    return 0;
}

extern void controls_screen_draw(void *);

/* Draws the two toggle b menu panel, if the menu system exists. (PAL address) */
void menu_draw_controls_screen_pal(void) {
    if (g_ui != 0)
        controls_screen_draw(&g_ui->controls_screen);
}

extern int controls_screen_update(void *, int);

/* Updates the two toggle b menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_controls_screen_pal(int value) {
    if (g_ui != 0)
        return controls_screen_update(&g_ui->controls_screen, value);
    return 0;
}

extern int UpdateFourOptionMenuInput(void *, int);

/* Updates the four option menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_camera_screen_pal(int value) {
    if (g_ui != 0)
        return UpdateFourOptionMenuInput(&g_ui->camera_screen, value);
    return 0;
}

extern void camera_screen_draw(void *);

/* Draws the four option menu panel, if the menu system exists. (PAL address) */
void menu_draw_camera_screen_pal(void) {
    if (g_ui != 0)
        camera_screen_draw(&g_ui->camera_screen);
}

extern int helpdesk_screen_update(void *, int);

/* Updates the two toggle a menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_helpdesk_screen_pal(int value) {
    if (g_ui != 0)
        return helpdesk_screen_update(&g_ui->helpdesk_screen, value);
    return 0;
}

extern void helpdesk_screen_draw(void *);

/* Draws the two toggle a menu panel, if the menu system exists. (PAL address) */
void menu_draw_helpdesk_screen_pal(void) {
    if (g_ui != 0)
        helpdesk_screen_draw(&g_ui->helpdesk_screen);
}

extern int subtitles_screen_update(void *, int);

/* Updates the single toggle a menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_subtitles_screen_pal(int value) {
    if (g_ui != 0)
        return subtitles_screen_update(&g_ui->subtitles_screen, value);
    return 0;
}

extern void subtitles_screen_draw(void *);

/* Draws the single toggle a menu panel, if the menu system exists. (PAL address) */
void menu_draw_subtitles_screen_pal(void) {
    if (g_ui != 0)
        subtitles_screen_draw(&g_ui->subtitles_screen);
}

extern int progressive_scan_screen_update(void *, int);

/* Updates the screen adjust menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_progressive_scan_screen_pal(int value) {
    if (g_ui != 0)
        return progressive_scan_screen_update(&g_ui->progressive_scan_screen, value);
    return 0;
}

extern void progressive_scan_screen_draw(void *);

/* Draws the screen adjust menu panel, if the menu system exists. (PAL address) */
void menu_draw_progressive_scan_screen_pal(void) {
    if (g_ui != 0)
        progressive_scan_screen_draw(&g_ui->progressive_scan_screen);
}

extern int widescreen_screen_update(void *, int);

/* Updates the onoff menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_widescreen_screen_pal(int value) {
    if (g_ui != 0)
        return widescreen_screen_update(&g_ui->widescreen_screen, value);
    return 0;
}

extern void widescreen_screen_draw(void *);

/* Draws the onoff menu panel, if the menu system exists. (PAL address) */
void menu_draw_widescreen_screen_pal(void) {
    if (g_ui != 0)
        widescreen_screen_draw(&g_ui->widescreen_screen);
}

extern int list_page_update(void *, int);

/* Updates the list page menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_list_page_pal(int value) {
    if (g_ui != 0)
        return list_page_update(&g_ui->list_page, value);
    return 0;
}

extern void list_page_draw(void *);

/* Draws the list page menu panel, if the menu system exists. (PAL address) */
void menu_draw_list_page_pal(void) {
    if (g_ui != 0)
        list_page_draw(&g_ui->list_page);
}

extern int sound_screen_update(void *, int);

/* Updates the audio menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_audio_pal(int value) {
    if (g_ui != 0)
        return sound_screen_update(&g_ui->sound_screen, value);
    return 0;
}

extern void sound_screen_draw(void *);

/* Draws the audio menu panel, if the menu system exists. (PAL address) */
void menu_draw_audio_pal(void) {
    if (g_ui != 0)
        sound_screen_draw(&g_ui->sound_screen);
}

extern int vibration_screen_update(void *, int);

/* Updates the single toggle c menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_vibration_screen_pal(int value) {
    if (g_ui != 0)
        return vibration_screen_update(&g_ui->vibration_screen, value);
    return 0;
}

extern void vibration_screen_draw(void *);

/* Draws the single toggle c menu panel, if the menu system exists. (PAL address) */
void menu_draw_vibration_screen_pal(void) {
    if (g_ui != 0)
        vibration_screen_draw(&g_ui->vibration_screen);
}
