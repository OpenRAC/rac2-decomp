#include "common.h"
#include "structs/hero.h"
#include "structs/ui_us2.h"

/* ConfigureMenuChoiceList_l00_us2, the level copy of ConfigureMenuChoiceList_us2: the same C, with the level's own
 * accessors. The menu data sits elsewhere in each level, and the accessor _07 is a 48-byte
 * function in levels 18, 19 and 20 but level_return_zero in the others. */
extern UiState *g_ui[] __attribute__((sda));
extern int ref_US2_L00_00345740_00[1] __attribute__((sda)), ref_US2_L00_00345740_01[1] __attribute__((sda));
extern int ref_US2_L00_00345740_02[1] __attribute__((sda)), ref_US2_L00_00345740_03[1] __attribute__((sda));
extern int ref_US2_L00_00345740_04[1] __attribute__((sda)), ref_US2_L00_00345740_05[1] __attribute__((sda));
extern int ref_US2_L00_00345740_06[1] __attribute__((sda)), ref_US2_L00_00345740_08[1] __attribute__((sda));
extern int ref_US2_L00_00345740_09[1] __attribute__((sda)), ref_US2_L00_00345740_10[1] __attribute__((sda));
extern int ref_US2_L00_00345740_11[];
extern int level_is_mode_twenty_five(void), level_is_mode_in_set(void), level_run_mode_update_zero(void), level_is_special_global_value(void), level_is_special_mode_active(void), level_get_global_word(void), stub_l00_return_one(void);
extern int ref_US2_L00_00345740_07(void);
extern void menu_set_word_4b8_us2(char *, int), menu_set_word_4bc_us2(char *, int), choice_list_set_images(char *, int *), menu_set_indexed_word_488_us2(char *, int, int), menu_page_set_labels_us2(char *, int, int *);
extern int menu_choice_list_update_widgets_us2(char *, int);
void ConfigureMenuChoiceList_l00_us2(void)
{
    if (!g_ui[0]) return;
    if (level_is_special_mode_active()) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 5, ref_US2_L00_00345740_00);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), ref_US2_L00_00345740_01);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = ref_US2_L00_00345740_02;
        menu_set_word_4b8_us2(p, 0);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (level_is_mode_in_set() && level_run_mode_update_zero()) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 5, ref_US2_L00_00345740_03);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), ref_US2_L00_00345740_01);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = ref_US2_L00_00345740_04;
        menu_set_indexed_word_488_us2(p, 0, 1);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, level_is_mode_twenty_five() ^ 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, level_is_mode_twenty_five() ^ 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 4, level_is_mode_twenty_five() ^ 1);
        menu_set_word_4b8_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (level_is_special_global_value()) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, ref_US2_L00_00345740_05);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), ref_US2_L00_00345740_01);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = ref_US2_L00_00345740_06;
        menu_set_word_4b8_us2(p, 0);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else if (level_get_global_word() == 0x31 || ref_US2_L00_00345740_07() || level_get_global_word() == 0x1C) {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, ref_US2_L00_00345740_08);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), ref_US2_L00_00345740_01);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = ref_US2_L00_00345740_09;
        menu_set_word_4b8_us2(p, 0);
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    } else {
        menu_set_word_4bc_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
        menu_page_set_labels_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 7, ref_US2_L00_00345740_10);
        choice_list_set_images((((UiChoiceList *)&g_ui[0]->choice_list)), ref_US2_L00_00345740_01);
        { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list));
        p->row_places = ref_US2_L00_00345740_11;
        if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            menu_set_indexed_word_488_us2(p, 0, 0);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 0);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 0);
        } else {
            menu_set_indexed_word_488_us2(p, 0, 1);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1, 1);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 2, 1);
        }
        }
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 3, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 4, 1);
        menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 5, 1);
        if (stub_l00_return_one()) {
            menu_set_word_4b8_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 1);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 1);
        } else {
            menu_set_word_4b8_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
            menu_set_indexed_word_488_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 6, 0);
        }
        if (g_hero.vehicle_mode == HERO_AS_CLANK) { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 3; }
        else { UiChoiceList *p = (((UiChoiceList *)&g_ui[0]->choice_list)); p->selected = 0; }
    }
    menu_choice_list_update_widgets_us2((((UiChoiceList *)&g_ui[0]->choice_list)), 0);
}
