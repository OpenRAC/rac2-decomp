#include "include_asm.h"
#include "names.h"

extern char g_pause_menu_state[];
extern int g_pause_widgets_active __attribute__((sda));
extern char g_pause_page_b[];
extern char g_menu_widget_b[];
extern int menu_clear_saved_selection(int, int);
extern int menu_update_page_input_us2(void);
extern void menu_refresh_unlock_icon_states(void);
extern int snd_play_from_global_bank(int, unsigned int, void *);
typedef struct Widget {
    int (*update)(struct Widget *);
    int unused;
    void (*open)(struct Widget *, int);
    void (*close)(struct Widget *, int);
} Widget;
typedef struct {
    char pad00[0xEC];
    Widget *widgets[14];
} Source;
typedef struct {
    int mode, count, value, padC, pad10;
    char *source;
    char *destination;
    int status;
    char pad20[0xC0];
    char *previous;
} State;

/* Updates the widgets of the current pause menu page: opens them when the page starts, runs each one, switches the active widget, and closes them when leaving. */
void menu_update_pause_widgets_us2(void)
{
    Widget **widgets = (Widget **)(((State *)g_pause_menu_state)->source + 0xEC);
    Widget *widget;
    int i, open_index, close_index;
    if (g_pause_widgets_active) {
        if (!((State *)g_pause_menu_state)->count && ((State *)g_pause_menu_state)->source == g_pause_page_b) menu_clear_saved_selection(0, 0);
        if (menu_update_page_input_us2()) {
            if (!((State *)g_pause_menu_state)->count) ((State *)g_pause_menu_state)->count = 1;
            return;
        }
    }
    if (!((State *)g_pause_menu_state)->count) {
        for (open_index = 0; open_index < 14; open_index++) {
            widget = ((Source *)((State *)g_pause_menu_state)->source)->widgets[open_index];
            if (widget && widget->open) widget->open(widget, 0);
        }
        (((State *)g_pause_menu_state)->count)++;
    }
    for (i = 0; i < 14; i++) {
        if (widgets && widgets[i] && widgets[i]->update) {
            if ((char *)widgets[i] == g_menu_widget_b) menu_refresh_unlock_icon_states();
            if (widgets[i]->update(widgets[i])) ((State *)g_pause_menu_state)->status = ((State *)g_pause_menu_state)->value == 4 ? 2 : 1;
        }
    }
    if (((State *)g_pause_menu_state)->source && *(int *)(((State *)g_pause_menu_state)->source + 0x128)) {
        widget = *(Widget **)(((State *)g_pause_menu_state)->source + 0xE8);
        if (widget->close) widget->close(widget, 1);
        *(int *)(((State *)g_pause_menu_state)->source + 0xE8) = *(int *)(((State *)g_pause_menu_state)->source + 0x128);
        *(int *)(((State *)g_pause_menu_state)->source + 0x128) = 0;
        widget = *(Widget **)(((State *)g_pause_menu_state)->source + 0xE8);
        if (widget->open) widget->open(widget, 1);
    }
    if (((State *)g_pause_menu_state)->destination) {
        if (((State *)g_pause_menu_state)->source == ((State *)g_pause_menu_state)->destination) snd_play_from_global_bank(17, 0, 0);
        else snd_play_from_global_bank(18, 0, 0);
        for (close_index = 0; close_index < 14; close_index++) {
            widget = ((Source *)((State *)g_pause_menu_state)->source)->widgets[close_index];
            if (widget && widget->close) widget->close(widget, 0);
        }
        ((State *)g_pause_menu_state)->mode = 3;
        ((State *)g_pause_menu_state)->previous = ((State *)g_pause_menu_state)->source;
        ((State *)g_pause_menu_state)->source = 0;
        ((State *)g_pause_menu_state)->count = 0;
    }
}
