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
extern char g_menu_item_table_second[];
extern UiState *g_ui __attribute__((sda));

static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

/* Draws the second item grid of the radial menu by filling in a descriptor for DrawItemGrid (PAL). */
void quick_select_screen_draw_gadget_grid_pal(UiQuickSelectScreen *menu)
{
    QuickScreenGadgetWord q0 = g_radial_info_second_word_pair_a;
    QuickScreenGadgetWord q1 = g_radial_info_second_word_pair_b;
    QuickScreenGadgetWord q2 = g_radial_info_second_word_pair_a;
    QuickScreenGadgetWord q3 = g_radial_info_second_word_pair_c;
    QuickScreenGadgetWord q4 = g_radial_info_shared_word_pair;
    QuickScreenGadgetWord q5 = g_info_word_pair_page;
    int descriptor[23];
    UiSprite *child;
    initDescriptor_340498(descriptor);
    descriptor[19] = menu->in_ring;
    descriptor[21] = menu->selected == 1;
    descriptor[16] = (int)menu->name;
    descriptor[3] = menu->column;
    descriptor[4] = menu->row;
    child = &menu->panel;
    descriptor[9] = (int)&q4;
    descriptor[14] = 1;
    descriptor[13] = 0;
    descriptor[1] = 3;
    descriptor[2] = 2;
    descriptor[0] = (int)g_menu_item_table_second;
    descriptor[17] = (int)&menu->name_label;
    sprite_set_image(child, g_ui->images, 0x5D);
    descriptor[10] = (int)child;
    descriptor[12] = (int)&menu->cursor;
    descriptor[15] = (int)&menu->icon;
    descriptor[8] = (int)&q3;
    descriptor[7] = (int)&q2;
    descriptor[11] = 0;
    descriptor[18] = (int)menu->position;
    descriptor[6] = (int)&q1;
    descriptor[5] = (int)&q0;
    descriptor[20] = (int)&q5;
    descriptor[22] = 0;
    DrawItemGrid(descriptor);
}
