#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/text.h"

extern int g_prompt_bar_params_b[2] __attribute__((sda));
extern int g_prompt_bar_params_c[2] __attribute__((sda));

/* Builds the labelled sub-view on the object: allocation record, two size floats, then the
   three localized strings, the box and the scale, finally the next layer down. */
void single_toggle_d_init_l00(char *object, UiPool *argument)
{
    int *allocation;
    char *child;
    int text, second;
    *(void **)object = argument;
    if (argument) {
        allocation = ui_use_cell(16, pool_alloc_cell(argument));
        *(int **)(object + 0x2AC) = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    **(float **)(object + 0x2AC) = 255.0f;
    (*(float **)(object + 0x2AC))[1] = 195.0f;
    child = object + 8;
    prompt_bar_init(child, argument, g_prompt_bar_params_b);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    *(int *)(object + 0x2A8) = 0;
    single_toggle_d_update_l00(object, 0);
}

/* Same construction as single_toggle_d_init_l00 with its own label table and lower layer. */
/* Builds a second menu page the same way as the first one. */
void single_toggle_e_init_l00(char *object, UiPool *argument)
{
    int *allocation;
    char *child;
    int text, second;
    *(void **)object = argument;
    if (argument) {
        allocation = ui_use_cell(16, pool_alloc_cell(argument));
        *(int **)(object + 0x2AC) = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    **(float **)(object + 0x2AC) = 255.0f;
    (*(float **)(object + 0x2AC))[1] = 195.0f;
    child = object + 8;
    prompt_bar_init(child, argument, g_prompt_bar_params_c);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    *(int *)(object + 0x2A8) = 0;
    single_toggle_e_update_l00(object, 0);
}
