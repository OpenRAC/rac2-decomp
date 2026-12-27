#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/ui_pal.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/camera.h"

extern unsigned char g_option_flag_c __attribute__((sda));

extern void prompt_bar_set_texts_pal(void *, char *, char *, char *);
extern void prompt_bar_update_pal(void *);
extern void prompt_bar_set_position(void *, float, float);
extern unsigned char g_vibration_option __attribute__((sda));
extern void prompt_bar_draw_pal(void *);
extern void gfx_reapply_display_layout(void);
extern short g_screen_adjust_offsets[];

/* Destroys the prompt bar of the map screen and returns the object (PAL). */
char *progressive_scan_screen_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* progressive_scan_screen_update_pal, the PAL copy of progressive_scan_screen_update: the same C, with the three-string setup added. */
int progressive_scan_screen_update_pal(UiToggleScreen *object, int mask)
{
    UiPromptBar *sub;
    char *text, *second;
    short oldX;
    short oldY;
    int *anchor;

    sub = &object->prompts;
    text = GetLocalizedString(TEXT_ADJUST_SCREEN);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(sub, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(sub);
    anchor = (int *)object->position;
    prompt_bar_set_position(sub, *(float *)anchor, *(float *)(anchor + 1));
    if ((mask & 0x40) != 0 && object->selected == 0)
        snd_play_from_global_bank(4, 0, 0);
    if ((mask & 0xf000) != 0) {
        short *offsets = g_screen_adjust_offsets;
        oldX = offsets[180];
        oldY = offsets[181];
        if ((mask & 0x1000) != 0) {
            ((unsigned short *)offsets)[181] = ((unsigned short *)offsets)[181] - 1;
            if ((short)((unsigned short *)offsets)[181] < -32)
                offsets[181] = -32;
        }
        if ((mask & 0x4000) != 0) {
            unsigned short *offsets = (unsigned short *)g_screen_adjust_offsets;
            offsets[181] = offsets[181] + 1;
            if ((short)offsets[181] > 32)
                ((short *)offsets)[181] = 32;
        }
        if ((mask & 0x8000) != 0) {
            unsigned short *offsets = (unsigned short *)g_screen_adjust_offsets;
            offsets[180] = offsets[180] - 1;
            if ((short)offsets[180] < -40)
                ((short *)offsets)[180] = -40;
        }
        if ((mask & 0x2000) != 0) {
            unsigned short *offsets = (unsigned short *)g_screen_adjust_offsets;
            offsets[180] = offsets[180] + 1;
            if ((short)offsets[180] > 40)
                ((short *)offsets)[180] = 40;
        }
        {
            short *offsets = g_screen_adjust_offsets;
            if (oldX != offsets[180] || oldY != offsets[181])
                snd_play_from_global_bank(4, 0, 0);
        }
        gfx_reapply_display_layout();
    }
    return (mask >> 6) & 1;
}

/* progressive_scan_screen_draw_pal, the PAL copy of progressive_scan_screen_draw: only the box and its label remain. */
void progressive_scan_screen_draw_pal(UiToggleScreen *object)
{
    char scratch[32];

    prompt_bar_draw_pal(&object->prompts);
    FontSetWindow(scratch, 0x96, 0x167, 44, 468, 254, 180, 20, 3);
    text_draw_window_small(scratch, 0x80F0F0F0UL, GetLocalizedString(TEXT_USE_DIRECTIONAL_BUTTONS_TO_ADJUST_SCREEN), -1);
}

/* Destroys the prompt bar of the screen adjust menu and returns the object (PAL). */
char *widescreen_screen_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Destroys the prompt bar of the on/off menu and returns the object (PAL). */
char *camera_screen_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Destroys the prompt bar of the four-option menu and returns the object (PAL). */
char *helpdesk_screen_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

extern void prompt_bar_update(char *p);
extern volatile unsigned char g_toggle_option_a __attribute__((sda));
extern unsigned char g_subtitles_option __attribute__((sda));

/* Updates the two-toggle menu: moves the selection and flips the chosen option on X (PAL). */
int helpdesk_screen_update_pal(UiToggleScreen *object, int flags)
{
    UiPromptBar *child = &object->prompts;
    float *anchor;
    int selection;

    prompt_bar_update(child);
    anchor = object->position;
    prompt_bar_set_position(child, anchor[0], anchor[1]);
    if (flags & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        selection = object->selected;
        object->selected = (selection + 1) % 2;
    } else if (flags & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        selection = object->selected;
        object->selected = (selection + 1) % 2;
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

extern void *prompt_bar_construct_pal(int);

/* Destroys the audio menu: its prompt bar and two volume meters (PAL). */
char *sound_screen_construct_pal(UiSoundScreen *object)
{
    prompt_bar_construct_pal(&object->prompts);
    bar_construct(&object->first_bar);
    bar_construct(&object->second_bar);
    return object;
}

typedef struct { int ids[2]; } SolTextPair;
extern SolTextPair g_sound_screen_text_pair;
extern char g_str_sound_screen_format[];
extern void bar_draw(void *);
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_pal(void *);
extern int sprintf(char *, const char *, ...);
extern SolTextPair g_on_off_text_ids_l00;
extern char g_str_menu_option_format_l00[];
extern void prompt_bar_draw_pal(void *);
extern int sprintf(char *, const char *, ...);

/* Draws the audio menu: two volume meters with labels and the third option with its value (PAL). */
void sound_screen_draw_pal(UiSoundScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *format, *first, *second;
    char *format2, *middle, *last;
    int color;
    prompt_bar_draw_pal(&object->prompts);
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
    second = GetLocalizedString(pair.ids[*(int *)0x1A7C20 != 0]);
    sprintf(buffer, format2, last, second);
    text_draw_centered_medium(0x100, 0xE1, color, buffer, -1);
}

/* Destroys the prompt bar of the single-toggle menu and returns the object (PAL). */
char *subtitles_screen_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

extern void prompt_bar_update (char *object);

/* Updates the single-toggle menu: flips its option on X (PAL). */
int subtitles_screen_update_pal (UiToggleScreen *object, int flags)
{
  unsigned char *setting = &g_option_flag_c;
  float *vec;
  int discarded;

  prompt_bar_update (&object->prompts);
  vec = object->position;
  prompt_bar_set_position (&object->prompts, vec[0], vec[1]);

  if ((flags & 0x40) && object->selected == 0)
    {
      discarded = snd_play_from_global_bank (4, 0, 0);
      (void) discarded;
      *setting = (*setting < 1);
    }

  return (flags >> 6) & 1;
}

/* Draws the single-toggle menu: one option label with its current value (PAL). */
void subtitles_screen_draw_pal(UiToggleScreen *object)
{
    char buffer[128];
    SolTextPair pair;
    char *first;
    char *second;
    char *format;
    int color;
    prompt_bar_draw_pal(&object->prompts);
    color = object->selected == 0 ? (int)0x80D0D0D0 : 0x70808080;
    pair = g_on_off_text_ids_l00;
    format = g_str_menu_option_format_l00;
    first = GetLocalizedString(TEXT_SUBTITLES);
    second = GetLocalizedString(pair.ids[*(unsigned char *)0x1A7C1E != 0]);
    sprintf(buffer, format, first, second);
    text_draw_centered_small(0x100, 0xAA, color, buffer, -1);
}

/* Destroys the prompt bar of the second single-toggle menu and returns the object (PAL). */
char *controls_screen_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* Destroys the prompt bar of the second two-toggle menu and returns the object (PAL). */
char *vibration_screen_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* vibration_screen_update_pal, the PAL copy of vibration_screen_update: the same C, with the three-string setup added. */
int vibration_screen_update_pal(UiToggleScreen *object, int flags)
{
    float *vec;
    UiPromptBar *child;
    char *text, *second;

    child = &object->prompts;
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(child);
    vec = object->position;
    prompt_bar_set_position(&object->prompts, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (flags >> 6) & 1;
}

/* Destroys the prompt bar of the third single-toggle menu and returns the object (PAL). */
char *single_toggle_d_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* single_toggle_d_update_pal, the PAL copy of single_toggle_d_update: the same C, with the three-string setup added. */
int single_toggle_d_update_pal(UiToggleScreen *object, int flags)
{
    float *vec;
    UiPromptBar *child;
    char *text, *second;

    child = &object->prompts;
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(child);
    vec = object->position;
    prompt_bar_set_position(&object->prompts, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (flags >> 6) & 1;
}

/* Destroys the prompt bar of the fourth single-toggle menu and returns the object (PAL). */
char *single_toggle_e_construct_pal(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts);
    return object;
}

/* single_toggle_e_update_pal, the PAL copy of single_toggle_e_update: the same C, with the three-string setup added. */
int single_toggle_e_update_pal(UiToggleScreen *object, int flags)
{
    float *vec;
    UiPromptBar *child;
    char *text, *second;

    child = &object->prompts;
    text = GetLocalizedString(TEXT_CONTROLS);
    second = GetLocalizedString(TEXT_TOGGLE);
    prompt_bar_set_texts_pal(child, text, second, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(child);
    vec = object->position;
    prompt_bar_set_position(&object->prompts, vec[0], vec[1]);

    if ((flags & 0x40) && object->selected == 0) {
        int discarded = snd_play_from_global_bank(4, 0, 0);
        (void)discarded;
        g_vibration_option = (g_vibration_option < 1);
    }

    return (flags >> 6) & 1;
}

extern int list_menu_get_selected_index_pal(int);

/* Returns the address of the selected record in the list page owner (PAL). */
int list_page_get_selected_record_pal(UiListPage *owner)
{
    int result;
    result = list_menu_get_selected_index_pal(owner);
    return (int)owner->rows + result * 0x14;
}

extern void *option_list_update_pal(char *, int);
extern void option_list_set_position_pal(char *, float, float);

/* list_page_update_pal, the PAL copy of list_page_update: the same C, with the three-string setup added and the second child moved. */
int list_page_update_pal(UiListPage *object, int flags)
{
    UiPromptBar *first = &object->prompts;
    UiOptionList *second;
    float *position;
    char *text, *label;

    text = GetLocalizedString(TEXT_LANGUAGE);
    label = GetLocalizedString(TEXT_SELECT);
    prompt_bar_set_texts_pal(first, text, label, GetLocalizedString(TEXT_EXIT));
    prompt_bar_update_pal(first);
    second = &object->list;
    position = object->position;
    prompt_bar_set_position(first, position[0], position[1]);
    option_list_update_pal(second, flags);
    option_list_set_position_pal(second, object->position[0], object->position[1]);
    return (flags >> 6) & 1;
}

void prompt_bar_draw(int);

/* Draws the frame menu: its prompt bar (PAL). */
void help_log_screen_draw_pal(UiHelpLogScreen *object) {
  prompt_bar_draw(&object->prompts);
}

/* Calls twelve sub-object handlers in sequence, each with the object base plus a fixed byte offset (8, 684, 744, 816, 888, 960, 1040, 1112, 1184, 1256, 1328, 1400), then returns the object pointer. */
char *planet_screen_construct_pal(UiPlanetScreen *object)
{
    prompt_bar_construct_pal(&object->prompts);
    icon_construct_l00(&object->icon);
    label_construct_l00(&object->back_hint);
    label_construct_l00(&object->title);
    label_construct_l00(&object->info);
    sprite_construct_l00(&object->box);
    label_construct_l00(object->counters);
    label_construct_l00(&object->counters[1]);
    label_construct_l00(&object->counters[2]);
    label_construct_l00(&object->hint);
    label_construct_l00(&object->value);
    label_construct_l00(&object->name_label);
    return object;
}
