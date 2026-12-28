#include "common.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/ui.h"

extern void menu_set_word_60_jp(struct UiOptionList *menu, s32 index);
extern void option_list_set_rows_jp(void *menu, void *entries);

extern int g_tab_screen_tab_values __attribute__((sda));
extern char g_tab_screen_records[];

/* Switches a tab menu to the given tab: loads its records, title and look. */
void tab_screen_switch_tab_jp(UiTabScreen *self, int idx)
{
    float *records;
    float scale;
    UiOptionList *child;
    if ((unsigned int)idx > 2) return;
    self->tab_icon = ((int *)&g_tab_screen_tab_values)[idx];
    *(int *)&self->tab_icons = (int)(g_tab_screen_records + idx * 0x20);
    self->icon_count = (idx == 0) ? 7 : ((idx == 1) ? 8 : 6);
    if (idx != 0) {
        if (idx == 2) scale = 2.0f;
        else scale = 1.0f;
    } else {
        scale = 0.0f;
    }
    child = &self->list;
    {
        int *p = (int *)((char *)self + idx * 4);
        menu_set_word_60_jp(child, p[0x6E]);
    }
    records = (idx == 0) ? (float *)self->tab_rows[0] : ((idx == 1) ? (float *)self->tab_rows[1] : (float *)self->tab_rows[2]);
    option_list_set_rows_jp(child, records);
    label_set_text(&self->title, GetLocalizedString((idx == 0) ? 0xB66 : ((idx == 1) ? 0xB67 : 0x1110)));
    sprite_set_frame(&self->back, scale);
    sprite_set_frame(&self->frame, scale);
    sprite_set_frame(&self->border, scale);
    self->tab = idx;
}
