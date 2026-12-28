#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/text.h"

extern void prompt_bar_set_texts_enabled_jp(void *bar, int enabled);

/* Passes a value on to the pop-up's inner box. */
void popup_set_box_value_jp(UiPopup *popup, int value)
{
    prompt_bar_set_texts_enabled_jp(&popup->prompts, value);
}
