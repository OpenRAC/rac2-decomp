#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/text.h"

extern void prompt_bar_init_kr(struct UiPromptBar *object, struct UiPool *owner, void *list);
extern void prompt_bar_set_texts_kr(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b, void *text_c);
extern void prompt_bar_set_text_offsets_kr(struct UiPromptBar *bar, float text_aX, float text_aY, float text_bX,
    float text_bY, float text_cX, float text_cY);
extern void prompt_bar_set_spacing_kr(struct UiPromptBar *bar, float spacing);
extern int widescreen_screen_update_kr(struct UiToggleScreen *object, int mask);
extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the on/off option menu: prompt bar, texts and first update. */
void widescreen_screen_init_kr(UiToggleScreen *menu, UiPool *owner)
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
    prompt_bar_init_kr(prompt, owner, g_widescreen_screen_prompt_ids);
    textA = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    textB = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_kr(prompt, textA, textB, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_kr(prompt, 0.0f, -144.0f, 0.0f, 113.0f, 0.0f, 139.0f);
    prompt_bar_set_spacing_kr(prompt, 0.65f);
    menu->selected = 0;
    widescreen_screen_update_kr(menu, 0);
}
