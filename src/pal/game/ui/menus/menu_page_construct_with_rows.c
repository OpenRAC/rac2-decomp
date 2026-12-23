#include "names.h"
/* func_PAL_0034A870, the PAL copy of func_003486A8: the same C, where rename func_00348578 becomes func_PAL_0034A740; rename func_003369A8 becomes func_PAL_00338688; rename func_003489E8 becomes func_PAL_0034ABB0. */
/* Sets up the menu page's seven labels and its seven list rows. Its own unit: the labels' addresses
   are recomputed at each use and gcse numbers those pseudos in its hash table's order, which depends
   on the function's insn count. Retail's spill slots need the table of 93 buckets, which needs the
   string arguments unprecomputed (-fno-expensive-optimizations) and the row pointer walked. */
typedef unsigned char u8;
extern int *object_get_fourth_field(u8 *);
extern void *ui_return_second_arg(int, int);
extern void *pool_alloc_cell(void *);
extern void hud_init_widget_defaults_pal(void *, void *, void *);
extern void object_set_helper_result(char *, char *, int);
extern void menu_set_field_44c_pal(u8 *, int);
extern void object_init_derived_arrays(void *, void *, void *);
extern void hud_set_widget_field_b(void *, int);
extern void object_set_second_float4(void *, float, float, float, float);
extern int UpdateMenuChoiceListWidgets_pal(void *, int);
extern char *g_resident_data_base[] __attribute__((sda));
extern char g_choice_list_backdrop_desc[];
extern char ref_003486A8_01[];
extern char ref_003486A8_02[];
extern char ref_003486A8_03[];
extern char g_choice_list_highlight_desc[];
extern char g_choice_list_alt_backdrop_desc[];
extern char ref_003486A8_06[];
extern char g_choice_list_row_desc[];

void menu_page_construct_with_rows_pal(char *menu, void *data)
{
    int *origin;

    *(int *)(menu + 0x4ac) = 0;
    menu_set_field_44c_pal((u8 *)menu, 0);
    *(void **)(menu + 0x4a8) = data;
    if (data) {
        origin = ui_return_second_arg(16, pool_alloc_cell(data));
        *(int **)(menu + 0x4a4) = origin;
        origin[1] = 0;
        origin[2] = 0;
        origin[3] = 0;
        origin[0] = 0;
    }
    {
        float *position = *(float **)(menu + 0x4a4);

        *(int *)(menu + 0x4b0) = 1;
        position[0] = 250.0f;
    }
    (*(float **)(menu + 0x4a4))[1] = 190.0f;
    object_init_derived_arrays(menu + 0x0, g_choice_list_backdrop_desc, data);
    object_init_derived_arrays(menu + 0x130, ref_003486A8_01, data);
    object_init_derived_arrays(menu + 0x4C, ref_003486A8_02, data);
    object_init_derived_arrays(menu + 0x98, ref_003486A8_03, data);
    object_init_derived_arrays(menu + 0xE4, g_choice_list_highlight_desc, data);
    object_init_derived_arrays(menu + 0x17C, g_choice_list_alt_backdrop_desc, data);
    object_init_derived_arrays(menu + 0x1C8, ref_003486A8_06, data);
    *(int *)(menu + 0x480) = 0;
    *(int *)(menu + 0x4b4) = 0;
    {
        int i;
        char *row = menu + 0x218;

        for (i = 0; i < 7; i++) {
            hud_init_widget_defaults_pal(row, g_choice_list_row_desc, data);
            hud_set_widget_field_b(row, 0);
            object_set_second_float4(row, 1.0f, 0.0f, 0.0f, 0.0f);
            *(int *)object_get_fourth_field((u8 *)row) = 0x80F0F0F0;
            *(int *)(menu + 0x488 + i * 4) = 1;
            row += 88;
        }
    }
    *(int *)object_get_fourth_field((u8 *)menu + 0x0) = 0x60442D00;
    *(int *)object_get_fourth_field((u8 *)menu + 0x130) = 0x55F0C070;
    *(int *)object_get_fourth_field((u8 *)menu + 0x4C) = 0x55F0C070;
    *(int *)object_get_fourth_field((u8 *)menu + 0x98) = 0x80FFDE8D;
    *(int *)object_get_fourth_field((u8 *)menu + 0xE4) = 0x70FFFEED;
    *(int *)object_get_fourth_field((u8 *)menu + 0x17C) = 0x60442D00;
    *(int *)object_get_fourth_field((u8 *)menu + 0x1C8) = 0x55F0C070;
    object_set_helper_result(menu + 0x0, g_resident_data_base[0] + 0x8710, 28);
    object_set_helper_result(menu + 0x130, g_resident_data_base[0] + 0x8710, 29);
    object_set_helper_result(menu + 0x4C, g_resident_data_base[0] + 0x8710, 30);
    object_set_helper_result(menu + 0x98, g_resident_data_base[0] + 0x8710, 31);
    object_set_helper_result(menu + 0xE4, g_resident_data_base[0] + 0x8710, 32);
    object_set_helper_result(menu + 0x17C, g_resident_data_base[0] + 0x8710, 115);
    object_set_helper_result(menu + 0x1C8, g_resident_data_base[0] + 0x8710, 116);
    UpdateMenuChoiceListWidgets_pal(menu, 0);
}
