#include "common.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/render.h"

/* Fills DrawItemGrid's 23-word descriptor in the order of item_grid_draw_third_mode, with the child at
   o + 0x17C set up by sprite_set_image just before f[10] takes it. */
typedef struct { unsigned int lo; unsigned int hi; } QuickScreenWeaponWord;
extern const QuickScreenWeaponWord g_radial_info_left_word_pair_a;
extern const QuickScreenWeaponWord g_radial_info_left_word_pair_b;
extern const QuickScreenWeaponWord g_radial_info_left_word_pair_c;
extern const QuickScreenWeaponWord g_radial_info_shared_word_pair;
extern char g_weapons_page_items[];
extern UiState *g_ui __attribute__((sda));

/* Sets words 20 and 21 of an item grid descriptor to their defaults, 0 and 1. */
static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

/* Draws the item description panel on the left side of the radial menu. */
void quick_select_screen_draw_weapon_grid_jp(UiQuickSelectScreen *menu)
{
    QuickScreenWeaponWord left_a = g_radial_info_left_word_pair_a;
    QuickScreenWeaponWord left_b = g_radial_info_left_word_pair_b;
    QuickScreenWeaponWord left_a_again = g_radial_info_left_word_pair_a;
    QuickScreenWeaponWord left_c = g_radial_info_left_word_pair_c;
    QuickScreenWeaponWord shared = g_radial_info_shared_word_pair;
    int descriptor[23];
    UiSprite *title_widget;

    initDescriptor_340498(descriptor);
    descriptor[19] = menu->in_ring;
    descriptor[21] = menu->selected == 0;
    descriptor[3] = menu->column;
    descriptor[4] = menu->row;
    descriptor[16] = (int)menu->name;
    descriptor[9] = (int)&shared;
    descriptor[1] = 4;
    descriptor[2] = 6;
    descriptor[0] = (int)g_weapons_page_items;
    descriptor[17] = (int)&menu->name_label;
    descriptor[13] = (int)&menu->bar;
    descriptor[14] = 0;
    title_widget = &menu->panel;
    sprite_set_image(title_widget, g_ui->images, 0x23);
    descriptor[10] = (int)title_widget;
    descriptor[12] = (int)&menu->cursor;
    descriptor[11] = (int)&menu->backdrop;
    descriptor[15] = (int)&menu->icon;
    descriptor[18] = (int)menu->position;
    descriptor[8] = (int)&left_c;
    descriptor[7] = (int)&left_a_again;
    descriptor[6] = (int)&left_b;
    descriptor[5] = (int)&left_a;
    descriptor[22] = 0;
    DrawItemGrid(descriptor);
}
