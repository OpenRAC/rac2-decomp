#include "common.h"
#include "structs/pad.h"
#include "structs/ui_kr.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"

extern void prompt_bar_update_jp(struct UiPromptBar *object);
extern void prompt_bar_set_position_l00(void *position, float, float y);
extern unsigned char g_option_flag_a __attribute__((sda));

typedef struct {
    /* 0x000 */ u8 pad_000[0x2D8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 *unk_2DC;
} MenuHandlePageInputObject;

/* Updates the option page and, on a cross press with the selector at zero, plays a sound and toggles an option byte; returns bit 6 of the flags. */
int subtitles_screen_update_l00_jp (MenuHandlePageInputObject *object, int flags)
{
  unsigned char *flag_ptr = &g_option_flag_a;
  float *vec;
  int sound_result;

  prompt_bar_update_jp ((u8 *)object + 8);
  vec = object->unk_2DC;
  prompt_bar_set_position_l00 ((u8 *)object + 8, vec[0], vec[1]);

  if ((flags & (PAD_CROSS | PAD_CIRCLE)) && object->unk_2D8 == 0)
    {
      sound_result = snd_play_from_global_bank (4, 0, 0);
      (void) sound_result;
      *flag_ptr = (*flag_ptr < 1);
    }

  return (flags & (PAD_CROSS | PAD_CIRCLE)) != 0;
}
