#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/ui.h"

extern void prompt_bar_set_spacing_jp(void *, float);
extern void prompt_bar_init_jp(void *, void *, void *);
extern void prompt_bar_set_texts_jp(void *, int, int, int);
extern void prompt_bar_set_text_offsets_jp(void *, float, float, float, float, float, float);
extern int widescreen_screen_update_jp(void *, int);
extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the on/off option page: its button prompt bar, three labels, spacing and position. */
void widescreen_screen_init_jp(UiToggleScreen *menu, UiPool *owner)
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
    prompt_bar_init_jp(prompt, owner, g_widescreen_screen_prompt_ids);
    textA = GetLocalizedString(TEXT_16_9_WIDESCREEN);
    textB = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(prompt, textA, textB, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(prompt, 0.65f);
    menu->selected = 0;
    widescreen_screen_update_jp(menu, 0);
}

extern int camera_screen_update_jp(void *, int);

extern int g_camera_screen_prompt_ids_jp[2] __attribute__((sda));

/* Sets up an option page with its own on/off prompt: its button prompt bar, three labels, spacing and position. */
void camera_screen_init_jp(UiToggleScreen *self, UiPool *owner)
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
    prompt_bar_init_jp(prompt, owner, g_camera_screen_prompt_ids_jp);
    first_text = GetLocalizedString(TEXT_CAMERA);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(prompt, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(prompt, 0.65f);
    self->selected = 0;
    camera_screen_update_jp(self, 0);
}

extern int helpdesk_screen_update_jp(void *, int);

extern int g_helpdesk_screen_prompt_ids_jp[2] __attribute__((sda));

/* Sets up a two-toggle option page: its button prompt bar, three labels, spacing and position. */
void helpdesk_screen_init_jp(UiToggleScreen *self, UiPool *owner)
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
    prompt_bar_init_jp(prompt, owner, g_helpdesk_screen_prompt_ids_jp);
    first_text = GetLocalizedString(TEXT_HELPDESK);
    second_text = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(prompt, first_text, second_text, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(prompt, 0.2f);
    self->selected = 0;
    helpdesk_screen_update_jp(self, 0);
}

extern int subtitles_screen_update_jp(void *, int);

extern int g_subtitles_screen_prompt_ids_jp[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void subtitles_screen_init_jp(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_jp(child, argument, g_subtitles_screen_prompt_ids_jp);
    text = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.3f);
    object->selected = 0;
    subtitles_screen_update_jp(object, 0);
}

extern int vibration_screen_update_jp(void *, int);

extern int g_vibration_screen_prompt_ids_jp[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void vibration_screen_init_jp(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_jp(child, argument, g_vibration_screen_prompt_ids_jp);
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.3f);
    object->selected = 0;
    vibration_screen_update_jp(object, 0);
}
