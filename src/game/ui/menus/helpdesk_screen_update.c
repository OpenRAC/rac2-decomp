#include "common.h"
#include "enums/text_id.h"
#include "structs/ui.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/particles.h"

extern unsigned char g_toggle_option_b __attribute__((sda));
typedef struct { int ids[2]; } SolTextPair;

extern SolTextPair g_sound_screen_text_pair;
extern char g_str_sound_screen_format[];

extern char g_str_menu_option_format_l00[];
extern int sprintf(char *, const char *, ...);




extern volatile unsigned char g_toggle_option_a __attribute__((sda));

extern volatile unsigned char g_subtitles_option __attribute__((sda));







extern volatile unsigned char g_vibration_option __attribute__((sda));

extern volatile unsigned char g_quick_select_pauses __attribute__((sda));




extern volatile unsigned char g_vibration_option __attribute__((sda));

void* list_page_construct(void* param_1);

extern unsigned long long option_list_construct(unsigned long long);

/* Handles input for the two-switch option menu: up/down moves the cursor and the confirm button flips the chosen switch. */
int helpdesk_screen_update(UiToggleScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    float *position;
    int selected;

    prompt_bar_update(child);
    position = object->position;
    prompt_bar_set_position(child, position[0], position[1]);
    if (flags & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 1) % 2;
    } else if (flags & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 1) % 2;
    } else if (flags & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (object->selected) {
        case 0:
            g_toggle_option_a = g_toggle_option_a == 0;
            break;
        case 1:
            g_subtitles_option = g_subtitles_option == 0;
            break;
        }
    }
    return (flags >> 6) & 1;
}

/* Cleans up the two-switch option menu. */
char *sound_screen_construct(UiSoundScreen *object)
{
    prompt_bar_construct(&object->prompts);
    bar_construct(&object->first_bar);
    bar_construct(&object->second_bar);
    return object;
}

/* Draws the audio options menu: the two volume sliders and the sound mode line. */
void sound_screen_draw(UiSoundScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *format, *first, *second;
    char *format2, *middle, *last;
    int color;
    prompt_bar_draw(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_sound_screen_text_pair;
    format = g_str_sound_screen_format;
    first = GetLocalizedString(TEXT_SOUND_EFFECTS_VOLUME);
    sprintf(buffer, format, first);
    text_draw_right_aligned_medium(0x100, 0x91, color, buffer, -1);
    bar_draw(&object->first_bar);
    color = object->selected == 1 ? (int)0x80D0D0D0 : 0x70808080;
    middle = GetLocalizedString(TEXT_MUSIC_VOLUME);
    sprintf(buffer, format, middle);
    text_draw_right_aligned_medium(0x100, 0xBE, color, buffer, -1);
    bar_draw(&object->second_bar);
    color = object->selected == 2 ? (int)0x80D0D0D0 : 0x70808080;
    format2 = g_str_menu_option_format_l00;
    last = GetLocalizedString(TEXT_TOGGLE_STEREO_MONO);
    second = GetLocalizedString(pair.ids[*(int *)0x001A7B98 != 0]);
    sprintf(buffer, format2, last, second);
    text_draw_centered_medium(0x100, 0xE1, color, buffer, -1);
}

/* Cleans up the one-switch option menu. */
char *subtitles_screen_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Handles input for a one-switch option menu: the confirm button flips the switch. */
int subtitles_screen_update (UiToggleScreen *object, int flags)
{
  unsigned char *setting = &g_toggle_option_b;
  float *position;
  int discarded;

  prompt_bar_update (&object->prompts);
  position = object->position;
  prompt_bar_set_position (&object->prompts, position[0], position[1]);

  if ((flags & 0x40) && object->selected == 0)
    {
      discarded = snd_play_from_global_bank (4, 0, 0);
      (void) discarded;
      *setting = (*setting < 1);
    }

  return (flags >> 6) & 1;
}

extern SolTextPair g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
/* Resident byte at 0x001A7BB2 is shared by all programs. */
extern int sprintf(char *, const char *, ...);

/* Draws the one-switch option line with its current on/off text. */
void subtitles_screen_draw(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    int color;
    prompt_bar_draw(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x001A7B96 != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, color, buffer, -1);
}

/* Cleans up a one-switch option menu. */
char *controls_screen_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Handles input for the second two-switch option menu: up/down moves the cursor and confirm flips a switch. */
int controls_screen_update(UiToggleScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    float *position;
    int selected;

    prompt_bar_update(child);
    position = object->position;
    prompt_bar_set_position(child, position[0], position[1]);
    if (flags & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 1) % 2;
    } else if (flags & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        selected = object->selected;
        object->selected = (selected + 1) % 2;
    } else if (flags & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (object->selected) {
        case 0:
            g_vibration_option = g_vibration_option == 0;
            break;
        case 1:
            g_quick_select_pauses = g_quick_select_pauses == 0;
            break;
        }
    }
    return (flags >> 6) & 1;
}

/* Cleans up the two-switch option menu. */
char *vibration_screen_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Handles input for a one-switch option menu: the confirm button flips the switch. */
int vibration_screen_update(UiToggleScreen *object, int flags)
{
    float *vec;

    prompt_bar_update(&object->prompts);
    vec = object->position;
    prompt_bar_set_position(&object->prompts, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (flags >> 6) & 1;
}

/* Draws the one-switch option line with its current on/off text. */
void vibration_screen_draw(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    prompt_bar_draw(&object->prompts);
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_VIBRATION);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x001A7BB2 != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, 0x80F0F0F0UL, buffer, -1);
}

/* Cleans up a one-switch option menu. */
char *single_toggle_d_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Handles input for a one-switch option menu: the confirm button flips the switch. */
int single_toggle_d_update(UiToggleScreen *object, int flags)
{
    float *vec;

    prompt_bar_update(&object->prompts);
    vec = object->position;
    prompt_bar_set_position(&object->prompts, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (flags >> 6) & 1;
}

/* Cleans up a one-switch option menu. */
char *single_toggle_e_construct(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Handles input for a one-switch option menu: the confirm button flips the switch. */
int single_toggle_e_update(UiToggleScreen *object, int flags)
{
    float *vec;

    prompt_bar_update(&object->prompts);
    vec = object->position;
    prompt_bar_set_position(&object->prompts, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (flags >> 6) & 1;
}

/* Cleans up a menu page that has a scrolling list. */
void* list_page_construct(void* object)
{
  prompt_bar_construct(&((UiListPage *)object)->prompts);
  option_list_construct(&((UiListPage *)object)->list);
  return object;
}

/* Returns the list entry that is currently selected. */
int list_page_get_selected_record(UiListPage *owner)
{
    int result;
    result = list_menu_get_selected_index(owner);
    return (int)owner->rows + result * 0x14;
}
