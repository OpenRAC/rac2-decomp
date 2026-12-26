#include "names.h"
/* func_PAL_00350258, the PAL copy of func_0034E070: the same C, where rename func_00336B90 becomes func_PAL_003388E8; rename func_0034B2C8 becomes func_PAL_0034D490; rename func_00337C10 becomes func_PAL_00339968; pad 0x1590 becomes 5552. */
#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui __attribute__((sda));
extern char g_records_widget_data_a[];
extern char g_records_widget_data_b[];

extern void *image_table_find(int, int);
extern void bar_init(void *, int, int, void *, void *);
extern void bar_set_height(void *, int);
extern void menu_set_word_40_pal(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_fill_colors(void *, int, int);
extern void bar_set_other_colors(void *, int, int);
extern void bar_set_back_color(void *, unsigned int);
extern void bar_set_unk_38(void *, int);
extern void hud_init_pal(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void *icon_get_frame(void *);
extern void text_panel_init_pal(void *, void *);

typedef struct {
    char records[0x798];
    void *f798;
    char pad79C[4];
    char f7A0[0x15b0];
    char f1D30[0x3C];
    char f1D6C[0x250];
    char f1FBC[0x250];
    int f220C;
    int f2210;
} RecordSet;

/* Sets up the records screen: the row_ptr row texts, the ammo and bolt HUD, and the other panels (PAL layout). */
void hud_parts_init_pal(UiHudParts *screen, UiState *font_data, UiPool *context)
{
    RecordSet *set = screen;
    char *row_ptr = (char *)0x8710;
    char *end = set->records + 0x750;
    void *color;

    set->f220C = image_table_find((int)g_ui + (int)row_ptr, 0x57);
    set->f2210 = image_table_find((int)g_ui + (int)row_ptr, 0x58);
    row_ptr = set->records;
    do {
        bar_init(row_ptr, 0x20, 1, g_records_widget_data_a, context);
        bar_set_height(row_ptr, 5);
        menu_set_word_40_pal(row_ptr, 0x64);
        bar_set_value(row_ptr, 0);
        bar_set_fill_colors(row_ptr, 0x8049C1FF, 0x80001EFF);
        bar_set_other_colors(row_ptr, 0x50F0C070, 0x50F0C070);
        bar_set_back_color(row_ptr, 0x80000000);
        bar_set_unk_38(row_ptr, 1);
        row_ptr += 0x48;
    } while (row_ptr < end);
    row_ptr = set->f1D30;
    hud_init_pal(set->f7A0, font_data, context);
    icon_init(row_ptr, g_records_widget_data_b, context);
    color = widget_get_colors(row_ptr);
    *(float *)color = 2155905152.0f;
    color = icon_get_frame(row_ptr);
    *(float *)color = 60008.0f;
    color = icon_get_frame(row_ptr);
    *(int *)((char *)color + 4) = 0;
    set->f798 = context;
    text_panel_init_pal(set->f1D6C, context);
    text_panel_init_pal(set->f1FBC, context);
}
