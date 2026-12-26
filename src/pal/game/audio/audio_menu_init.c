#include "common.h"
#include "structs/ui_pal.h"

extern void prompt_bar_set_spacing_pal(void *, float);
extern void *pool_alloc_cell(void *);
extern int *ui_use_cell(int, int);
extern void prompt_bar_init_pal(void *, void *, void *);
extern char *GetLocalizedString(int);
extern void prompt_bar_set_texts_pal(void *, int, int, int);
extern void prompt_bar_set_text_offsets_pal(void *, float, float, float, float, float, float);
extern int sound_screen_update_pal(void *, int);
extern int g_sound_screen_prompt_ids[2] __attribute__((sda));
extern char g_circle_menu_icon_data[];
extern void bar_init(void *, int, int, void *, void *);
extern void bar_set_height(void *, int);
extern void menu_set_word_40_pal(void *, int);
extern void bar_set_value(void *, int);
extern void bar_set_fill_colors(void *, int, int);
extern void bar_set_other_colors(void *, int, int);
extern void bar_set_back_color(void *, int);
extern void bar_set_unk_38(void *, int);

/* Sets up the audio menu: prompt bar, two volume meters and the first update (PAL). */
void sound_screen_init_pal(UiSoundScreen *object, UiPool *argument)
{
    int *allocation;
    UiPromptBar *child;
    UiBar *widget;
    UiBar *second_widget;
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
    second_widget = &object->second_bar;
    prompt_bar_init_pal(child, argument, g_sound_screen_prompt_ids);
    text = GetLocalizedString(0xBA8);
    second = GetLocalizedString(0xB5F);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.67f);
    table = g_circle_menu_icon_data;
    bar_init(widget, 150, 1, table, argument);
    bar_set_height(widget, 16);
    menu_set_word_40_pal(widget, 0x400);
    bar_set_value(widget, 0);
    bar_set_fill_colors(widget, 0x55F0C070, 0x55F0C070);
    bar_set_other_colors(widget, 0x60442D00, 0x60442D00);
    bar_set_back_color(widget, 0x20FFFFFF);
    bar_set_unk_38(widget, 0);
    bar_init(second_widget, 150, 1, table, argument);
    bar_set_height(second_widget, 16);
    menu_set_word_40_pal(second_widget, 0x400);
    bar_set_value(second_widget, 0);
    bar_set_fill_colors(second_widget, 0x55F0C070, 0x55F0C070);
    bar_set_other_colors(second_widget, 0x60442D00, 0x60442D00);
    bar_set_back_color(second_widget, 0x20FFFFFF);
    bar_set_unk_38(second_widget, 0);
    object->selected = 0;
    sound_screen_update_pal(object, 0);
}

extern int list_page_update_pal(void *, int);
extern int g_list_page_prompt_ids[2] __attribute__((sda));
extern void option_list_init_pal(void *, void *);
extern void option_list_set_row_places_pal(void *, int, int);
extern void menu_set_field_c8_pal(void *, int);

/* Sets up the list page: prompt bar, the option list and the first update (PAL). */
void list_page_init_pal(UiListPage *object, UiPool *argument)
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
    prompt_bar_init_pal(child, argument, g_list_page_prompt_ids);
    text = GetLocalizedString(0xBB1);
    second = GetLocalizedString(0xB86);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_pal(child, 0.4f);
    object->selected = 0;
    option_list_init_pal(widget, argument);
    option_list_set_row_places_pal(widget, -83, 32);
    menu_set_field_c8_pal(widget, 1);
    list_page_update_pal(object, 0);
}

extern void prompt_bar_draw_pal(char *);
extern void option_list_set_marked_row_pal(char *, int);
extern void option_list_draw_rows_pal(char *);
extern unsigned char g_language;
extern int g_list_page_field_table[2] __attribute__((sda));

/* Draws the list page: the prompt bar and the option list rows (PAL). */
void list_page_draw_pal(UiListPage *object)
{
    UiOptionList *list;
    prompt_bar_draw_pal(&object->prompts);
    list = &object->list;
    option_list_set_marked_row_pal(list, g_list_page_field_table[g_language]);
    option_list_draw_rows_pal(list);
}

extern int help_log_screen_update_pal(void *, int);
extern int g_simple_page_prompt_ids[2] __attribute__((sda));

/* Sets up the simple page: prompt bar with its text and the first update (PAL). */
void help_log_screen_init_pal(UiHelpLogScreen *object, UiPool *argument)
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
    prompt_bar_init_pal(child, argument, g_simple_page_prompt_ids);
    text = GetLocalizedString(0xC31);
    prompt_bar_set_texts_pal(child, text, 0, GetLocalizedString(0xB60));
    prompt_bar_set_text_offsets_pal(child, -128.0f, -183.0f, 112.0f, 110.0f, 102.0f, 110.0f);
    help_log_screen_update_pal(object, 0);
}

extern void widget_set_position(char *p, float x, float y, float zero, float zero2);
extern float g_info_panel_counter_x0 __attribute__((sda));
extern float g_info_panel_counter_x1 __attribute__((sda));
extern float g_info_panel_counter_x2 __attribute__((sda));
extern float g_info_panel_counter_offset_x __attribute__((sda));
extern float g_info_panel_counter_y0;
extern float g_info_panel_counter_y1;
extern float g_info_panel_counter_y2;
extern float g_info_panel_counter_offset_y;
typedef struct pos {
    float x;
    float y;
} pos;

/* Places the four counter text objects relative to the info panel position (PAL). */
void planet_screen_place_counters_pal(UiPlanetScreen *self)
{
    float zero = 0.0f;

    widget_set_position(&self->hint, g_info_panel_counter_offset_x + ((pos *)self->position)->x,
            g_info_panel_counter_offset_y + ((pos *)self->position)->y, zero, zero);
    widget_set_position(self->counters, g_info_panel_counter_x0 + ((pos *)self->position)->x,
            g_info_panel_counter_y0 + ((pos *)self->position)->y, zero, zero);
    widget_set_position(&self->counters[1], g_info_panel_counter_x1 + ((pos *)self->position)->x,
            g_info_panel_counter_y1 + ((pos *)self->position)->y, zero, zero);
    widget_set_position(&self->counters[2], g_info_panel_counter_x2 + ((pos *)self->position)->x,
            g_info_panel_counter_y2 + ((pos *)self->position)->y, zero, zero);
}
