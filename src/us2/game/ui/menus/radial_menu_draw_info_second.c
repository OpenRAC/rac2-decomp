#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_00341548, the USA v2.00 copy of func_00340638: the same C, where the fields at
   0x870 and 0xA18 move to 0x880 and 0xA78. */

typedef struct { unsigned int lo; unsigned int hi; } Word2;
extern const Word2 g_radial_info_shared_word_pair;
extern const Word2 g_radial_info_second_word_pair_a;
extern const Word2 g_radial_info_second_word_pair_b;
extern const Word2 g_radial_info_second_word_pair_c;
extern const Word2 g_info_word_pair_page;
extern char g_menu_item_table_second[];
extern UiState *g_ui __attribute__((sda));
extern void sprite_set_image(void *, void *, int);
extern void DrawItemGrid(int *);

static __inline__ void initDescriptor_340498(int *desc) { desc[20] = 0; desc[21] = 1; }

void quick_select_screen_draw_gadget_grid_us2(UiQuickSelectScreen *menu)
{
    Word2 q0 = g_radial_info_second_word_pair_a;
    Word2 q1 = g_radial_info_second_word_pair_b;
    Word2 q2 = g_radial_info_second_word_pair_a;
    Word2 q3 = g_radial_info_second_word_pair_c;
    Word2 q4 = g_radial_info_shared_word_pair;
    Word2 q5 = g_info_word_pair_page;
    int desc[23];
    UiSprite *child;
    initDescriptor_340498(desc);
    desc[19] = menu->in_ring;
    desc[21] = menu->selected == 1;
    desc[16] = (int)menu->name;
    desc[3] = menu->column;
    desc[4] = menu->row;
    child = &menu->panel;
    desc[9] = (int)&q4;
    desc[14] = 1;
    desc[13] = 0;
    desc[1] = 3;
    desc[2] = 2;
    desc[0] = (int)g_menu_item_table_second;
    desc[17] = (int)&menu->name_label;
    sprite_set_image(child, g_ui->images, 0x5D);
    desc[10] = (int)child;
    desc[12] = (int)&menu->cursor;
    desc[15] = (int)&menu->icon;
    desc[8] = (int)&q3;
    desc[7] = (int)&q2;
    desc[11] = 0;
    desc[18] = (int)menu->position;
    desc[6] = (int)&q1;
    desc[5] = (int)&q0;
    desc[20] = (int)&q5;
    desc[22] = 0;
    DrawItemGrid(desc);
}
