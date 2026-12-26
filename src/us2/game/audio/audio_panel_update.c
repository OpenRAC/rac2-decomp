#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int sound_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int audio_panel_update_us2(int value) {
    if (g_ui != 0)
        return sound_screen_update(&g_ui->sound_screen, value);
    return 0;
}

extern void sound_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void audio_panel_draw_us2(void) {
    if (g_ui != 0)
        sound_screen_draw(&g_ui->sound_screen);
}
