#include "common.h"
#include "structs/hero.h"
#include "structs/ui_us2.h"
#include "game/render.h"

/* ConfigureMenuChoiceList_us2, the USA v2.00 copy of ConfigureMenuChoiceList: the same C, where the menu object moves
 * to +0x39160, its fields to +0x484 and +0x4AC, and the queries sit one or two accessors later. */
extern UiState *g_ui[] __attribute__((sda));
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
extern int stub_empty_22(void), stub_empty_25(void), stub_empty_26(void), stub_empty_27(void), stub_empty_28(void), menu_always_return_true(void);
extern void menu_set_word_4b8_us2(char *, int), menu_set_word_4bc_us2(char *, int), choice_list_set_images(char *, int *), menu_set_indexed_word_488_us2(char *, int, int), menu_page_set_labels_us2(char *, int, int *);
extern int menu_choice_list_update_widgets_us2(char *, int);
/* Sets up the choices shown in the menu list, depending on what the game is doing (USA v2.00). */
void ConfigureMenuChoiceList_us2(void)
{
    if (!g_ui[0]) return;
    if (stub_empty_26()) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 5, g_race_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list));
        menu->row_places = g_pause_widget_icons_b;
        menu_set_word_4b8_us2(menu, 0);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list)); menu->selected = 0; }
    } else if (stub_empty_23() && stub_empty_24()) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 5, g_challenge_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list));
        menu->row_places = g_pause_widget_icons_c;
        menu_set_indexed_word_488_us2(menu, 0, 1);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, stub_empty_22() ^ 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, stub_empty_22() ^ 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 4, stub_empty_22() ^ 1);
        menu_set_word_4b8_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list)); menu->selected = 0; }
    } else if (stub_empty_25()) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, g_challenge_short_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list));
        menu->row_places = g_pause_widget_icons_d;
        menu_set_word_4b8_us2(menu, 0);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list)); menu->selected = 0; }
    } else if (stub_empty_28() == 0x31 || stub_empty_27() || stub_empty_28() == 0x1C) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, g_short_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list));
        menu->row_places = g_pause_widget_icons_a;
        menu_set_word_4b8_us2(menu, 0);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list)); menu->selected = 0; }
    } else {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 7, g_start_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list));
        menu->row_places = g_pause_widget_data;
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            menu_set_indexed_word_488_us2(menu, 0, 0);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 0);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 0);
        } else {
            menu_set_indexed_word_488_us2(menu, 0, 1);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        }
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 5, 1);
        if (menu_always_return_true()) {
            menu_set_word_4b8_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 1);
        } else {
            menu_set_word_4b8_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 0);
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list)); menu->selected = 3; }
        else { UiChoiceList *menu = (((UiChoiceList *)&g_ui[0]->choice_list)); menu->selected = 0; }
    }
    menu_choice_list_update_widgets_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
}
