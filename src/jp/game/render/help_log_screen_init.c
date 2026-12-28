#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/audio.h"

extern void prompt_bar_init_jp(void *, void *, void *);
extern void prompt_bar_set_texts_jp(void *, int, int, int);
extern void prompt_bar_set_text_offsets_jp(void *, float, float, float, float, float, float);
extern int help_log_screen_update_jp(void *, int);
extern int g_simple_page_prompt_ids[2] __attribute__((sda));

/* Sets up a simple page: prompt bar and texts. */
void help_log_screen_init_jp(UiHelpLogScreen *object, UiPool *argument)
{
    int *allocation;
    UiPromptBar *child;
    int text;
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
    object->position[1] = 208.0f;
    child = &object->prompts;
    prompt_bar_init_jp(child, argument, g_simple_page_prompt_ids);
    text = GetLocalizedString(TEXT_HELP_LOG);
    prompt_bar_set_texts_jp(child, text, 0, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, -128.0f, -183.0f, 112.0f, 110.0f, 102.0f, 110.0f);
    help_log_screen_update_jp(object, 0);
}
