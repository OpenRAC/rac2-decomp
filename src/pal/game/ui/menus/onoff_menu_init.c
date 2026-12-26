#include "common.h"
#include "structs/ui_pal.h"

extern void prompt_bar_set_spacing_pal(void *, float);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_pal(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts_pal(void *, int, int, int);
extern void prompt_bar_set_text_offsets_pal(void *, float, float, float, float, float, float);
extern int widescreen_screen_update_pal(void *, int);
extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the on/off option page (PAL): its button prompt bar, three labels, spacing and position. */
void widescreen_screen_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_widescreen_screen_prompt_ids);
    first_text = GetLocalizedString(0x10FC);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.65f);
    object->selected = 0;
    widescreen_screen_update_pal(object, 0);
}

extern int camera_screen_update_pal(void *, int);

extern int g_child_params_a[2] __attribute__((sda));

/* Sets up an option page with its own on/off prompt: its button prompt bar, three labels, spacing and position. */
void camera_screen_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_child_params_a);
    first_text = GetLocalizedString(0xBA9);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.65f);
    object->selected = 0;
    camera_screen_update_pal(object, 0);
}



extern int helpdesk_screen_update_pal(void *, int);

extern int g_child_params_b[2] __attribute__((sda));

/* Sets up a two-toggle option page: its button prompt bar, three labels, spacing and position. */
void helpdesk_screen_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_child_params_b);
    first_text = GetLocalizedString(0xBA4);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.2f);
    object->selected = 0;
    helpdesk_screen_update_pal(object, 0);
}



extern int subtitles_screen_update_pal(void *, int);

extern int g_child_params_c[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void subtitles_screen_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_child_params_c);
    first_text = GetLocalizedString(0xBAA);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.3f);
    object->selected = 0;
    subtitles_screen_update_pal(object, 0);
}



extern int controls_screen_update_pal(void *, int);

extern int g_child_params_d[2] __attribute__((sda));

/* Sets up a two-toggle option page: its button prompt bar, three labels, spacing and position. */
void controls_screen_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_child_params_d);
    first_text = GetLocalizedString(0xB72);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.4f);
    object->selected = 0;
    controls_screen_update_pal(object, 0);
}



extern int vibration_screen_update_pal(void *, int);

extern int g_child_params_e[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void vibration_screen_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_child_params_e);
    first_text = GetLocalizedString(0xB72);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.3f);
    object->selected = 0;
    vibration_screen_update_pal(object, 0);
}



extern int single_toggle_d_update_pal(void *, int);

extern int g_child_params_f[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void single_toggle_d_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_child_params_f);
    first_text = GetLocalizedString(0xB72);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.4f);
    object->selected = 0;
    single_toggle_d_update_pal(object, 0);
}



extern int single_toggle_e_update_pal(void *, int);

extern int g_child_params_g[2] __attribute__((sda));

/* Sets up a single-toggle option page: its button prompt bar, three labels, spacing and position. */
void single_toggle_e_init_pal(UiToggleScreen *object, UiPool *owner)
{
    int *allocation;
    UiPromptBar *child;
    int first_text, second_text;
    object->pool = owner;
    if (owner) {
        allocation = ui_use_cell(16, pool_alloc_cell(owner));
        object->position = allocation;
        allocation[1] = 0;
        allocation[2] = 0;
        allocation[3] = 0;
        allocation[0] = 0;
    }
    *object->position = 255.0f;
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init_pal(child, owner, g_child_params_g);
    first_text = GetLocalizedString(0xB72);
    second_text = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, first_text, second_text, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.4f);
    object->selected = 0;
    single_toggle_e_update_pal(object, 0);
}


