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
extern int subtitles_screen_update_kr(void *, int);
extern int g_subtitles_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the single toggle option menu: prompt bar and texts. */
void subtitles_screen_init_kr(UiToggleScreen *object, UiPool *argument)
{
    int *allocation;
    UiPromptBar *child;
    int text, second;
    object->pool = argument;
    if (argument) {
        allocation = ui_use_cell(16, pool_alloc_cell(argument));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    object->position[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_kr(child, argument, g_subtitles_screen_prompt_ids);
    text = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_kr(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_kr(child, 0.0f, -144.0f, 0.0f, 113.0f, 0.0f, 139.0f);
    prompt_bar_set_spacing_kr(child, 0.3f);
    object->selected = 0;
    subtitles_screen_update_kr(object, 0);
}
