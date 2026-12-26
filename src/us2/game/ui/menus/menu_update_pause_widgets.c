#include "common.h"
#include "structs/menu.h"

extern MenuSystem g_menu_system;
extern int g_pause_widgets_active __attribute__((sda));
extern MenuPage g_page_map[];
extern MenuList g_menu_widget_b;
extern int map_page_frame_enter(int, int);
extern int menu_update_page_input_us2(void);
extern void menu_refresh_unlock_icon_states(void);
extern int snd_play_from_global_bank(int, unsigned int, void *);
/* Updates the widgets of the current pause menu page: opens them when the page starts, runs each one, switches the active screen, and closes them when leaving. */
void menu_update_pause_widgets_us2(void)
{
    MenuScreen **screens = g_menu_system.current->screens;
    MenuScreen *screen;
    int i, i_enter, i_leave;
    if (g_pause_widgets_active) {
        if (!g_menu_system.page_frames && g_menu_system.current == g_page_map) map_page_frame_enter(0, 0);
        if (menu_update_page_input_us2()) {
            if (!g_menu_system.page_frames) g_menu_system.page_frames = 1;
            return;
        }
    }
    if (!g_menu_system.page_frames) {
        for (i_enter = 0; i_enter < MENU_PANELS; i_enter++) {
            screen = g_menu_system.current->screens[i_enter];
            if (screen && screen->enter) screen->enter(screen, 0);
        }
        g_menu_system.page_frames++;
    }
    for (i = 0; i < MENU_PANELS; i++) {
        if (screens && screens[i] && screens[i]->update) {
            if (screens[i] == &g_menu_widget_b.screen) menu_refresh_unlock_icon_states();
            if (screens[i]->update(screens[i])) g_menu_system.close_request = g_menu_system.opened_as == MENU_PLANETS ? MENU_CLOSE_TRAVEL : MENU_CLOSE;
        }
    }
    if (g_menu_system.current && g_menu_system.current->pending_focus) {
        screen = g_menu_system.current->focus;
        if (screen->leave) screen->leave(screen, 1);
        g_menu_system.current->focus = g_menu_system.current->pending_focus;
        g_menu_system.current->pending_focus = 0;
        screen = g_menu_system.current->focus;
        if (screen->enter) screen->enter(screen, 1);
    }
    if (g_menu_system.next) {
        if (g_menu_system.current == g_menu_system.next) snd_play_from_global_bank(17, 0, 0);
        else snd_play_from_global_bank(18, 0, 0);
        for (i_leave = 0; i_leave < MENU_PANELS; i_leave++) {
            screen = g_menu_system.current->screens[i_leave];
            if (screen && screen->leave) screen->leave(screen, 0);
        }
        g_menu_system.state = MENU_CHANGES_PAGE;
        g_menu_system.previous = g_menu_system.current;
        g_menu_system.current = 0;
        g_menu_system.page_frames = 0;
    }
}
