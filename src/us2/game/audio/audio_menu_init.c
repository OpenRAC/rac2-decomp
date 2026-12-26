#include "common.h"
#include "structs/ui_us2.h"

extern void prompt_bar_set_spacing(void *, float);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts(void *, int, int, int);
extern void prompt_bar_set_text_offsets(void *, float, float, float, float, float, float);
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

/* Sets up the audio menu: prompt bar, texts and the two volume meters. */
void sound_screen_init_us2(UiSoundScreen *object, UiPool *argument)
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
    text = GetLocalizedString(0x2C2D);
    second = GetLocalizedString(0x2BE4);
    prompt_bar_set_texts(child, text, second, GetLocalizedString(0x2BE5));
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
