#include "common.h"
#include "structs/ui.h"

extern char *g_ui[] __attribute__((sda));
extern int g_pause_sprite_values[1] __attribute__((sda));
extern int g_start_menu_texts[1] __attribute__((sda));
extern int g_race_menu_texts[1] __attribute__((sda));
extern int g_challenge_menu_texts[1] __attribute__((sda));
extern int g_challenge_short_menu_texts[1] __attribute__((sda));
extern int g_short_menu_texts[1] __attribute__((sda));
extern int g_pause_widget_icons_a[1] __attribute__((sda));
extern int g_pause_widget_icons_b[1] __attribute__((sda));
extern int g_pause_widget_icons_c[1] __attribute__((sda));
extern int g_pause_widget_icons_d[1] __attribute__((sda));
extern int g_pause_widget_data[];
extern unsigned char g_hero[];
extern int stub_empty_22(void), stub_empty_23(void), stub_empty_24(void), stub_empty_25(void), stub_empty_26(void), stub_empty_27(void), stub_empty_28(void), menu_always_return_true(void);
extern void choice_list_set_second_frame(char *, int), choice_list_set_mode(char *, int), choice_list_set_images(char *, int *), choice_list_enable_row(char *, int, int), choice_list_set_texts(char *, int, int *);
extern int choice_list_update(char *, int);
#define MENU (D_001A8CFC[0] + 0x39140)
/* Sets up the choices shown in the menu list, depending on what the game is doing. */
void ConfigureMenuChoiceList(void)
{
    if (!g_ui[0]) return;
    if (stub_empty_26()) {
        choice_list_set_mode(MENU, 1);
        choice_list_set_texts(MENU, 5, g_race_menu_texts);
        choice_list_set_images(MENU, g_pause_sprite_values);
        { char *p = MENU;
        *(int **)(p + 0x414) = g_pause_widget_icons_b;
        choice_list_set_second_frame(p, 0);
        }
        choice_list_enable_row(MENU, 0, 1);
        choice_list_enable_row(MENU, 2, 1);
        choice_list_enable_row(MENU, 3, 1);
        choice_list_enable_row(MENU, 1, 1);
        choice_list_enable_row(MENU, 4, 1);
        { char *p = MENU; *(int *)(p + 0x43C) = 0; }
    } else if (stub_empty_23() && stub_empty_24()) {
        choice_list_set_mode(MENU, 1);
        choice_list_set_texts(MENU, 5, g_challenge_menu_texts);
        choice_list_set_images(MENU, g_pause_sprite_values);
        { char *p = MENU;
        *(int **)(p + 0x414) = g_pause_widget_icons_c;
        choice_list_enable_row(p, 0, 1);
        }
        choice_list_enable_row(MENU, 1, stub_empty_22() ^ 1);
        choice_list_enable_row(MENU, 2, stub_empty_22() ^ 1);
        choice_list_enable_row(MENU, 3, 1);
        choice_list_enable_row(MENU, 4, stub_empty_22() ^ 1);
        choice_list_set_second_frame(MENU, 0);
        { char *p = MENU; *(int *)(p + 0x43C) = 0; }
    } else if (stub_empty_25()) {
        choice_list_set_mode(MENU, 1);
        choice_list_set_texts(MENU, 3, g_challenge_short_menu_texts);
        choice_list_set_images(MENU, g_pause_sprite_values);
        { char *p = MENU;
        *(int **)(p + 0x414) = g_pause_widget_icons_d;
        choice_list_set_second_frame(p, 0);
        }
        choice_list_enable_row(MENU, 0, 1);
        choice_list_enable_row(MENU, 1, 1);
        choice_list_enable_row(MENU, 2, 1);
        { char *p = MENU; *(int *)(p + 0x43C) = 0; }
    } else if (stub_empty_28() == 0x31 || stub_empty_27() || stub_empty_28() == 0x1C) {
        choice_list_set_mode(MENU, 1);
        choice_list_set_texts(MENU, 2, g_short_menu_texts);
        choice_list_set_images(MENU, g_pause_sprite_values);
        { char *p = MENU;
        *(int **)(p + 0x414) = g_pause_widget_icons_a;
        choice_list_set_second_frame(p, 0);
        }
        choice_list_enable_row(MENU, 0, 1);
        choice_list_enable_row(MENU, 1, 1);
        { char *p = MENU; *(int *)(p + 0x43C) = 0; }
    } else {
        choice_list_set_mode(MENU, 1);
        choice_list_set_texts(MENU, 7, g_start_menu_texts);
        choice_list_set_images(MENU, g_pause_sprite_values);
        { char *p = MENU;
        *(int **)(p + 0x414) = g_pause_widget_data;
        if (g_hero[0x22B4] == 1) {
            choice_list_enable_row(p, 0, 0);
            choice_list_enable_row(MENU, 1, 0);
            choice_list_enable_row(MENU, 2, 0);
        } else {
            choice_list_enable_row(p, 0, 1);
            choice_list_enable_row(MENU, 1, 1);
            choice_list_enable_row(MENU, 2, 1);
        }
        }
        choice_list_enable_row(MENU, 3, 1);
        choice_list_enable_row(MENU, 4, 1);
        choice_list_enable_row(MENU, 5, 1);
        if (menu_always_return_true()) {
            choice_list_set_second_frame(MENU, 1);
            choice_list_enable_row(MENU, 6, 1);
        } else {
            choice_list_set_second_frame(MENU, 0);
            choice_list_enable_row(MENU, 6, 0);
        }
        if (g_hero[0x22B4] == 1) { char *p = MENU; *(int *)(p + 0x43C) = 3; }
        else { char *p = MENU; *(int *)(p + 0x43C) = 0; }
    }
    choice_list_update(MENU, 0);
}
