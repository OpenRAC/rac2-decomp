#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/text.h"

extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the on/off option menu: prompt bar, texts and first update. */
void widescreen_screen_init_us2(UiToggleScreen *menu, UiPool *owner)
{
    int *allocation;
    UiPromptBar *prompt;
    int textA, textB;
    menu->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        menu->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *menu->position = 255.0f;
    menu->position[1] = 195.0f;
    prompt = &menu->prompts;
    prompt_bar_init(prompt, owner, g_widescreen_screen_prompt_ids);
    textA = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    textB = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts(prompt, textA, textB, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(prompt, 0.65f);
    menu->selected = 0;
    widescreen_screen_update(menu, 0);
}
