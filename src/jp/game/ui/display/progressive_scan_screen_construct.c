#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/camera.h"

extern char *label_construct(struct UiLabel *object);
extern void *prompt_bar_construct_jp(int);

/* Destroys the two-toggle menu's prompt bar and its two sub-objects. */
char *sound_screen_construct_jp(UiSoundScreen *object)
{
    prompt_bar_construct_jp(&object->prompts);
    bar_construct(&object->first_bar);
    bar_construct(&object->second_bar);
    return object;
}

extern int list_menu_get_selected_index_jp(int);

/* Returns the list page's record at the selected index. */
int list_page_get_selected_record_jp(UiListPage *owner)
{
    int result;
    result = list_menu_get_selected_index_jp(owner);
    return (int)owner->rows + result * 0x14;
}

/* Gives the list widget its records and remembers them. */
void list_page_set_records_jp(UiListPage *owner, float *records)
{
    extern void option_list_set_rows_jp(unsigned char *, float *);
    option_list_set_rows_jp(&owner->list, records);
    owner->rows = records;
}

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
char *planet_screen_construct_jp(UiPlanetScreen *object)
{
    prompt_bar_construct_jp(&object->prompts);
    icon_construct(&object->icon);
    label_construct(&object->back_hint);
    label_construct(&object->title);
    label_construct(&object->info);
    sprite_construct(&object->box);
    label_construct(object->counters);
    label_construct(&object->counters[1]);
    label_construct(&object->counters[2]);
    label_construct(&object->hint);
    label_construct(&object->value);
    label_construct(&object->name_label);
    return object;
}
