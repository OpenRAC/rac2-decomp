#include "common.h"
#include "structs/ui_pal.h"
#include "game/text.h"


void choice_list_enable_row_pal(u8 *a0, s32 a1, s32 a2) { a0 += a1 * 4; *(s32 *)(a0 + 0x488) = a2; }

extern void func_L00_0042C360_1(char *a, int b);

/* stores the count in a field, then loops count times calling one helper on each successive 72-byte slot and passing the result to a second helper. */
void choice_list_set_texts_pal(UiChoiceList *menu, int count, int *icon_ids)
{
    int i;

    menu->count = count;
    for (i = 0; i < count; i++)
        func_L00_0042C360_1(&menu->labels[i], GetLocalizedString(icon_ids[i]));
}
