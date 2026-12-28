#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/audio.h"

extern void prompt_bar_init_kr(void *, void *, void *);
extern void prompt_bar_set_texts_kr(void *, int, int, int);
extern void prompt_bar_set_text_offsets_kr(void *, float, float, float, float, float, float);

extern void prompt_bar_set_spacing_kr(void *, float);

extern int vibration_screen_update_kr(void *, int);

extern int g_child_param_pair_b_kr[2] __attribute__((sda));

/* Sets up a one-option menu: prompt bar and texts. */
void vibration_screen_init_kr(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_kr(child, argument, g_child_param_pair_b_kr);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_kr(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_kr(child, 0.0f, -144.0f, 0.0f, 113.0f, 0.0f, 139.0f);
    prompt_bar_set_spacing_kr(child, 0.3f);
    object->selected = 0;
    vibration_screen_update_kr(object, 0);
}
