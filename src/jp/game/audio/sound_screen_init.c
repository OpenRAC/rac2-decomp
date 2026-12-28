#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/audio.h"

extern void prompt_bar_init_jp(struct UiPromptBar *object, struct UiPool *owner, void *list);
extern void prompt_bar_set_texts_jp(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b, void *text_c);
extern void prompt_bar_set_text_offsets_jp(struct UiPromptBar *bar, float text_aX, float text_aY, float text_bX,
    float text_bY, float text_cX, float text_cY);
extern void prompt_bar_set_spacing_jp(struct UiPromptBar *bar, float spacing);
extern int sound_screen_update_jp(struct UiSoundScreen *object, int flags);
extern int g_sound_screen_prompt_ids[2] __attribute__((sda));
extern char g_circle_menu_icon_data[];

/* Sets up the audio menu: prompt bar, texts and the two volume meters. */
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
    sound_screen_update_jp(object, 0);
}
