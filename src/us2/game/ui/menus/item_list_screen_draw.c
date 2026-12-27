#include "common.h"
#include "structs/ui_us2.h"
#include "structs/weapon_row.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/ui.h"


/* Draws the item menu: its frame, title, the item list, and the name of the selected item (USA v2.00 copy). */
void item_list_screen_draw_us2(UiItemListScreen *self)
{
    int itemId;
    char *itemRecord;

    if (self->enabled != 0) {
        sprite_draw(&self->back);
        sprite_draw(&self->inner);
        sprite_draw(&self->frame);
        label_draw(&self->title_label);
        item_list_draw(&self->list);
        itemId = item_list_get_selected(&self->list);
        itemRecord = (char *)&g_weapon_table[g_item_slot_to_record[itemId]].is_weapon;
        label_set_text(&self->text_label, GetLocalizedString(*(int *)(itemRecord + 8)));
        label_draw(&self->text_label);
        label_draw(&self->hint);
    }
}
