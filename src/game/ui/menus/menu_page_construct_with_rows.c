#include "common.h"
#include "structs/ui.h"

/* Sets up the menu page's seven labels and its seven list rows. Its own unit: the labels' addresses
   are recomputed at each use and gcse numbers those pseudos in its hash table's order, which depends
   on the function's insn count. Retail's spill slots need the table of 93 buckets, which needs the
   string arguments unprecomputed (-fno-expensive-optimizations) and the row pointer walked. */
extern int *widget_get_colors(u8 *);
extern void *ui_use_cell(int, int);
extern void *pool_alloc_cell(void *);
extern void label_init(void *, void *, void *);
extern void sprite_set_image(char *, char *, int);
extern void choice_list_set_mode(u8 *, int);
extern void sprite_init(void *, void *, void *);
extern void label_set_text(void *, int);
extern void widget_set_scale(void *, float, float, float, float);
extern int choice_list_update(void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern char g_choice_list_backdrop_desc[];
extern char ref_003486A8_01[];
extern char ref_003486A8_02[];
extern char ref_003486A8_03[];
extern char g_choice_list_highlight_desc[];
extern char g_choice_list_alt_backdrop_desc[];
extern char ref_003486A8_06[];
extern char g_choice_list_row_desc[];

/* Sets up a menu page: allocates its position (250, 190) from the pool, builds its seven
   backdrop widgets and seven text rows, sets their colors and resources, and refreshes the
   choice list. */
void choice_list_init(char *menu, UiPool *data)
{
    int *allocation;

    *(int *)(menu + 0x43C) = 0;
    choice_list_set_mode((u8 *)menu, 0);
    *(void **)(menu + 0x438) = data;
    if (data) {
        allocation = ui_use_cell(16, pool_alloc_cell(data));
        *(int **)(menu + 0x434) = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    {
        float *position = *(float **)(menu + 0x434);

        *(int *)(menu + 0x440) = 1;
        position[0] = 250.0f;
    }
    (*(float **)(menu + 0x434))[1] = 190.0f;
    sprite_init(menu + 0x0, g_choice_list_backdrop_desc, data);
    sprite_init(menu + 0x130, ref_003486A8_01, data);
    sprite_init(menu + 0x4C, ref_003486A8_02, data);
    sprite_init(menu + 0x98, ref_003486A8_03, data);
    sprite_init(menu + 0xE4, g_choice_list_highlight_desc, data);
    sprite_init(menu + 0x17C, g_choice_list_alt_backdrop_desc, data);
    sprite_init(menu + 0x1C8, ref_003486A8_06, data);
    *(int *)(menu + 0x410) = 0;
    *(int *)(menu + 0x444) = 0;
    {
        int i;
        char *row = menu + 0x218;

        for (i = 0; i < 7; i++) {
            label_init(row, g_choice_list_row_desc, data);
            label_set_text(row, 0);
            widget_set_scale(row, 1.0f, 0.0f, 0.0f, 0.0f);
            *(int *)widget_get_colors((u8 *)row) = 0x80F0F0F0;
            *(int *)(menu + 0x418 + i * 4) = 1;
            row += 72;
        }
    }
    *(int *)widget_get_colors((u8 *)menu + 0x0) = 0x60442D00;
    *(int *)widget_get_colors((u8 *)menu + 0x130) = 0x55F0C070;
    *(int *)widget_get_colors((u8 *)menu + 0x4C) = 0x55F0C070;
    *(int *)widget_get_colors((u8 *)menu + 0x98) = 0x80FFDE8D;
    *(int *)widget_get_colors((u8 *)menu + 0xE4) = 0x70FFFEED;
    *(int *)widget_get_colors((u8 *)menu + 0x17C) = 0x60442D00;
    *(int *)widget_get_colors((u8 *)menu + 0x1C8) = 0x55F0C070;
    sprite_set_image(menu + 0x0, g_ui[0]->images, 28);
    sprite_set_image(menu + 0x130, g_ui[0]->images, 29);
    sprite_set_image(menu + 0x4C, g_ui[0]->images, 30);
    sprite_set_image(menu + 0x98, g_ui[0]->images, 31);
    sprite_set_image(menu + 0xE4, g_ui[0]->images, 32);
    sprite_set_image(menu + 0x17C, g_ui[0]->images, 115);
    sprite_set_image(menu + 0x1C8, g_ui[0]->images, 116);
    choice_list_update(menu, 0);
}
