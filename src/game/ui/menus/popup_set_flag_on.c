#include "common.h"
#include "enums/text_id.h"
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

/* Sets which row the pop-up is on. */
void popup_set_row(UiPopup *popup, s32 row) { popup->row = row; }

/* Sets the pop-up's three texts and resets its scale, then clears its flag. */
void popup_init_texts_hidden(UiPopup *popup)
{
    int first = GetLocalizedString(TEXT_SAVE_GAME);
    int second = GetLocalizedString(TEXT_SELECT_FILE);

    prompt_bar_set_texts(&popup->prompts, first, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_spacing(&popup->prompts, 0.0f);
    popup->unk_2FC = 0;
}

/* Sets the pop-up's three texts and resets its scale, then sets its flag. */
void popup_init_texts_shown(UiPopup *popup)
{
    void *firstText;
    void *secondText;
    void *thirdText;
    UiPromptBar *box = &popup->prompts;

    firstText = GetLocalizedString(TEXT_LOAD_GAME);
    secondText = GetLocalizedString(TEXT_SELECT_FILE);
    thirdText = GetLocalizedString(TEXT_EXIT);

    prompt_bar_set_texts(box, firstText, secondText, thirdText);
    prompt_bar_set_spacing(box, 0.0f);

    popup->unk_2FC = 1;
}
