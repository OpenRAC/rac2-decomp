#include "common.h"
#include "structs/ui.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/text.h"

/* choice_list_init_us2, the USA v2.00 copy of choice_list_init: the same C, with the moved fields, 88-byte
   rows and the row store at +0x54. Its own unit for the template's flags.

   As in the template, the labels' addresses are recomputed at each use and the spill slots follow
   gcse's hash order, (14029 + base regno + offset) % 95 here. v2.00's order needs a base pseudo of
   145 to 163, which `o` gets from `&o`: put_var_into_stack gives an address-taken variable a fresh
   pseudo only when the address is first taken, and purge_addressof makes it a register again before
   gcse. All other uses go through `self`, the copy in the first block, which cprop rewrites to that
   pseudo in the later blocks. position_of() brings the pseudo count to 145 at `*&menu`. */
extern void label_init_us2(void *, void *, void *);
extern void menu_set_word_4bc_us2(u8 *, int);
extern int menu_choice_list_update_widgets_us2(void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern char g_choice_list_backdrop_desc[];
extern char g_menu_widget_desc_second[];
extern char g_menu_widget_desc_fourth[];
extern char g_menu_frame_desc[];
extern char g_choice_list_highlight_desc[];
extern char g_choice_list_alt_backdrop_desc[];
extern char g_menu_row_frame_sprite[];
extern char g_choice_list_row_desc[];

static inline float *position_of(char *o)
{
    return *(float **)(o + 0x4a4);
}

/* Builds a menu page: its position, seven labels, background pieces and seven rows with their colors and
   text ids, then runs the first update. (USA v2.00) */
void choice_list_init_us2(UiChoiceList *menu, UiPool *data)
{
    int *allocation;
    UiChoiceList *self = menu;

    *(int *)((char *)self + 0x4ac) = 0;
    menu_set_word_4bc_us2((u8 *)self, 0);
    *(void **)((char *)self + 0x4a8) = data;
    if (data) {
        allocation = ui_use_cell(16, pool_alloc_cell(data));
        *(int **)((char *)self + 0x4a4) = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    {
        float *position = position_of(self);

        *(int *)((char *)self + 0x4b0) = 1;
        position[0] = 250.0f;
    }
    position_of(self)[1] = 190.0f;
    sprite_init((char *)self + 0x0, g_choice_list_backdrop_desc, data);
    sprite_init(&self->border, g_menu_widget_desc_second, data);
    sprite_init(&self->frame, g_menu_widget_desc_fourth, data);
    sprite_init(&self->lines, g_menu_frame_desc, data);
    sprite_init(&self->highlight, g_choice_list_highlight_desc, data);
    sprite_init(&self->row_back, g_choice_list_alt_backdrop_desc, data);
    sprite_init(&self->row_frame, g_menu_row_frame_sprite, data);
    *(int *)((char *)self + 0x480) = 0;
    *(int *)((char *)self + 0x4b4) = 0;
    {
        int i;
        char *row = menu->labels;

        for (i = 0; i < 7; i++) {
            label_init_us2(row, g_choice_list_row_desc, data);
            label_set_text(row, 0);
            widget_set_scale(row, 1.0f, 0.0f, 0.0f, 0.0f);
            *(int *)(row + 0x54) = 0;
            *(int *)widget_get_colors(row) = 0x80F0F0F0;
            *(int *)((char *)menu + 0x488 + i * 4) = 1;
            row += 88;
        }
    }
    *(int *)widget_get_colors((u8 *)self + 0x0) = 0x60442D00;
    *(int *)widget_get_colors(&self->border) = 0x55F0C070;
    *(int *)widget_get_colors(&self->frame) = 0x55F0C070;
    *(int *)widget_get_colors(&self->lines) = 0x80FFDE8D;
    *(int *)widget_get_colors(&self->highlight) = 0x70FFFEED;
    *(int *)widget_get_colors(&self->row_back) = 0x60442D00;
    *(int *)widget_get_colors(&self->row_frame) = 0x55F0C070;
    sprite_set_image(*&menu, g_ui[0]->images, 28);
    sprite_set_image(&self->border, g_ui[0]->images, 29);
    sprite_set_image(&self->frame, g_ui[0]->images, 30);
    sprite_set_image(&self->lines, g_ui[0]->images, 31);
    sprite_set_image(&self->highlight, g_ui[0]->images, 32);
    sprite_set_image(&self->row_back, g_ui[0]->images, 115);
    sprite_set_image(&self->row_frame, g_ui[0]->images, 116);
    menu_choice_list_update_widgets_us2(self, 0);
}
