#include "common.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/ui.h"

/* The Korean copy of tab_screen_switch_tab. */
extern int g_tab_screen_tab_values __attribute__((sda));
extern char g_tab_screen_records[];
extern void menu_set_word_60_kr(void *, int);
extern void option_list_set_rows_kr(unsigned char *, float *);

void tab_screen_switch_tab_kr(UiTabScreen *self, int idx)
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
        menu_set_word_60_kr(child, p[0x6E]);
    }
    records = (idx == 0) ? (float *)self->tab_rows[0] : ((idx == 1) ? (float *)self->tab_rows[1] : (float *)self->tab_rows[2]);
    option_list_set_rows_kr(child, records);
    label_set_text(&self->title, GetLocalizedString((idx == 0) ? 0x2BEB : ((idx == 1) ? 0x2BEC : 0x3094)));
    sprite_set_frame(&self->back, scale);
    sprite_set_frame(&self->frame, scale);
    sprite_set_frame(&self->border, scale);
    self->tab = idx;
}
