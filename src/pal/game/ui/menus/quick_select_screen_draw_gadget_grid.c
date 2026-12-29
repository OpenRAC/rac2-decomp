#include "common.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/render.h"

/* quick_select_screen_draw_gadget_grid_pal, the PAL copy of quick_select_screen_draw_gadget_grid: the same C, where the fields at
   0xA18 and 0x870 move to 0xA78 and 0x880. */
typedef struct { unsigned int lo; unsigned int hi; } QuickScreenGadgetWord;
extern const QuickScreenGadgetWord g_radial_info_shared_word_pair;
extern const QuickScreenGadgetWord g_radial_info_second_word_pair_a;
extern const QuickScreenGadgetWord g_radial_info_second_word_pair_b;
extern const QuickScreenGadgetWord g_radial_info_second_word_pair_c;
extern const QuickScreenGadgetWord g_info_word_pair_page;
extern char g_gadgets_page_items[];
extern UiState *g_ui __attribute__((sda));

static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

/* Draws the second item grid of the radial menu by filling in a descriptor for DrawItemGrid (PAL). */
void quick_select_screen_draw_gadget_grid_pal(UiQuickSelectScreen *menu)
{
    QuickScreenGadgetWord second_a = g_radial_info_second_word_pair_a;
    QuickScreenGadgetWord second_b = g_radial_info_second_word_pair_b;
    QuickScreenGadgetWord second_a_again = g_radial_info_second_word_pair_a;
    QuickScreenGadgetWord second_c = g_radial_info_second_word_pair_c;
    QuickScreenGadgetWord shared = g_radial_info_shared_word_pair;
    QuickScreenGadgetWord page = g_info_word_pair_page;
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
