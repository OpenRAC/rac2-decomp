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
void choice_list_init(UiChoiceList *menu, UiPool *data)
{
    int *allocation;

    menu->selected = 0;
    choice_list_set_mode((u8 *)menu, 0);
    menu->pool = data;
    if (data) {
        allocation = ui_use_cell(16, pool_alloc_cell(data));
        menu->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    {
        float *position = menu->position;

        menu->is_enabled = 1;
        position[0] = 250.0f;
    }
    (menu->position)[1] = 190.0f;
    sprite_init((char *)menu + 0x0, g_choice_list_backdrop_desc, data);
    sprite_init(&menu->border, ref_003486A8_01, data);
    sprite_init(&menu->frame, ref_003486A8_02, data);
    sprite_init(&menu->lines, ref_003486A8_03, data);
    sprite_init(&menu->highlight, g_choice_list_highlight_desc, data);
    sprite_init(&menu->row_back, g_choice_list_alt_backdrop_desc, data);
    sprite_init(&menu->row_frame, ref_003486A8_06, data);
    *(int *)((char *)menu + 0x410) = 0;
    menu->count = 0;
    {
        int i;
        char *row = menu->labels;

        for (i = 0; i < 7; i++) {
            label_init(row, g_choice_list_row_desc, data);
            label_set_text(row, 0);
            widget_set_scale(row, 1.0f, 0.0f, 0.0f, 0.0f);
            *(int *)widget_get_colors((u8 *)row) = 0x80F0F0F0;
            *(int *)((char *)menu + 0x418 + i * 4) = 1;
            row += 72;
        }
    }
    *(int *)widget_get_colors((u8 *)menu + 0x0) = 0x60442D00;
    *(int *)widget_get_colors(&menu->border) = 0x55F0C070;
    *(int *)widget_get_colors(&menu->frame) = 0x55F0C070;
    *(int *)widget_get_colors(&menu->lines) = 0x80FFDE8D;
    *(int *)widget_get_colors(&menu->highlight) = 0x70FFFEED;
    *(int *)widget_get_colors(&menu->row_back) = 0x60442D00;
    *(int *)widget_get_colors(&menu->row_frame) = 0x55F0C070;
    sprite_set_image((char *)menu + 0x0, g_ui[0]->images, 28);
    sprite_set_image(&menu->border, g_ui[0]->images, 29);
    sprite_set_image(&menu->frame, g_ui[0]->images, 30);
    sprite_set_image(&menu->lines, g_ui[0]->images, 31);
    sprite_set_image(&menu->highlight, g_ui[0]->images, 32);
    sprite_set_image(&menu->row_back, g_ui[0]->images, 115);
    sprite_set_image(&menu->row_frame, g_ui[0]->images, 116);
    choice_list_update(menu, 0);
}
