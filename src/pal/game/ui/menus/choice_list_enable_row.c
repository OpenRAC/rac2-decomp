#include "common.h"
#include "structs/ui_pal.h"
#include "game/text.h"

void choice_list_enable_row_pal(u8 *menu, s32 slot, s32 value) { menu += slot * 4; *(s32 *)(menu + 0x488) = value; }

/* stores the count in a field, then loops count times calling one helper on each successive 72-byte slot and passing the result to a second helper. */
/* Sets how many icons the menu shows and prepares each icon from a list. */
void choice_list_set_texts_pal(UiChoiceList *menu, int count, int *iconIds)
{
    int i;

    menu->count = count;
    for (i = 0; i < count; i++)
        label_set_alignment_l00(&menu->labels[i], GetLocalizedString(iconIds[i]));
}
