#include "common.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/text.h"


/* Turns on the pop-up's flag at offset 0x300. */
void popup_set_flag_on(UiPopup *popup) {s32 flagValue=1;popup->flag=flagValue;}

/* Passes a value on to the pop-up's inner box. */
void popup_set_box_value(UiPopup *popup, int value)
{
    prompt_bar_set_texts_enabled(&popup->prompts, value);
}

/* Measured target: byte-identical across all 27 levels. */
/* Sets which row the pop-up is on. */
void popup_set_row(UiPopup *popup, s32 row) { popup->row = row; }

/* Calls a one-argument helper three times with three fixed small integers, passes the three results and a pointer plus 8 to a four-argument helper, calls a two-argument helper with the same address and 0.0f, then clears the word at offset 764. */
/* Sets the pop-up's three texts and resets its scale, then clears its flag. */
void popup_init_texts_hidden(UiPopup *popup)
{
    int first = GetLocalizedString(11678);
    int second = GetLocalizedString(11676);

    prompt_bar_set_texts(&popup->prompts, first, second, GetLocalizedString(11599));
    prompt_bar_set_spacing(&popup->prompts, 0.0f);
    popup->unk_2FC = 0;
}

/* looks up three objects by numeric id, runs a four-argument routine and a (pointer,float) routine on a sub-object at self+8, then stores 1 at self+764 */
/* Sets the pop-up's three texts and resets its scale, then sets its flag. */
void popup_init_texts_shown(UiPopup *popup)
{
    void *firstText;
    void *secondText;
    void *thirdText;
    UiPromptBar *box = &popup->prompts;

    firstText = GetLocalizedString(11677);
    secondText = GetLocalizedString(11676);
    thirdText = GetLocalizedString(11599);

    prompt_bar_set_texts(box, firstText, secondText, thirdText);
    prompt_bar_set_spacing(box, 0.0f);

    popup->unk_2FC = 1;
}
