#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/ui.h"

extern void prompt_bar_set_spacing_pal(void *, float);
extern void prompt_bar_init_pal(void *, void *, void *);
extern void prompt_bar_set_texts_pal(void *, int, int, int);
extern void prompt_bar_set_text_offsets_pal(void *, float, float, float, float, float, float);
extern int widescreen_screen_update_pal(void *, int);
extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the on/off option page (PAL): its button prompt bar, three labels, spacing and position. */
void widescreen_screen_init_pal(UiToggleScreen *menu, UiPool *owner)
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
    prompt_bar_init_pal(prompt, owner, g_widescreen_screen_prompt_ids);
    textA = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    textB = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(prompt, textA, textB, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(prompt, 0.65f);
    menu->selected = 0;
    widescreen_screen_update_pal(menu, 0);
}

extern int camera_screen_update_pal(void *, int);

extern int g_child_params_a[2] __attribute__((sda));

/* Sets up an option page with its own on/off prompt: its button prompt bar, three labels, spacing and position. */
void camera_screen_init_pal(UiToggleScreen *self, UiPool *owner)
{
    int *allocation;
    UiPromptBar *prompt;
    int first_text, second_text;
    self->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *self->position = 255.0f;
    self->position[1] = 195.0f;
    prompt = &self->prompts;
    prompt_bar_init_pal(prompt, owner, g_child_params_a);
    first_text = GetLocalizedString(TEXT_CAMERA);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(prompt, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(prompt, 0.65f);
    self->selected = 0;
    camera_screen_update_pal(self, 0);
}


extern int helpdesk_screen_update_pal(void *, int);

extern int g_child_params_b[2] __attribute__((sda));

/* Sets up a two-toggle option page: its button prompt bar, three labels, spacing and position. */
void helpdesk_screen_init_pal(UiToggleScreen *self, UiPool *owner)
{
    int *allocation;
    UiPromptBar *prompt;
    int first_text, second_text;
    self->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        self->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *self->position = 255.0f;
    self->position[1] = 195.0f;
    prompt = &self->prompts;
    prompt_bar_init_pal(prompt, owner, g_child_params_b);
    first_text = GetLocalizedString(TEXT_HELPDESK);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(prompt, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(prompt, 0.2f);
    self->selected = 0;
    helpdesk_screen_update_pal(self, 0);
}


extern int subtitles_screen_update_pal(void *, int);

extern int g_child_params_c[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void subtitles_screen_init_pal(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_pal(child, argument, g_child_params_c);
    text = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.3f);
    object->selected = 0;
    subtitles_screen_update_pal(object, 0);
}


extern int controls_screen_update_pal(void *, int);

extern int g_child_params_d[2] __attribute__((sda));

/* Sets up a two-toggle option page: its button prompt bar, three labels, spacing and position. */
void controls_screen_init_pal(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_pal(child, argument, g_child_params_d);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.4f);
    object->selected = 0;
    controls_screen_update_pal(object, 0);
}


extern int vibration_screen_update_pal(void *, int);

extern int g_child_params_e[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void vibration_screen_init_pal(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_pal(child, argument, g_child_params_e);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.3f);
    object->selected = 0;
    vibration_screen_update_pal(object, 0);
}


extern int single_toggle_d_update_pal(void *, int);

extern int g_child_params_f[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void single_toggle_d_init_pal(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_pal(child, argument, g_child_params_f);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.4f);
    object->selected = 0;
    single_toggle_d_update_pal(object, 0);
}


extern int single_toggle_e_update_pal(void *, int);

extern int g_child_params_g[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void single_toggle_e_init_pal(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_pal(child, argument, g_child_params_g);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.4f);
    object->selected = 0;
    single_toggle_e_update_pal(object, 0);
}
