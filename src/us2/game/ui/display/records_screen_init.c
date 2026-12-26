#include "names.h"
/* func_US2_0034EDB8, the USA v2.00 copy of func_0034E070: the same C, where rename func_00336B90 becomes func_US2_00337A38; rename func_0034B2C8 becomes func_US2_0034C008; rename func_00337C10 becomes func_US2_00338AB8; pad 0x1590 becomes 5552. */
#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui __attribute__((sda));
extern char g_records_widget_data_a[];
extern char g_records_widget_data_b[];

extern void *image_table_find(int, int);
extern void bar_init(void *, int, int, void *, void *);
extern void bar_set_height(void *, int);
extern void menu_set_word_40_us2(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_fill_colors(void *, int, int);
extern void bar_set_other_colors(void *, int, int);
extern void bar_set_back_color(void *, unsigned int);
extern void bar_set_unk_38(void *, int);
extern void hud_init_us2(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void *icon_get_frame(void *);
extern void text_panel_init_us2(void *, void *);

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

/* Sets up the records screen: looks up two table entries, initialises the 20 record rows and the ammo/bolt HUD,
   the title label and two text panels. (USA v2.00) */
void hud_parts_init_us2(UiHudParts *object, UiState *font, UiPool *pool)
{
    RecordSet *set = object;
    char *record = (char *)0x8710;
    char *end = set->records + 0x750;
    void *colour;

    set->f220C = image_table_find((int)g_ui + (int)record, 0x57);
    set->f2210 = image_table_find((int)g_ui + (int)record, 0x58);
    record = set->records;
    do {
        bar_init(record, 0x20, 1, g_records_widget_data_a, pool);
        bar_set_height(record, 5);
        menu_set_word_40_us2(record, 0x64);
        bar_set_value(record, 0);
        bar_set_fill_colors(record, 0x8049C1FF, 0x80001EFF);
        bar_set_other_colors(record, 0x50F0C070, 0x50F0C070);
        bar_set_back_color(record, 0x80000000);
        bar_set_unk_38(record, 1);
        record += 0x48;
    } while (record < end);
    record = set->f1D30;
    hud_init_us2(set->f7A0, font, pool);
    icon_init(record, g_records_widget_data_b, pool);
    colour = widget_get_colors(record);
    *(float *)colour = 2155905152.0f;
    colour = icon_get_frame(record);
    *(float *)colour = 60008.0f;
    colour = icon_get_frame(record);
    *(int *)((char *)colour + 4) = 0;
    set->f798 = pool;
    text_panel_init_us2(set->f1D6C, pool);
    text_panel_init_us2(set->f1FBC, pool);
}
