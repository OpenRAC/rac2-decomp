#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/vector.h"
#include "structs/ui_pal.h"
#include "game/text.h"
#include "game/particles.h"
#include "game/ui.h"

extern void prompt_bar_set_spacing_jp(void *, float);
extern void prompt_bar_init_jp(void *, void *, void *);
extern void prompt_bar_set_texts_jp(void *, int, int, int);
extern void prompt_bar_set_text_offsets_jp(void *, float, float, float, float, float, float);
extern int sound_screen_update_jp(void *, int);
extern int g_sound_screen_prompt_ids[2] __attribute__((sda));
extern char g_circle_menu_icon_data[];
extern void bar_set_max_jp(void *, int);

/* Sets up the audio menu: prompt bar, two volume meters and the first update. */
void sound_screen_init_jp(UiSoundScreen *object, UiPool *argument)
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
    object->position[1] = 195.0f;
    child = &object->prompts;
    widget = &object->first_bar;
    secondWidget = &object->second_bar;
    prompt_bar_init_jp(child, argument, g_sound_screen_prompt_ids);
    text = GetLocalizedString(TEXT_SOUND);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_jp(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.67f);
    table = g_circle_menu_icon_data;
    bar_init(widget, 150, 1, table, argument);
    bar_set_height(widget, 16);
    bar_set_max_jp(widget, 0x400);
    bar_set_value(widget, 0);
    bar_set_fill_colors(widget, 0x55F0C070, 0x55F0C070);
    bar_set_other_colors(widget, 0x60442D00, 0x60442D00);
    bar_set_back_color(widget, 0x20FFFFFF);
    bar_set_unk_38(widget, 0);
    bar_init(secondWidget, 150, 1, table, argument);
    bar_set_height(secondWidget, 16);
    bar_set_max_jp(secondWidget, 0x400);
    bar_set_value(secondWidget, 0);
    bar_set_fill_colors(secondWidget, 0x55F0C070, 0x55F0C070);
    bar_set_other_colors(secondWidget, 0x60442D00, 0x60442D00);
    bar_set_back_color(secondWidget, 0x20FFFFFF);
    bar_set_unk_38(secondWidget, 0);
    object->selected = 0;
    sound_screen_update_jp(object, 0);
}

extern int list_page_update_jp(void *, int);
extern int g_list_page_prompt_ids[2] __attribute__((sda));
extern void option_list_init_jp(void *, void *);
extern void menu_set_words_b8_bc_jp(void *, int, int);
extern void option_list_set_highlight_jp(void *, int);

/* Sets up the list page: prompt bar, the option list and the first update. */
void list_page_init_jp(UiListPage *object, UiPool *argument)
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
    object->position[1] = 195.0f;
    child = &object->prompts;
    widget = &object->list;
    prompt_bar_init_jp(child, argument, g_list_page_prompt_ids);
    text = GetLocalizedString(TEXT_LANGUAGE);
    second = GetLocalizedString(TEXT_SELECT);
    prompt_bar_set_texts_jp(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_set_text_offsets_jp(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_jp(child, 0.4f);
    object->selected = 0;
    option_list_init_jp(widget, argument);
    menu_set_words_b8_bc_jp(widget, -83, 32);
    option_list_set_highlight_jp(widget, 1);
    list_page_update_jp(object, 0);
}

extern int help_log_screen_update_jp(void *, int);
extern int g_simple_page_prompt_ids[2] __attribute__((sda));

/* Sets up the simple page: prompt bar with its text and the first update. */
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
