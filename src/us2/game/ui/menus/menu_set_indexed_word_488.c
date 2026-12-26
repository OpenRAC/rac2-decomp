#include "common.h"
#include "structs/ui_us2.h"


/* lot6 -- measured bodies with sizes recorded in the catalogue. */
void menu_set_indexed_word_488_us2(u8 *a0, s32 a1, s32 a2) { a0 += a1 * 4; *(s32 *)(a0 + 0x488) = a2; }


extern char *GetLocalizedString(int a);
extern void label_set_text(char *a, int b);

/* stores the count in a field, then loops count times calling one helper on each successive 72-byte slot and passing the result to a second helper. */
/* Sets the page's label count and fills each label with the localized string for its text id. */
void menu_page_set_labels_us2(UiChoiceList *page, int count, int *text_ids)
{
    int i;

    page->count = count;
    for (i = 0; i < count; i++)
        label_set_text(&page->labels[i], GetLocalizedString(text_ids[i]));
}
