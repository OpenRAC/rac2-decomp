#include "common.h"
#include "structs/ui.h"

extern void prompt_bar_draw(char *);
extern void option_list_set_marked_row(char *, int);
extern void option_list_draw_rows(char *);
extern unsigned char g_language;
extern int g_list_page_field_table[2] __attribute__((sda));

/* Draws the list menu page and its list. */
void list_page_draw(UiListPage *object)
{
    UiOptionList *p;
    prompt_bar_draw(&object->prompts);
    p = &object->list;
    option_list_set_marked_row(p, g_list_page_field_table[g_language]);
    option_list_draw_rows(p);
}

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts(void *, int, int, int);
extern void prompt_bar_set_text_offsets(void *, float, float, float, float, float, float);
extern int help_log_screen_update(void *, int);
extern int g_simple_page_prompt_ids[2] __attribute__((sda));
/* Sets up a simple menu page with a title. */
void help_log_screen_init(UiHelpLogScreen *object, UiPool *argument)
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
    (object->position)[1] = 208.0f;
    child = &object->prompts;
    prompt_bar_init(child, argument, g_simple_page_prompt_ids);
    text = GetLocalizedString(0x2E21);
    prompt_bar_set_texts(child, text, 0, GetLocalizedString(0x2D4F));
    prompt_bar_set_text_offsets(child, -128.0f, -183.0f, 112.0f, 110.0f, 102.0f, 110.0f);
    help_log_screen_update(object, 0);
}
