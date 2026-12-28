#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/text.h"
#include "game/camera.h"

extern void text_draw_right_aligned_small_kr(int, int y, u64 style, void *text, int length);
extern int text_draw_centered_small_kr(int, int y, u64 style, void *text, int length);
extern char *label_construct(struct UiLabel *object);
extern void *prompt_bar_construct_kr(int);

/* Destroys the two-toggle menu's prompt bar and its two sub-objects. */
char *sound_screen_construct_kr(UiSoundScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    bar_construct(&object->first_bar);
    bar_construct(&object->second_bar);
    return object;
}

typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_sound_screen_text_pair;
extern char g_str_sound_screen_format[];
extern void bar_draw(void *);
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_kr(void *);
extern int sprintf(char *, const char *, ...);
extern SolTextPair g_on_off_text_ids_l00;

/* Draws the audio menu: two volume bars and a toggle line, the selected row highlighted. */
void sound_screen_draw_kr(UiSoundScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *format, *first, *second;
    char *format2, *middle, *last;
    int color;
    prompt_bar_draw_kr(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_sound_screen_text_pair;
    format = g_str_sound_screen_format;
    first = GetLocalizedString(TEXT_SOUND_EFFECTS_VOLUME);
    sprintf(buffer, format, first);
    text_draw_right_aligned_small_kr(0x100, 0x91, color, buffer, -1);
    bar_draw(&object->first_bar);
    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    middle = GetLocalizedString(TEXT_MUSIC_VOLUME);
    sprintf(buffer, format, middle);
    text_draw_right_aligned_small_kr(0x100, 0xBE, color, buffer, -1);
    bar_draw(&object->second_bar);
    color = object->selected == 2 ? (int)0x80D0D0D0 : 0x70808080;
    format2 = g_str_menu_option_format_l00;
    last = GetLocalizedString(TEXT_TOGGLE_STEREO_MONO);
    second = GetLocalizedString(pair.ids[*(int *)0x1A7BA0 != 0]);
    sprintf(buffer, format2, last, second);
    text_draw_centered_small_kr(0x100, 0xE1, color, buffer, -1);
}

/* Draws the single-toggle menu's option line. */
void subtitles_screen_draw_kr(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    int color;
    prompt_bar_draw_kr(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7B9E != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, color, buffer, -1);
}

extern int list_menu_get_selected_index_kr(int);

/* Returns the list page's record at the selected index. */
int list_page_get_selected_record_kr(UiListPage *owner)
{
    int result;
    result = list_menu_get_selected_index_kr(owner);
    return (int)owner->rows + result * 0x14;
}

/* Gives the list widget its records and remembers them. */
void list_page_set_records_kr(UiListPage *owner, float *records)
{
    extern void option_list_set_rows_kr(unsigned char *, float *);
    option_list_set_rows_kr(&owner->list, records);
    owner->rows = records;
}

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
char *planet_screen_construct_kr(UiPlanetScreen *object)
{
    prompt_bar_construct_kr(&object->prompts);
    icon_construct(&object->icon);
    label_construct(&object->back_hint);
    label_construct(&object->title);
    label_construct(&object->info);
    sprite_construct(&object->box);
    label_construct(object->counters);
    label_construct(&object->counters[1]);
    label_construct(&object->counters[2]);
    label_construct(&object->hint);
    label_construct(&object->value);
    label_construct(&object->name_label);
    return object;
}
