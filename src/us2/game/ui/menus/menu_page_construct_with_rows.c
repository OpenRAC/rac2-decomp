#include "names.h"
/* func_US2_003493E0, the USA v2.00 copy of func_003486A8: the same C, with the moved fields, 88-byte
   rows and the row store at +0x54. Its own unit for the template's flags.

   As in the template, the labels' addresses are recomputed at each use and the spill slots follow
   gcse's hash order, (14029 + base regno + offset) % 95 here. v2.00's order needs a base pseudo of
   145 to 163, which `o` gets from `&o`: put_var_into_stack gives an address-taken variable a fresh
   pseudo only when the address is first taken, and purge_addressof makes it a register again before
   gcse. All other uses go through `self`, the copy in the first block, which cprop rewrites to that
   pseudo in the later blocks. position_of() brings the pseudo count to 145 at `*&menu`. */
typedef unsigned char u8;
extern int *object_get_fourth_field(u8 *);
extern void *ui_return_second_arg(int, int);
extern void *pool_alloc_cell(void *);
extern void hud_init_widget_defaults_us2(void *, void *, void *);
extern void object_set_helper_result(char *, char *, int);
extern void menu_set_word_4bc_us2(u8 *, int);
extern void object_init_derived_arrays(void *, void *, void *);
extern void hud_set_widget_field_b(void *, int);
extern void object_set_second_float4(void *, float, float, float, float);
extern int menu_choice_list_update_widgets_us2(void *, int);
extern char *g_resident_data_base[] __attribute__((sda));
extern char g_choice_list_backdrop_desc[];
extern char ref_003486A8_01[];
extern char ref_003486A8_02[];
extern char ref_003486A8_03[];
extern char g_choice_list_highlight_desc[];
extern char g_choice_list_alt_backdrop_desc[];
extern char ref_003486A8_06[];
extern char g_choice_list_row_desc[];

static inline float *position_of(char *o)
{
    return *(float **)(o + 0x4a4);
}

/* Builds a menu page: its position, seven labels, background pieces and seven rows with their colors and
   text ids, then runs the first update. (USA v2.00) */
void menu_page_construct_with_rows_us2(char *menu, void *data)
{
    int *cell;
    char *self = menu;

    *(int *)(self + 0x4ac) = 0;
    menu_set_word_4bc_us2((u8 *)self, 0);
    *(void **)(self + 0x4a8) = data;
    if (data) {
        cell = ui_return_second_arg(16, pool_alloc_cell(data));
        *(int **)(self + 0x4a4) = cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;
    }
    {
        float *position = position_of(self);

        *(int *)(self + 0x4b0) = 1;
        position[0] = 250.0f;
    }
    position_of(self)[1] = 190.0f;
    object_init_derived_arrays(self + 0x0, g_choice_list_backdrop_desc, data);
    object_init_derived_arrays(self + 0x130, ref_003486A8_01, data);
    object_init_derived_arrays(self + 0x4C, ref_003486A8_02, data);
    object_init_derived_arrays(self + 0x98, ref_003486A8_03, data);
    object_init_derived_arrays(self + 0xE4, g_choice_list_highlight_desc, data);
    object_init_derived_arrays(self + 0x17C, g_choice_list_alt_backdrop_desc, data);
    object_init_derived_arrays(self + 0x1C8, ref_003486A8_06, data);
    *(int *)(self + 0x480) = 0;
    *(int *)(self + 0x4b4) = 0;
    {
        int i;
        char *row = self + 0x218;

        for (i = 0; i < 7; i++) {
            hud_init_widget_defaults_us2(row, g_choice_list_row_desc, data);
            hud_set_widget_field_b(row, 0);
            object_set_second_float4(row, 1.0f, 0.0f, 0.0f, 0.0f);
            *(int *)(row + 0x54) = 0;
            *(int *)object_get_fourth_field((u8 *)row) = 0x80F0F0F0;
            *(int *)(self + 0x488 + i * 4) = 1;
            row += 88;
        }
    }
    *(int *)object_get_fourth_field((u8 *)self + 0x0) = 0x60442D00;
    *(int *)object_get_fourth_field((u8 *)self + 0x130) = 0x55F0C070;
    *(int *)object_get_fourth_field((u8 *)self + 0x4C) = 0x55F0C070;
    *(int *)object_get_fourth_field((u8 *)self + 0x98) = 0x80FFDE8D;
    *(int *)object_get_fourth_field((u8 *)self + 0xE4) = 0x70FFFEED;
    *(int *)object_get_fourth_field((u8 *)self + 0x17C) = 0x60442D00;
    *(int *)object_get_fourth_field((u8 *)self + 0x1C8) = 0x55F0C070;
    object_set_helper_result(*&menu, g_resident_data_base[0] + 0x8710, 28);
    object_set_helper_result(self + 0x130, g_resident_data_base[0] + 0x8710, 29);
    object_set_helper_result(self + 0x4C, g_resident_data_base[0] + 0x8710, 30);
    object_set_helper_result(self + 0x98, g_resident_data_base[0] + 0x8710, 31);
    object_set_helper_result(self + 0xE4, g_resident_data_base[0] + 0x8710, 32);
    object_set_helper_result(self + 0x17C, g_resident_data_base[0] + 0x8710, 115);
    object_set_helper_result(self + 0x1C8, g_resident_data_base[0] + 0x8710, 116);
    menu_choice_list_update_widgets_us2(self, 0);
}
