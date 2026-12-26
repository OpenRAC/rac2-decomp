#include "common.h"
#include "structs/ui.h"

extern void prompt_bar_set_spacing(void *, float);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts(void *, int, int, int);
extern void prompt_bar_set_text_offsets(void *, float, float, float, float, float, float);
extern int subtitles_screen_update(void *, int);
extern int g_subtitles_screen_prompt_ids[2] __attribute__((sda));
/* Sets up a menu page with a single on/off option. */
void subtitles_screen_init(UiToggleScreen *object, UiPool *argument)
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
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init(child, argument, g_subtitles_screen_prompt_ids);
    text = GetLocalizedString(0x2D99);
    second = GetLocalizedString(0x2D4E);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.3f);
    object->selected = 0;
    subtitles_screen_update(object, 0);
}
extern int controls_screen_update(void *, int);
extern int g_controls_screen_prompt_ids[2] __attribute__((sda));
/* Sets up a menu page with two on/off options. */
void controls_screen_init(UiToggleScreen *object, UiPool *argument)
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
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init(child, argument, g_controls_screen_prompt_ids);
    text = GetLocalizedString(0x2D61);
    second = GetLocalizedString(0x2D4E);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    object->selected = 0;
    controls_screen_update(object, 0);
}
extern int vibration_screen_update(void *, int);
extern int g_vibration_screen_prompt_ids[2] __attribute__((sda));
/* Sets up another menu page with a single on/off option. */
void vibration_screen_init(UiToggleScreen *object, UiPool *argument)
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
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init(child, argument, g_vibration_screen_prompt_ids);
    text = GetLocalizedString(0x2D61);
    second = GetLocalizedString(0x2D4E);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.3f);
    object->selected = 0;
    vibration_screen_update(object, 0);
}

extern int single_toggle_d_update(void *, int);
extern int g_single_toggle_d_prompt_ids[2] __attribute__((sda));
/* Sets up another menu page with a single on/off option. */
void single_toggle_d_init(UiToggleScreen *object, UiPool *argument)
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
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init(child, argument, g_single_toggle_d_prompt_ids);
    text = GetLocalizedString(0x2D61);
    second = GetLocalizedString(0x2D4E);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    object->selected = 0;
    single_toggle_d_update(object, 0);
}

extern int single_toggle_e_update(void *, int);
extern int g_single_toggle_e_prompt_ids[2] __attribute__((sda));
/* Sets up another menu page with a single on/off option. */
void single_toggle_e_init(UiToggleScreen *object, UiPool *argument)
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
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    prompt_bar_init(child, argument, g_single_toggle_e_prompt_ids);
    text = GetLocalizedString(0x2D61);
    second = GetLocalizedString(0x2D4E);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    object->selected = 0;
    single_toggle_e_update(object, 0);
}

extern int list_page_update(void *, int);
extern int g_list_page_prompt_ids[2] __attribute__((sda));
extern void option_list_init(void *, void *);
extern void option_list_set_row_places(void *, int, int);
extern void option_list_set_marks_selected(void *, int);
/* Sets up a menu page that shows a scrolling list. */
void list_page_init(UiListPage *object, UiPool *argument)
{
    int *allocation;
    UiPromptBar *child;
    UiOptionList *widget;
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
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    widget = &object->list;
    prompt_bar_init(child, argument, g_list_page_prompt_ids);
    text = GetLocalizedString(0x2DA0);
    second = GetLocalizedString(0x2D75);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.4f);
    object->selected = 0;
    option_list_init(widget, argument);
    option_list_set_row_places(widget, -83, 32);
    option_list_set_marks_selected(widget, 1);
    list_page_update(object, 0);
}

extern int sound_screen_update(void *, int);
extern int g_sound_screen_prompt_ids[2] __attribute__((sda));
extern char g_circle_menu_icon_data[];
extern void bar_init(void *, int, int, void *, void *);
extern void bar_set_height(void *, int);
extern void bar_set_max(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_fill_colors(void *, int, int);
extern void bar_set_other_colors(void *, int, int);
extern void bar_set_back_color(void *, int);
extern void bar_set_unk_38(void *, int);
/* Sets up the audio options menu with its two volume sliders and title box. */
void sound_screen_init(UiSoundScreen *object, UiPool *argument)
{
    int *allocation;
    UiPromptBar *child;
    UiBar *widget;
    UiBar *secondWidget;
    void *table;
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
    (object->position)[1] = 195.0f;
    child = &object->prompts;
    widget = &object->first_bar;
    secondWidget = &object->second_bar;
    prompt_bar_init(child, argument, g_sound_screen_prompt_ids);
    text = GetLocalizedString(0x2D97);
    second = GetLocalizedString(0x2D4E);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.67f);
    table = g_circle_menu_icon_data;
    bar_init(widget, 150, 1, table, argument);
    bar_set_height(widget, 16);
    bar_set_max(widget, 0x400);
    bar_set_value(widget, 0);
    bar_set_fill_colors(widget, 0x55F0C070, 0x55F0C070);
    bar_set_other_colors(widget, 0x60442D00, 0x60442D00);
    bar_set_back_color(widget, 0x20FFFFFF);
    bar_set_unk_38(widget, 0);
    bar_init(secondWidget, 150, 1, table, argument);
    bar_set_height(secondWidget, 16);
    bar_set_max(secondWidget, 0x400);
    bar_set_value(secondWidget, 0);
    bar_set_fill_colors(secondWidget, 0x55F0C070, 0x55F0C070);
    bar_set_other_colors(secondWidget, 0x60442D00, 0x60442D00);
    bar_set_back_color(secondWidget, 0x20FFFFFF);
    bar_set_unk_38(secondWidget, 0);
    object->selected = 0;
    sound_screen_update(object, 0);
}
