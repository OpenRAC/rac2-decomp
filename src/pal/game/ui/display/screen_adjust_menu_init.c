#include "common.h"
#include "structs/ui_pal.h"

extern void *pool_alloc_cell (s32, s32);
extern void *ui_use_cell (s32, s32);
extern void prompt_bar_init_pal (s32, s32, const void *);
extern char *GetLocalizedString (s32);
extern void prompt_bar_set_texts_pal (s32, s32, s32, s32);
extern void prompt_bar_set_text_offsets_pal (s32, f32, f32, f32, f32, f32, f32);
extern void prompt_bar_set_spacing_pal (s32, f32);
extern int progressive_scan_screen_update_pal (s32, s32);
extern s32 g_progressive_scan_screen_prompt_data __attribute__ ((sda));

/* Sets up the screen adjust menu: prompt bar and its texts, then the first update (PAL). */
void progressive_scan_screen_init_pal (UiToggleScreen *menu, UiPool *owner)
{
  UiPromptBar *prompt_bar;
  s32 alloc;
  s32 text, second;
  *(s32 *)&menu->pool = owner;
  if (owner != 0)
    {
      alloc = ui_use_cell (16, pool_alloc_cell (owner, owner));
      *(s32 *)&menu->position = alloc;
      ((s32 *) alloc)[1] = 0;
      ((s32 *) alloc)[2] = 0;
      ((s32 *) alloc)[3] = 0;
      ((s32 *) alloc)[0] = 0;
    }
  prompt_bar = &menu->prompts;
  ((f32 *) (s32)menu->position)[0] = 255.0f;
  ((f32 *) (s32)menu->position)[1] = 195.0f;
  prompt_bar_init_pal (prompt_bar, owner, &g_progressive_scan_screen_prompt_data);
  text = GetLocalizedString (7027);
  second = GetLocalizedString (2911);
  prompt_bar_set_texts_pal (prompt_bar, text, second, GetLocalizedString (2912));
  prompt_bar_set_text_offsets_pal (prompt_bar, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 125.0f);
  prompt_bar_set_spacing_pal (prompt_bar, 0.65f);
  menu->selected = 0;
  prompt_bar->unk_29C = 0;
  progressive_scan_screen_update_pal (menu, 0);
}

extern void prompt_bar_update_pal(void *);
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

/* Updates the audio menu: moves the selection, changes the music and sound volumes, toggles subtitles on X (PAL). */
int sound_screen_update_pal(UiSoundScreen *menu, int pad_flags)
{
    UiPromptBar *prompt_bar = &menu->prompts;
    float *vec;

    prompt_bar_update_pal(prompt_bar);
    vec = menu->position;
    prompt_bar_set_position(prompt_bar, vec[0], vec[1]);
    vec = menu->position;
    widget_set_position(&menu->first_bar, vec[0] + g_sound_screen_offset_a,
                 vec[1] + g_sound_screen_offset_b, 0.0f, 0.0f);
    vec = menu->position;
    widget_set_position(&menu->second_bar, vec[0] + g_sound_screen_offset_c,
                 vec[1] + g_sound_screen_offset_d, 0.0f, 0.0f);
    if (pad_flags & 0x1000) {
        snd_play_from_global_bank(3, 0, 0);
        menu->selected = (menu->selected + 2) % 3;
    } else if (pad_flags & 0x4000) {
        snd_play_from_global_bank(3, 0, 0);
        menu->selected = (menu->selected + 1) % 3;
    } else if (g_pad_menu_flags.w0 & 0x8000) {
        switch (menu->selected) {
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
    } else if (g_pad_menu_flags.w0 & 0x2000) {
        switch (menu->selected) {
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
    } else if (pad_flags & 0x40) {
        if (menu->selected == 2) {
            int value;
            snd_play_from_global_bank(4, 0, 0);
            value = *(int *)(g_subtitles_option + 4) == 0;
            *(int *)(g_subtitles_option + 4) = value;
            snd_SetPlaybackMode(!value);
        } else {
            snd_play_from_global_bank(5, 0, 0);
        }
    }
    bar_set_value(&menu->second_bar, *(int *)(g_subtitles_option + 8));
    bar_set_value(&menu->first_bar, *(int *)(g_subtitles_option + 0xC));
    snd_set_default_group_volumes();
    return (pad_flags >> 6) & 1;
}
