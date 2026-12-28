#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/text.h"

extern char *label_construct(u8 *);
extern unsigned long item_list_construct(u8 *);

/* initialises eight in-place sub-records of one object by four routines, then returns the object pointer */
u8 *item_list_screen_construct_jp(UiItemListScreen *menu) {
    sprite_construct(&menu->back);
    sprite_construct(&menu->inner);
    sprite_construct(&menu->frame);
    icon_construct(&menu->icon);
    label_construct(&menu->title_label);
    label_construct(&menu->text_label);
    label_construct(&menu->hint);
    item_list_construct(&menu->list);
    return menu;
}

extern void item_list_screen_set_title_mode_jp(UiItemListScreen *, unsigned int);

/* Sets the menu's title mode (0 to 3) and clears its flag at +0x1A0. */
void item_list_screen_set_title_mode_jp(UiItemListScreen *menu, u32 mode) {
    if (mode < 4) menu->title_mode = mode;
    menu->unk_1A0 = 0;
}
