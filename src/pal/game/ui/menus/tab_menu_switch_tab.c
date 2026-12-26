#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_00343690, the PAL copy of func_00341610: the same C, where the second
   record's 1.0f and 8 become 0.0f and 7, the child object moves to 0x238, the records
   to 0x310 and the stored index to 0x31C, and the three ids passed to func_00288FB8 differ. */
extern int g_tab_screen_tab_values __attribute__((sda));
extern char g_tab_screen_records[];
extern void option_list_set_selected_pal(void *, int);
extern void option_list_set_rows_pal(unsigned char *, float *);
extern char *GetLocalizedString(int);
extern void label_set_text(void *, unsigned int);
extern void sprite_set_frame(void *, float);

void tab_screen_switch_tab_pal(UiTabScreen *self, int idx)
{
    float *records;
    float scale;
    UiOptionList *child;
    if ((unsigned int)idx > 2) return;
    self->tab_icon = ((int *)&g_tab_screen_tab_values)[idx];
    *(int *)&self->tab_icons = (int)(g_tab_screen_records + idx * 0x20);
    self->icon_count = (idx == 0) ? 7 : ((idx == 1) ? 7 : 6);
    if (idx == 2) scale = 2.0f;
    else scale = 0.0f;
    child = &self->list;
    {
        int *p = (int *)((char *)self + idx * 4);
        option_list_set_selected_pal(child, p[0x6E]);
    }
    records = (idx == 0) ? (float *)self->tab_rows[0] : ((idx == 1) ? (float *)self->tab_rows[1] : (float *)self->tab_rows[2]);
    option_list_set_rows_pal(child, records);
    label_set_text(&self->title, GetLocalizedString((idx == 0) ? 0xb66 : ((idx == 1) ? 0xb67 : 0x1110)));
    sprite_set_frame(&self->back, scale);
    sprite_set_frame(&self->frame, scale);
    sprite_set_frame(&self->border, scale);
    self->tab = idx;
}
