#include "common.h"
#include "structs/ui_pal.h"
#include "structs/weapon_row.h"

extern void sprite_draw(void *a0);
extern void label_draw(void *a0);
extern void item_list_draw(void *a0);
extern int item_list_get_selected(void *a0);
extern char *GetLocalizedString(int);
extern void label_set_text(void *a0, int a1);
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table[];

/* Draws the item menu's parts, list and the name of the selected item when the menu is shown (PAL). */
void item_list_screen_draw_pal(UiItemListScreen *self)
{
    int selected_id;
    char *rec;

    if (self->enabled != 0) {
        sprite_draw(&self->back);
        sprite_draw(&self->inner);
        sprite_draw(&self->frame);
        label_draw(&self->title_label);
        item_list_draw(&self->list);
        selected_id = item_list_get_selected(&self->list);
        rec = (char *)&g_weapon_table[g_item_slot_to_record[selected_id]].is_weapon;
        label_set_text(&self->text_label, GetLocalizedString(*(int *)(rec + 8)));
        label_draw(&self->text_label);
        label_draw(&self->hint);
    }
}
