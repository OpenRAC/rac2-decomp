#include "common.h"
#include "structs/pad.h"
#include "structs/ui_pal.h"
#include "game/audio.h"
#include "game/ui.h"


extern void *pool_alloc_cell (s32, s32);
extern void prompt_bar_init_pal (s32, s32, const void *);
extern char *GetLocalizedString (s32);
extern void prompt_bar_set_texts_pal (s32, s32, s32, s32);
extern void prompt_bar_set_text_offsets_pal (s32, f32, f32, f32, f32, f32, f32);
extern void prompt_bar_set_spacing_pal (s32, f32);
extern int progressive_scan_screen_update_pal (s32, s32);
extern s32 g_progressive_scan_screen_prompt_data __attribute__ ((sda));

/* Sets up the screen adjust menu: prompt bar and its texts, then the first update (PAL). */
void progressive_scan_screen_init_pal (UiToggleScreen *self, UiPool *arg)
{
  UiPromptBar *prompt;
  s32 allocation;
  s32 textA, textB;
  self->pool = arg;
  if (arg != 0)
    {
      allocation = ui_use_cell (16, pool_alloc_cell (arg, arg));
      self->position = allocation;
      ((s32 *) allocation)[1] = 0;
      ((s32 *) allocation)[2] = 0;
      ((s32 *) allocation)[3] = 0;
      ((s32 *) allocation)[0] = 0;
    }
  prompt = &self->prompts;
  ((f32 *) (s32)self->position)[0] = 255.0f;
  ((f32 *) (s32)self->position)[1] = 195.0f;
  prompt_bar_init_pal (prompt, arg, &g_progressive_scan_screen_prompt_data);
  textA = GetLocalizedString (7027);
  textB = GetLocalizedString (2911);
  prompt_bar_set_texts_pal (prompt, textA, textB, GetLocalizedString (2912));
  prompt_bar_set_text_offsets_pal (prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 125.0f);
  prompt_bar_set_spacing_pal (prompt, 0.65f);
  self->selected = 0;
  prompt->unk_29C = 0;
  progressive_scan_screen_update_pal (self, 0);
}

extern void prompt_bar_update_pal(void *);
extern void bar_set_value(void *, int);
extern unsigned char g_subtitles_option[] __attribute__((sda));
extern float g_sound_screen_offset_a __attribute__((sda));
extern float g_sound_screen_offset_c __attribute__((sda));
extern float g_sound_screen_offset_b, g_sound_screen_offset_d;

/* Updates the audio menu: moves the selection, changes the music and sound volumes, toggles subtitles on X (PAL). */
int sound_screen_update_pal(UiSoundScreen *object, int flags)
{
    UiPromptBar *p = &object->prompts;
    float *vec;

    prompt_bar_update_pal(p);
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
    } else if (g_pad_state.held_unmasked & PAD_LEFT) {
        switch (object->selected) {
        case 0: {
            int value = *(int *)(g_subtitles_option + 0xC) - 3;
            *(int *)(g_subtitles_option + 0xC) = value < 0 ? 0 : value;
            break;
        }
        case 1: {
            int value = *(int *)(g_subtitles_option + 8) - 3;
            *(int *)(g_subtitles_option + 8) = value < 0 ? 0 : value;
            break;
        }
        }
    } else if (g_pad_state.held_unmasked & PAD_RIGHT) {
        switch (object->selected) {
        case 0: {
            int value = *(int *)(g_subtitles_option + 0xC) + 3;
            *(int *)(g_subtitles_option + 0xC) = value > 1024 ? 1024 : value;
            break;
        }
        case 1: {
            int value = *(int *)(g_subtitles_option + 8) + 3;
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
