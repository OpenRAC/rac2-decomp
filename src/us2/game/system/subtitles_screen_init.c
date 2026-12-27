#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/text.h"

extern int subtitles_screen_update(void *, int);
extern int g_subtitles_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the single toggle option menu: prompt bar and texts. */
void subtitles_screen_init_us2(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init(child, argument, g_subtitles_screen_prompt_ids);
    text = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.3f);
    object->selected = 0;
    subtitles_screen_update(object, 0);
}
