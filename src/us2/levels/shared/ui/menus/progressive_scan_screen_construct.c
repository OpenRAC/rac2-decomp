#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "structs/ui.h"

extern unsigned char g_option_flag_a __attribute__((sda));
extern unsigned char g_option_flag_b __attribute__((sda));

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *progressive_scan_screen_construct_l00_us2(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *widescreen_screen_construct_l00_us2(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *camera_screen_construct_l00_us2(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *helpdesk_screen_construct_l00_us2(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

extern void prompt_bar_update_us2(char *p);
extern void prompt_bar_set_position_l00(char *p, float a, float b);
extern volatile unsigned char g_toggle_option_a __attribute__((sda));
extern unsigned char g_subtitles_option __attribute__((sda));

/* makes two float-binding calls, then toggles one of two global flag bytes selected by an object field and returns bit 6 of the flag word */
int helpdesk_screen_update_l00_us2(UiToggleScreen *page, int buttons)
{
    UiPromptBar *prompt_bar = &page->prompts;
    float *vec;
    int row;

    prompt_bar_update_us2(prompt_bar);
    vec = page->position;
    prompt_bar_set_position_l00(prompt_bar, vec[0], vec[1]);
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->selected;
        page->selected = (row + 1) % 2;
    } else if (buttons & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (page->selected) {
        case 0:
            g_toggle_option_a = g_toggle_option_a == 0;
            break;
        case 1:
            g_subtitles_option = g_subtitles_option == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *subtitles_screen_construct_l00_us2(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *position;
} SubtitlesScreenUpdatePage;

/* resets a sub-object, applies a two-float transform, and when bit 6 of flags is set and an int field is zero calls a mode setter and toggles a global byte */
int subtitles_screen_update_l00_us2 (SubtitlesScreenUpdatePage *page, int buttons)
{
  unsigned char *option = &g_option_flag_a;
  float *position;
  int discarded;

  prompt_bar_update_us2 ((u8 *)page + 8);
  position = page->position;
  prompt_bar_set_position_l00 ((u8 *)page + 8, position[0], position[1]);

  if ((buttons & 0x40) && page->unk_2D8 == 0)
    {
      discarded = snd_play_from_global_bank (4, 0, 0);
      (void) discarded;
      *option = (*option < 1);
    }

  return (buttons >> 6) & 1;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *controls_screen_construct_l00_us2(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}

extern volatile unsigned char g_vibration_option __attribute__((sda));
extern unsigned char g_quick_select_pauses __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *position;
} ControlsScreenUpdatePage;

/* Updates the option page, handles left/right and cross presses, and toggles one of two option bytes; returns bit 6 of the buttons. */
int controls_screen_update_l00_us2(ControlsScreenUpdatePage *page, int buttons)
{
    char *prompt_bar = (u8 *)page + 8;
    float *position;
    int row;

    prompt_bar_update(prompt_bar);
    position = page->position;
    prompt_bar_set_position(prompt_bar, position[0], position[1]);
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->unk_2D8;
        page->unk_2D8 = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->unk_2D8;
        page->unk_2D8 = (row + 1) % 2;
    } else if (buttons & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (page->unk_2D8) {
        case 0:
            g_vibration_option = g_vibration_option == 0;
            break;
        case 1:
            g_quick_select_pauses = g_quick_select_pauses == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}

/* Calls a helper on the record's second 16-byte field and returns the record pointer. */
char *menu_init_page_record_g_us2_2_l00(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *unk_2DC;
} MenuHandlePageInputObject;

/* Updates the option page and, on a cross press with the selector at zero, plays a sound and toggles an option byte; returns bit 6 of the flags. */
int menu_handle_page_input_d_us2 (MenuHandlePageInputObject *object, int flags)
{
  unsigned char *flag_ptr = &g_option_flag_b;
  float *vec;
  int sound_result;

  prompt_bar_update ((u8 *)object + 8);
  vec = object->unk_2DC;
  prompt_bar_set_position ((u8 *)object + 8, vec[0], vec[1]);

  if ((flags & 0x40) && object->unk_2D8 == 0)
    {
      sound_result = snd_play_from_global_bank (4, 0, 0);
      (void) sound_result;
      *flag_ptr = (*flag_ptr < 1);
    }

  return (flags >> 6) & 1;
}

/* Calls a helper on the record's second 16-byte field and returns the record pointer. */
char *menu_init_page_record_h_us2_2_l00(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}

/* Updates the option page and, on a cross press with the selector at zero, plays a sound and toggles an option byte; returns bit 6 of the flags. */
int menu_handle_page_input_e_us2 (MenuHandlePageInputObject *object, int flags)
{
  unsigned char *flag_ptr = &g_option_flag_b;
  float *vec;
  int sound_result;

  prompt_bar_update ((u8 *)object + 8);
  vec = object->unk_2DC;
  prompt_bar_set_position ((u8 *)object + 8, vec[0], vec[1]);

  if ((flags & 0x40) && object->unk_2D8 == 0)
    {
      sound_result = snd_play_from_global_bank (4, 0, 0);
      (void) sound_result;
      *flag_ptr = (*flag_ptr < 1);
    }

  return (flags >> 6) & 1;
}

/* Calls a helper on the record's second 16-byte field and returns the record pointer. */
char *menu_init_page_record_i_us2_2_l00(char *object)
{
    prompt_bar_construct(object + 8);
    return object;
}

/* Updates the option page and, on a cross press with the selector at zero, plays a sound and toggles an option byte; returns bit 6 of the flags. */
int menu_handle_page_input_f_us2 (MenuHandlePageInputObject *object, int flags)
{
  unsigned char *flag_ptr = &g_option_flag_b;
  float *vec;
  int sound_result;

  prompt_bar_update ((u8 *)object + 8);
  vec = object->unk_2DC;
  prompt_bar_set_position ((u8 *)object + 8, vec[0], vec[1]);

  if ((flags & 0x40) && object->unk_2D8 == 0)
    {
      sound_result = snd_play_from_global_bank (4, 0, 0);
      (void) sound_result;
      *flag_ptr = (*flag_ptr < 1);
    }

  return (flags >> 6) & 1;
}

extern void *prompt_bar_construct_us2(void *);
extern unsigned long long option_list_construct(void *);

/* Destroys the page record and then its second sub-object; returns the object pointer. */
void *list_page_construct_l00_us2(UiListPage *object) {
    prompt_bar_construct_us2(&object->prompts.position);
    option_list_construct((u8 *)object + 0x2E0);
    return object;
}

/* Destroys the page record and initializes its second sub-object; returns the object pointer. */
void *menu_init_two_sub_objects_b_us2(char *object) {
    prompt_bar_construct_us2(object + 0x8);
    label_construct_l00(object + 0x2E0);
    return object;
}

void help_log_screen_draw_l00_us2(char *p)
{
    prompt_bar_draw(p + 8);
}
