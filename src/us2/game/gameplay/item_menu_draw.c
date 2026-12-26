#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/hero.h"

extern void item_list_draw(void *a0);
extern void label_set_text(void *a0, int a1);

/* Draws the item menu: its frame, title, the item list, and the name of the selected item (USA v2.00 copy). */
void item_list_screen_draw_us2(UiItemListScreen *self)
{
    int slot;
    char *record;

    if (self->enabled != 0) {
        sprite_draw(&self->back);
        sprite_draw(&self->inner);
        sprite_draw(&self->frame);
        label_draw(&self->title_label);
        item_list_draw(&self->list);
        slot = item_list_get_selected(&self->list);
        record = (char *)&g_weapon_table[g_item_slot_to_record[slot]].is_weapon;
        label_set_text(&self->text_label, GetLocalizedString(*(int *)(record + 8)));
        label_draw(&self->text_label);
        label_draw(&self->hint);
    }
}
