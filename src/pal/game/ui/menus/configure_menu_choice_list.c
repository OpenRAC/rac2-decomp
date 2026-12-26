#include "common.h"
#include "structs/hero.h"
#include "structs/ui_pal.h"
#include "game/render.h"

/* ConfigureMenuChoiceList_pal, the PAL copy of ConfigureMenuChoiceList: the same C, where the menu object moves
 * to +0x39160, its fields to +0x484 and +0x4AC, and each query is the next accessor along. */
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
extern void choice_list_set_second_frame_pal(char *, int), choice_list_set_mode_pal(char *, int), choice_list_set_images(char *, int *), choice_list_enable_row_pal(char *, int, int), choice_list_set_texts_pal(char *, int, int *);
extern int choice_list_update_pal(char *, int);
void ConfigureMenuChoiceList_pal(void)
{
    if (!g_ui[0]) return;
    if (stub_empty_26()) {
        choice_list_set_mode_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        choice_list_set_texts_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 5, g_race_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_b;
        choice_list_set_second_frame_pal(p, 0);
        }
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (stub_empty_23() && stub_empty_24()) {
        choice_list_set_mode_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        choice_list_set_texts_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 5, g_challenge_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_c;
        choice_list_enable_row_pal(p, 0, 1);
        }
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1, stub_empty_22() ^ 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 2, stub_empty_22() ^ 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 4, stub_empty_22() ^ 1);
        choice_list_set_second_frame_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (stub_empty_25()) {
        choice_list_set_mode_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        choice_list_set_texts_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 3, g_challenge_short_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_d;
        choice_list_set_second_frame_pal(p, 0);
        }
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (stub_empty_28() == 0x31 || stub_empty_27() || stub_empty_28() == 0x1C) {
        choice_list_set_mode_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        choice_list_set_texts_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 2, g_short_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_a;
        choice_list_set_second_frame_pal(p, 0);
        }
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else {
        choice_list_set_mode_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        choice_list_set_texts_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 7, g_start_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_data;
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            choice_list_enable_row_pal(p, 0, 0);
            choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 0);
            choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 0);
        } else {
            choice_list_enable_row_pal(p, 0, 1);
            choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
            choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        }
        }
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 5, 1);
        if (menu_always_return_true()) {
            choice_list_set_second_frame_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
            choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 1);
        } else {
            choice_list_set_second_frame_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
            choice_list_enable_row_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 0);
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 3; }
        else { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    }
    choice_list_update_pal((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
}
