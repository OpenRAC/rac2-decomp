#include "common.h"
#include "structs/ui.h"

extern UiState *g_ui __attribute__((sda));
extern char g_records_widget_data_a[];
extern char g_records_widget_data_b[];

extern void *image_table_find(int, int);
extern void bar_init(void *, int, int, void *, void *);
extern void bar_set_height(void *, int);
extern void bar_set_max(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_fill_colors(void *, int, int);
extern void bar_set_other_colors(void *, int, int);
extern void bar_set_back_color(void *, unsigned int);
extern void bar_set_unk_38(void *, int);
extern void hud_init(void *, void *, void *);
extern void icon_init(void *, void *, void *);
extern int *widget_get_colors(void *);
extern void *icon_get_frame(void *);
extern void text_panel_init(void *, void *);

typedef struct {
    char records[0x798];
    void *f798;
    char pad79C[4];
    char f7A0[0x1590];
    char f1D30[0x3C];
    char f1D6C[0x250];
    char f1FBC[0x250];
    int f220C;
    int f2210;
} RecordSet;

/* Sets up the records screen: the record row texts, the ammo and bolt HUD, and the other panels. */
void hud_parts_init(UiHudParts *object, UiState *font_data, UiPool *context)
{
    RecordSet *set = object;
    char *record = (char *)0x8710;
    char *end = set->records + 0x750;
    void *colour;

    set->f220C = image_table_find((int)g_ui + (int)record, 0x57);
    set->f2210 = image_table_find((int)g_ui + (int)record, 0x58);
    record = set->records;
    do {
        bar_init(record, 0x20, 1, g_records_widget_data_a, context);
        bar_set_height(record, 5);
        bar_set_max(record, 0x64);
        bar_set_value(record, 0);
        bar_set_fill_colors(record, 0x8049C1FF, 0x80001EFF);
        bar_set_other_colors(record, 0x50F0C070, 0x50F0C070);
        bar_set_back_color(record, 0x80000000);
        bar_set_unk_38(record, 1);
        record += 0x48;
    } while (record < end);
    record = set->f1D30;
    hud_init(set->f7A0, font_data, context);
    icon_init(record, g_records_widget_data_b, context);
    colour = widget_get_colors(record);
    *(float *)colour = 2155905152.0f;
    colour = icon_get_frame(record);
    *(float *)colour = 60008.0f;
    colour = icon_get_frame(record);
    *(int *)((char *)colour + 4) = 0;
    set->f798 = context;
    text_panel_init(set->f1D6C, context);
    text_panel_init(set->f1FBC, context);
}
