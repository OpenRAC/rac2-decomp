#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/ui.h"
#include "structs/ui.h"

extern void prompt_bar_set_spacing_jp(void *, float);
extern void prompt_bar_init_jp(void *, void *, void *);
extern void prompt_bar_set_texts_jp(void *, int, int, int);
extern void prompt_bar_set_text_offsets_jp(void *, float, float, float, float, float, float);
extern int controls_screen_update_l00_jp(void *, int);

extern int g_prompt_bar_params_a[2] __attribute__((sda));

/* Builds the first on/off menu page: allocates its cell, sets up the prompt bar with three texts and offsets. */
void vibration_screen_construct_l00_2_jp(UiToggleScreen *object, UiPool *parent)
{
    int *holder;
    char *child;
    int text_a, text_b;
    *(void **)object = parent;
    if (parent) {
        holder = ui_use_cell(16, pool_alloc_cell(parent));
        *(int **)((u8 *)object + 0x2DC) = holder;
        holder[1] = 0;
        holder[2] = 0;
        holder[3] = 0;
        holder[0] = 0;
    }
    **(float **)((u8 *)object + 0x2DC) = 255.0f;
    (*(float **)((u8 *)object + 0x2DC))[1] = 195.0f;
    child = &object->prompts.position;
    prompt_bar_init_jp(child, parent, g_prompt_bar_params_a);
    text_a = GetLocalizedString(TEXT_CONTROLS);
    text_b = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(child, text_a, text_b, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.4f);
    *(int *)((u8 *)object + 0x2D8) = 0;
    controls_screen_update_l00_jp(object, 0);
}

extern int single_toggle_d_update_l00_jp(void *, int);

extern int g_prompt_bar_params_b[2] __attribute__((sda));

/* Builds the text_b on/off menu page, the same as the first with its own parameters. */
void menu_init_page_record_h_l00_jp(UiToggleScreen *object, UiPool *argument)
{
    int *allocation;
    char *child;
    int text, second;
    *(void **)object = argument;
    if (argument) {
        allocation = ui_use_cell(16, pool_alloc_cell(argument));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts.position;
    prompt_bar_init_jp(child, argument, g_prompt_bar_params_b);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.4f);
    object->selected = 0;
    single_toggle_d_update_l00_jp(object, 0);
}

extern int single_toggle_e_update_l00_jp(void *, int);

extern int g_prompt_bar_params_c_l00_jp[2] __attribute__((sda));

/* Builds the third on/off menu page, the same as the first with its own parameters. */
void menu_init_page_record_i_l00_jp(UiToggleScreen *object, UiPool *argument)
{
    int *allocation;
    char *child;
    int text, second;
    *(void **)object = argument;
    if (argument) {
        allocation = ui_use_cell(16, pool_alloc_cell(argument));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts.position;
    prompt_bar_init_jp(child, argument, g_prompt_bar_params_c_l00_jp);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.4f);
    object->selected = 0;
    single_toggle_e_update_l00_jp(object, 0);
}
