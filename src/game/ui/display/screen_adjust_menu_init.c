typedef signed int s32;
typedef float f32;
#include "names.h"




extern void *pool_alloc_cell (s32, s32);

extern void *ui_return_second_arg (s32, s32);

extern void prompt_bar_init (s32, s32, const void *);

extern char *GetLocalizedString (s32);

extern void prompt_bar_set_texts (s32, s32, s32, s32);

extern void prompt_bar_set_text_offsets (s32, f32, f32, f32, f32, f32, f32);

extern void prompt_bar_set_spacing (s32, f32);

extern int screen_adjust_menu_update (s32, s32);

extern s32 g_screen_adjust_prompt_data __attribute__ ((sda));

/* Sets up the screen-adjust menu: its button prompt bar, labels and position. */
void screen_adjust_menu_init (s32 self, s32 arg)
{
  s32 prompt;
  s32 allocation;
  s32 textA, textB;
  *(s32 *) self = arg;
  if (arg != 0)
    {
      allocation = ui_return_second_arg (16, pool_alloc_cell (arg, arg));
      *(s32 *) (self + 684) = allocation;
      ((s32 *) allocation)[1] = 0;
      ((s32 *) allocation)[2] = 0;
      ((s32 *) allocation)[3] = 0;
      ((s32 *) allocation)[0] = 0;
    }
  prompt = self + 8;
  ((f32 *) *(s32 *) (self + 684))[0] = 255.0f;
  ((f32 *) *(s32 *) (self + 684))[1] = 195.0f;
  prompt_bar_init (prompt, arg, &g_screen_adjust_prompt_data);
  textA = GetLocalizedString (12773);
  textB = GetLocalizedString (11598);
  prompt_bar_set_texts (prompt, textA, textB, GetLocalizedString (11599));
  prompt_bar_set_text_offsets (prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
  prompt_bar_set_spacing (prompt, 0.65f);
  *(s32 *) (self + 680) = 0;
  *(s32 *) (prompt + 668) = 0;
  screen_adjust_menu_update (self, 0);
}
