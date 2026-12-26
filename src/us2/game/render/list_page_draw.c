#include "common.h"
#include "structs/ui_us2.h"

extern void prompt_bar_draw_us2(char *);
extern void menu_set_word_cc_us2(char *, int);
extern void option_list_draw_rows_us2(char *);
extern unsigned char g_language;
extern int g_list_page_field_table[2] __attribute__((sda));

/* Draws a list page: its prompt bar and the language dependent list widget. */
void list_page_draw_us2(UiListPage *object)
{
    UiOptionList *widget;
    prompt_bar_draw_us2(&object->prompts);
    widget = &object->list;
    menu_set_word_cc_us2(widget, g_list_page_field_table[g_language]);
    option_list_draw_rows_us2(widget);
}

extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_us2(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts_us2(void *, int, int, int);
extern void prompt_bar_set_text_offsets_us2(void *, float, float, float, float, float, float);
extern int help_log_screen_update_us2(void *, int);
extern int g_simple_page_prompt_ids[2] __attribute__((sda));

/* Sets up a simple page: prompt bar and texts. */
void help_log_screen_init_us2(UiHelpLogScreen *object, UiPool *argument)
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
    prompt_bar_init_us2(child, argument, g_simple_page_prompt_ids);
    text = GetLocalizedString(0x2CB7);
    prompt_bar_set_texts_us2(child, text, 0, GetLocalizedString(0x2BE5));
    prompt_bar_set_text_offsets_us2(child, -128.0f, -183.0f, 112.0f, 110.0f, 102.0f, 110.0f);
    help_log_screen_update_us2(object, 0);
}

extern void prompt_bar_set_spacing_us2(void *, float);
extern int list_page_update_us2(void *, int);
extern int g_list_page_prompt_ids[2] __attribute__((sda));
extern void option_list_init_us2(void *, void *);
extern void menu_set_words_b8_bc_us2(void *, int, int);
extern void option_list_set_highlight_us2(void *, int);

/* Sets up a list page: prompt bar, texts and list widget. */
void list_page_init_us2(UiListPage *object, UiPool *argument)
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
    prompt_bar_init_us2(child, argument, g_list_page_prompt_ids);
    text = GetLocalizedString(0x2C36);
    second = GetLocalizedString(0x2C0B);
    prompt_bar_set_texts_us2(child, text, second, GetLocalizedString(0x2BE5));
    prompt_bar_set_text_offsets_us2(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(child, 0.4f);
    object->selected = 0;
    option_list_init_us2(widget, argument);
    menu_set_words_b8_bc_us2(widget, -83, 32);
    option_list_set_highlight_us2(widget, 1);
    list_page_update_us2(object, 0);
}

extern int controls_screen_update_us2(void *, int);
extern int g_widescreen_screen_prompt_ids[2] __attribute__((sda));

extern int g_child_param_pair_a[2] __attribute__((sda));

/* Sets up a two-option menu: prompt bar and texts. */
void controls_screen_init_us2(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_us2(child, argument, g_child_param_pair_a);
    text = GetLocalizedString(0x2BF7);
    second = GetLocalizedString(0x2BE4);
    prompt_bar_set_texts_us2(child, text, second, GetLocalizedString(0x2BE5));
    prompt_bar_set_text_offsets_us2(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(child, 0.4f);
    object->selected = 0;
    controls_screen_update_us2(object, 0);
}



extern int vibration_screen_update_us2(void *, int);

extern int g_child_param_pair_b[2] __attribute__((sda));

/* Sets up a one-option menu: prompt bar and texts. */
void vibration_screen_init_us2(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_us2(child, argument, g_child_param_pair_b);
    text = GetLocalizedString(0x2BF7);
    second = GetLocalizedString(0x2BE4);
    prompt_bar_set_texts_us2(child, text, second, GetLocalizedString(0x2BE5));
    prompt_bar_set_text_offsets_us2(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(child, 0.3f);
    object->selected = 0;
    vibration_screen_update_us2(object, 0);
}



extern int single_toggle_d_update_us2(void *, int);

extern int g_child_param_pair_c[2] __attribute__((sda));

/* Sets up a one-option menu: prompt bar and texts. */
void single_toggle_d_init_us2(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_us2(child, argument, g_child_param_pair_c);
    text = GetLocalizedString(0x2BF7);
    second = GetLocalizedString(0x2BE4);
    prompt_bar_set_texts_us2(child, text, second, GetLocalizedString(0x2BE5));
    prompt_bar_set_text_offsets_us2(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(child, 0.4f);
    object->selected = 0;
    single_toggle_d_update_us2(object, 0);
}



extern int single_toggle_e_update_us2(void *, int);

extern int g_child_param_pair_d[2] __attribute__((sda));

/* Sets up a one-option menu: prompt bar and texts. */
void single_toggle_e_init_us2(UiToggleScreen *object, UiPool *argument)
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
    prompt_bar_init_us2(child, argument, g_child_param_pair_d);
    text = GetLocalizedString(0x2BF7);
    second = GetLocalizedString(0x2BE4);
    prompt_bar_set_texts_us2(child, text, second, GetLocalizedString(0x2BE5));
    prompt_bar_set_text_offsets_us2(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(child, 0.4f);
    object->selected = 0;
    single_toggle_e_update_us2(object, 0);
}



extern void prompt_bar_update_us2(void *);
extern void prompt_bar_set_position(void *, float, float);
extern void widget_set_position(void *, float, float, float, float);
extern int snd_play_from_global_bank(int, int, void *);
extern void snd_SetPlaybackMode(int);
extern void bar_set_value(void *, int);
extern void snd_set_default_group_volumes(void);
extern unsigned char g_subtitles_option[] __attribute__((sda));
extern struct { int w0, w1, w2; } g_pad_menu_flags;
extern float g_sound_screen_offset_a __attribute__((sda));
extern float g_sound_screen_offset_c __attribute__((sda));
extern float g_sound_screen_offset_b, g_sound_screen_offset_d;

/* Handles input for the audio menu: moves the selection and changes the volumes. */
int sound_screen_update_us2(UiSoundScreen *object, int flags)
{
    UiPromptBar *p = &object->prompts;
    float *vec;

    prompt_bar_update_us2(p);
    vec = object->position;
    prompt_bar_set_position(p, vec[0], vec[1]);
    vec = object->position;
    widget_set_position(&object->first_bar, vec[0] + g_sound_screen_offset_a,
                 vec[1] + g_sound_screen_offset_b, 0.0f, 0.0f);
    vec = object->position;
    widget_set_position(&object->second_bar, vec[0] + g_sound_screen_offset_c,
                 vec[1] + g_sound_screen_offset_d, 0.0f, 0.0f);
    if (flags & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        object->selected = (object->selected + 2) % 3;
    } else if (flags & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        object->selected = (object->selected + 1) % 3;
    } else if (g_pad_menu_flags.w0 & 0x8000) {
        switch (object->selected) {
        case 0: {
            int value = *(int *)(g_subtitles_option + 0xC) - 6;
            *(int *)(g_subtitles_option + 0xC) = value < 0 ? 0 : value;
            break;
        }
        case 1: {
            int value = *(int *)(g_subtitles_option + 8) - 6;
            *(int *)(g_subtitles_option + 8) = value < 0 ? 0 : value;
            break;
        }
        }
    } else if (g_pad_menu_flags.w0 & 0x2000) {
        switch (object->selected) {
        case 0: {
            int value = *(int *)(g_subtitles_option + 0xC) + 6;
            *(int *)(g_subtitles_option + 0xC) = value > 1024 ? 1024 : value;
            break;
        }
        case 1: {
            int value = *(int *)(g_subtitles_option + 8) + 6;
            *(int *)(g_subtitles_option + 8) = value > 1024 ? 1024 : value;
            break;
        }
        }
    } else if (flags & 0x40) {
        if (object->selected == 2) {
            int value;
            snd_play_from_global_bank(4, 0, 0);
            value = *(int *)(g_subtitles_option + 4) == 0;
            *(int *)(g_subtitles_option + 4) = value;
            snd_SetPlaybackMode(!value);
        } else {
            snd_play_from_global_bank(5, 0, 0);
        }
    }
    bar_set_value(&object->second_bar, *(int *)(g_subtitles_option + 8));
    bar_set_value(&object->first_bar, *(int *)(g_subtitles_option + 0xC));
    snd_set_default_group_volumes();
    return (flags >> 6) & 1;
}
