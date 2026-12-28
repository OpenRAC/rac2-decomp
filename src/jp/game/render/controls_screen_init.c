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

extern void prompt_bar_set_spacing_jp(void *, float);

extern int controls_screen_update_jp(void *, int);

extern int g_child_param_pair_a_jp[2] __attribute__((sda));

/* Sets up a two-option menu: prompt bar and texts. */
void controls_screen_init_jp(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_jp(child, argument, g_child_param_pair_a_jp);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.4f);
    object->selected = 0;
    controls_screen_update_jp(object, 0);
}
