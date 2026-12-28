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
extern int list_page_update_jp(void *, int);
extern int g_list_page_prompt_ids[2] __attribute__((sda));
extern void option_list_init_jp(void *, void *);
extern void menu_set_words_b8_bc_jp(void *, int, int);
extern void option_list_set_highlight_jp(void *, int);

/* Sets up a list page: prompt bar, texts and list widget. */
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
