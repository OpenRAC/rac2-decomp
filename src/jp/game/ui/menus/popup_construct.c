#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/moby.h"

extern void prompt_bar_set_texts_jp(void *, void *, void *, void *);
extern void prompt_bar_set_spacing_jp(void *, float);

/* looks up three objects by numeric id, runs a four-argument routine and a (pointer,float) routine on a sub-object at self+8, then stores 1 at self+764 */
void popup_init_texts_shown_jp(UiPopup *popup)
{
    void *firstText;
    void *secondText;
    void *thirdText;
    UiPromptBar *box = &popup->prompts;

    firstText = GetLocalizedString(TEXT_LOAD_GAME);
    secondText = GetLocalizedString(TEXT_SELECT_FILE);
    thirdText = GetLocalizedString(TEXT_EXIT);

    prompt_bar_set_texts_jp(box, firstText, secondText, thirdText);
    prompt_bar_set_spacing_jp(box, 0.0f);

    popup->unk_2FC = 1;
}
