#include "common.h"
#include "structs/ui.h"
#include "game/ui.h"
#include "game/audio.h"

extern unsigned char g_toggle_option_b __attribute__((sda));


extern void func_L00_00430948_3(char *p, float a, float b);


extern volatile unsigned char g_toggle_option_a __attribute__((sda));

extern unsigned char g_subtitles_option __attribute__((sda));


extern void func_L00_00430948_1 (char *object, float x, float y);


extern void func_L00_00430948_2(char *p, float a, float b);


extern volatile unsigned char g_vibration_option __attribute__((sda));

extern unsigned char g_quick_select_pauses __attribute__((sda));

/* Does nothing. */
void ui_nop_b_l00(void)
{
}

/* Does nothing. */
void ui_nop_c_l00(void)
{
}

/* Does nothing. */
void ui_nop_d_l00(void)
{
}


/* Forward owner+8 and the supplied signed word to the measured two-argument setter. */
void popup_set_box_value_l00(unsigned char *owner, int value)
{
    prompt_bar_set_texts_enabled(owner + 8, value);
}


/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
void prompt_bar_set_position_l00(float first, float second, float **cell)
{
    (*cell)[0] = first;
    (*cell)[1] = second;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *progressive_scan_screen_construct_l00(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *widescreen_screen_construct_l00(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *camera_screen_construct_l00(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}


/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *helpdesk_screen_construct_l00(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}


/* Handles input for a two-row options page: up or down moves the selection, and cross toggles
   the selected option (the first option byte or subtitles). Returns 1 when cross is pressed. */
int helpdesk_screen_update_l00(UiToggleScreen *page, int buttons)
{
    UiPromptBar *prompt_bar = &page->prompts;
    float *position;
    int row;

    prompt_bar_update(prompt_bar);
    position = page->position;
    func_L00_00430948_3(prompt_bar, position[0], position[1]);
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
char *subtitles_screen_construct_l00(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}


typedef struct {
    /* 0x000 */ u8 pad_000[0x2A8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ f32 *position;
} SubtitlesScreenUpdatePage;

/* Updates a one-row options page: cross on row 0 toggles an option byte. Returns 1 when cross is
   pressed. */
int subtitles_screen_update_l00 (SubtitlesScreenUpdatePage *page, int buttons)
{
  unsigned char *option = &g_toggle_option_b;
  float *position;
  int discarded;

  prompt_bar_update ((u8 *)page + 8);
  position = page->position;
  func_L00_00430948_1 ((u8 *)page + 8, position[0], position[1]);

  if ((buttons & 0x40) && page->unk_2A8 == 0)
    {
      discarded = snd_play_from_global_bank (4, 0, 0);
      (void) discarded;
      *option = (*option < 1);
    }

  return (buttons >> 6) & 1;
}

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *controls_screen_construct_l00(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}


typedef struct {
    /* 0x000 */ u8 pad_000[0x2A8];
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ f32 *position;
} ControlsScreenUpdatePage;

/* Handles input for a two-row options page: up or down moves the selection, and cross toggles
   the selected option (the first option byte or the weapon wheel). Returns 1 when cross is
   pressed. */
int controls_screen_update_l00(ControlsScreenUpdatePage *page, int buttons)
{
    char *prompt_bar = (u8 *)page + 8;
    float *position;
    int row;

    prompt_bar_update(prompt_bar);
    position = page->position;
    func_L00_00430948_2(prompt_bar, position[0], position[1]);
    if (buttons & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->unk_2A8;
        page->unk_2A8 = (row + 1) % 2;
    } else if (buttons & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        row = page->unk_2A8;
        page->unk_2A8 = (row + 1) % 2;
    } else if (buttons & 0x40) {
        snd_play_from_global_bank(4, 0, 0);
        switch (page->unk_2A8) {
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

/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
char *vibration_screen_construct_l00(UiToggleScreen *object)
{
    prompt_bar_construct(&object->prompts.position);
    return object;
}
