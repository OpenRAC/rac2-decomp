#include "names.h"
/* Build the menu descriptor, retaining its default initialization before overrides. */
typedef struct { unsigned int lo; unsigned int hi; } Word2_462A8;

extern void DrawItemGrid(int *);

extern char g_menu_item_table_second[];

extern Word2_462A8 g_info_word_pair_page __attribute__((nosda));

extern int g_item_grid_page_desc_a __attribute__((sda));

extern int g_item_grid_page_desc_b __attribute__((sda));

extern int g_item_grid_page_desc_c __attribute__((sda));

extern int g_item_grid_page_desc_d __attribute__((sda));

extern int g_item_grid_page_desc_e __attribute__((sda));

extern int g_item_grid_page_desc_f __attribute__((sda));

extern int g_item_grid_page_desc_g __attribute__((sda));

/* Presets words 20 and 21 of a page descriptor to 0 and 1. */
static __inline__ void initDescriptor_462A8(int *descriptor) { descriptor[20] = 0; descriptor[21] = 1; }

/* Fills a grid page descriptor from the menu's widgets and fields and the shared page tables,
   then draws the item grid with it. */
void item_grid_draw_page(char *menu)
{
    struct { Word2_462A8 q; int f[23] __attribute__((aligned(16))); } page;

    page.q = g_info_word_pair_page;

    initDescriptor_462A8(page.f);
    page.f[19] = *(int *)(menu + 0x494);
    page.f[21] = (*(int *)(menu + 0x498) == 0);
    page.f[3] = *(int *)(menu + 0x48C);
    page.f[4] = *(int *)(menu + 0x490);
    page.f[16] = (int)(menu + 0x448);
    page.f[9] = (int)&g_item_grid_page_desc_g;
    page.f[1] = g_item_grid_page_desc_a;
    page.f[2] = g_item_grid_page_desc_b;
    page.f[0] = (int)g_menu_item_table_second;
    page.f[17] = (int)(menu + 0x210);
    page.f[10] = (int)(menu + 0x130);
    page.f[12] = (int)(menu + 0x17C);
    page.f[15] = (int)(menu + 0x258);
    page.f[18] = *(int *)(menu + 0x400);
    page.f[8] = (int)&g_item_grid_page_desc_f;
    page.f[7] = (int)&g_item_grid_page_desc_e;
    page.f[6] = (int)&g_item_grid_page_desc_d;
    page.f[5] = (int)&g_item_grid_page_desc_c;
    page.f[14] = 0;
    page.f[11] = 0;
    page.f[13] = 0;
    page.f[20] = (int)&page.q;
    page.f[22] = 1;
    DrawItemGrid(page.f);
}
