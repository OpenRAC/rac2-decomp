#include "common.h"
#include "structs/ui_us2.h"
#include "game/particles.h"
#include "game/render.h"

/* quick_select_screen_draw_gadget_grid_pal, the PAL copy of quick_select_screen_draw_gadget_grid: the same C, where the fields at
   0xA18 and 0x870 move to 0xA78 and 0x880. */
typedef struct { unsigned int lo; unsigned int hi; } Word2;
extern const Word2 g_radial_info_shared_word_pair;
extern const Word2 g_radial_info_second_word_pair_a;
extern const Word2 g_radial_info_second_word_pair_b;
extern const Word2 g_radial_info_second_word_pair_c;
extern const Word2 g_info_word_pair_page;
extern char g_menu_item_table_second[];
extern UiState *g_ui __attribute__((sda));

static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

/* Draws the second item grid of the radial menu by filling in a descriptor for DrawItemGrid (PAL). */
void quick_select_screen_draw_gadget_grid_us2(UiQuickSelectScreen *self)
{
    Word2 pair_a = g_radial_info_second_word_pair_a;
    Word2 pair_b = g_radial_info_second_word_pair_b;
    Word2 pair_c = g_radial_info_second_word_pair_a;
    Word2 pair_d = g_radial_info_second_word_pair_c;
    Word2 pair_shared = g_radial_info_shared_word_pair;
    Word2 pair_page = g_info_word_pair_page;
    int desc[23];
    UiSprite *child;
    initDescriptor_340498(desc);
    desc[19] = self->in_ring;
    desc[21] = self->selected == 1;
    desc[16] = (int)self->name;
    desc[3] = self->column;
    desc[4] = self->row;
    child = &self->panel;
    desc[9] = (int)&pair_shared;
    desc[14] = 1;
    desc[13] = 0;
    desc[1] = 3;
    desc[2] = 2;
    desc[0] = (int)g_menu_item_table_second;
    desc[17] = (int)&self->name_label;
    sprite_set_image(child, g_ui->images, 0x5D);
    desc[10] = (int)child;
    desc[12] = (int)&self->cursor;
    desc[15] = (int)&self->icon;
    desc[8] = (int)&pair_d;
    desc[7] = (int)&pair_c;
    desc[11] = 0;
    desc[18] = (int)self->position;
    desc[6] = (int)&pair_b;
    desc[5] = (int)&pair_a;
    desc[20] = (int)&pair_page;
    desc[22] = 0;
    DrawItemGrid(desc);
}
