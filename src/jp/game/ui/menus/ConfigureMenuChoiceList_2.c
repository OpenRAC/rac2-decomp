#include "common.h"
#include "structs/hero.h"
#include "structs/ui_kr.h"
#include "game/render.h"
#include "game/ui.h"

extern unsigned int level_is_mode_in_set(void);
extern unsigned int level_run_mode_update_zero(void);
extern int choice_list_update_jp(struct UiChoiceList *m, int pad);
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
extern int level_is_mode_twenty_five(void), level_is_special_global_value(void), level_is_special_mode_active(void), ref_JP_L00_00348D88_00(void), hero_get_state(void), stub_return_one_l00(void);
extern void menu_set_word_4b8_jp(char *, int), menu_set_word_4bc_jp(char *, int), choice_list_set_images(char *, int *), menu_set_indexed_word_488_jp(char *, int, int), menu_page_set_labels_jp(char *, int, int *);
void ConfigureMenuChoiceList_l00_jp(void)
{
    if (!g_ui[0]) return;
    if (level_is_special_mode_active()) {
        menu_set_word_4bc_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 5, g_race_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_b;
        menu_set_word_4b8_jp(p, 0);
        }
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (level_is_mode_in_set() && level_run_mode_update_zero()) {
        menu_set_word_4bc_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 5, g_challenge_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_c;
        menu_set_indexed_word_488_jp(p, 0, 1);
        }
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1, level_is_mode_twenty_five() ^ 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 2, level_is_mode_twenty_five() ^ 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 4, level_is_mode_twenty_five() ^ 1);
        menu_set_word_4b8_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (level_is_special_global_value()) {
        menu_set_word_4bc_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 3, g_challenge_short_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_d;
        menu_set_word_4b8_jp(p, 0);
        }
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (hero_get_state() == 0x31 || ref_JP_L00_00348D88_00() || hero_get_state() == 0x1C) {
        menu_set_word_4bc_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 2, g_short_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_icons_a;
        menu_set_word_4b8_jp(p, 0);
        }
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else {
        menu_set_word_4bc_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 7, g_start_menu_texts);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), g_pause_sprite_values);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = g_pause_widget_data;
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            menu_set_indexed_word_488_jp(p, 0, 0);
            menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 0);
            menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 0);
        } else {
            menu_set_indexed_word_488_jp(p, 0, 1);
            menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
            menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        }
        }
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 5, 1);
        if (stub_return_one_l00()) {
            menu_set_word_4b8_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
            menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 1);
        } else {
            menu_set_word_4b8_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
            menu_set_indexed_word_488_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 0);
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 3; }
        else { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    }
    choice_list_update_jp((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
}
