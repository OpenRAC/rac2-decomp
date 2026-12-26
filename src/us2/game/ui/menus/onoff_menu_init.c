#include "common.h"
#include "structs/ui_us2.h"

extern void prompt_bar_set_spacing(void *, float);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts(void *, int, int, int);
extern void prompt_bar_set_text_offsets(void *, float, float, float, float, float, float);
extern int widescreen_screen_update(void *, int);
extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));

/* Sets up the on/off option menu: prompt bar, texts and first update. */
void widescreen_screen_init_us2(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init(child, argument, g_widescreen_screen_prompt_ids);
    text = GetLocalizedString(0x307A);
    second = GetLocalizedString(0x2BE4);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2BE5));
    prompt_bar_set_text_offsets(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing(child, 0.65f);
    object->selected = 0;
    widescreen_screen_update(object, 0);
}
