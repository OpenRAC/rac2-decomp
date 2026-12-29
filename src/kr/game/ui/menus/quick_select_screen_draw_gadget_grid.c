#include "common.h"
#include "structs/hud.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/moby.h"
#include "globals/d001fce0.h"

/* Fills DrawItemGrid's 23-word descriptor in the order of item_grid_draw_third_mode, with the child at
   o + 0x17C set up by sprite_set_image just before f[10] takes it. */
typedef struct { unsigned int lo; unsigned int hi; } QuickScreenWeaponWord;
extern const QuickScreenWeaponWord g_radial_info_shared_word_pair;
extern UiState *g_ui __attribute__((sda));

/* Sets words 20 and 21 of an item grid descriptor to their defaults, 0 and 1. */
static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

extern const QuickScreenWeaponWord g_radial_info_second_word_pair_a;
extern const QuickScreenWeaponWord g_radial_info_second_word_pair_b;
extern const QuickScreenWeaponWord g_radial_info_second_word_pair_c;
extern const QuickScreenWeaponWord g_info_word_pair_page;
extern char g_gadgets_page_items[];

/* Draws the item description panel shown when the menu is on its second page. */
void quick_select_screen_draw_gadget_grid_kr(UiQuickSelectScreen *menu)
{
    QuickScreenWeaponWord second_a = g_radial_info_second_word_pair_a;
    QuickScreenWeaponWord second_b = g_radial_info_second_word_pair_b;
    QuickScreenWeaponWord second_a_again = g_radial_info_second_word_pair_a;
    QuickScreenWeaponWord second_c = g_radial_info_second_word_pair_c;
    QuickScreenWeaponWord shared = g_radial_info_shared_word_pair;
    QuickScreenWeaponWord page = g_info_word_pair_page;
    int descriptor[23];
    UiSprite *child;
    initDescriptor_340498(descriptor);
    descriptor[19] = menu->in_ring;
    descriptor[21] = menu->selected == 1;
    descriptor[16] = (int)menu->name;
    descriptor[3] = menu->column;
    descriptor[4] = menu->row;
    child = &menu->panel;
    descriptor[9] = (int)&shared;
    descriptor[14] = 1;
    descriptor[13] = 0;
    descriptor[1] = 3;
    descriptor[2] = 2;
    descriptor[0] = (int)g_gadgets_page_items;
    descriptor[17] = (int)&menu->name_label;
    sprite_set_image(child, g_ui->images, 0x5D);
    descriptor[10] = (int)child;
    descriptor[12] = (int)&menu->cursor;
    descriptor[15] = (int)&menu->icon;
    descriptor[8] = (int)&second_c;
    descriptor[7] = (int)&second_a_again;
    descriptor[11] = 0;
    descriptor[18] = (int)menu->position;
    descriptor[6] = (int)&second_b;
    descriptor[5] = (int)&second_a;
    descriptor[20] = (int)&page;
    descriptor[22] = 0;
    DrawItemGrid(descriptor);
}
