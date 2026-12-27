#include "common.h"
#include "structs/ui.h"
#include "structs/ui_pal.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/text.h"

/* choice_list_init_pal, the PAL copy of choice_list_init: the same C, where rename choice_list_set_mode becomes choice_list_set_mode_pal; rename label_init becomes label_init_pal; rename choice_list_update becomes choice_list_update_pal. */
/* Sets up the menu page's seven labels and its seven list rows. Its own unit: the labels' addresses
   are recomputed at each use and gcse numbers those pseudos in its hash table's order, which depends
   on the function's insn count. Retail's spill slots need the table of 93 buckets, which needs the
   string arguments unprecomputed (-fno-expensive-optimizations) and the row pointer walked. */
extern void label_init_pal(void *, void *, void *);
extern void choice_list_set_mode_pal(u8 *, int);
extern int choice_list_update_pal(void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern char g_choice_list_backdrop_desc[];
extern char g_menu_widget_desc_second[];
extern char g_menu_widget_desc_fourth[];
extern char g_menu_frame_desc[];
extern char g_choice_list_highlight_desc[];
extern char g_choice_list_alt_backdrop_desc[];
extern char g_menu_row_frame_sprite[];
extern char g_choice_list_row_desc[];

void choice_list_init_pal(UiChoiceList *menu, UiPool *data)
{
    int *allocation;

    *(int *)((char *)menu + 0x4ac) = 0;
    choice_list_set_mode_pal((u8 *)menu, 0);
    *(void **)((char *)menu + 0x4a8) = data;
    if (data) {
        allocation = ui_use_cell(16, pool_alloc_cell(data));
        *(int **)((char *)menu + 0x4a4) = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    {
        float *position = *(float **)((char *)menu + 0x4a4);

        *(int *)((char *)menu + 0x4b0) = 1;
        position[0] = 250.0f;
    }
    (*(float **)((char *)menu + 0x4a4))[1] = 190.0f;
    sprite_init((char *)menu + 0x0, g_choice_list_backdrop_desc, data);
    sprite_init(&menu->border, g_menu_widget_desc_second, data);
    sprite_init(&menu->frame, g_menu_widget_desc_fourth, data);
    sprite_init(&menu->lines, g_menu_frame_desc, data);
    sprite_init(&menu->highlight, g_choice_list_highlight_desc, data);
    sprite_init(&menu->row_back, g_choice_list_alt_backdrop_desc, data);
    sprite_init(&menu->row_frame, g_menu_row_frame_sprite, data);
    *(int *)((char *)menu + 0x480) = 0;
    *(int *)((char *)menu + 0x4b4) = 0;
    {
        int i;
        char *row = menu->labels;

        for (i = 0; i < 7; i++) {
            label_init_pal(row, g_choice_list_row_desc, data);
            label_set_text(row, 0);
            widget_set_scale(row, 1.0f, 0.0f, 0.0f, 0.0f);
            *(int *)widget_get_colors(row) = 0x80F0F0F0;
            *(int *)((char *)menu + 0x488 + i * 4) = 1;
            row += 88;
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
    choice_list_update_pal(menu, 0);
}
