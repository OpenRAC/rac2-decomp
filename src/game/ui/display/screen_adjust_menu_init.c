#include "common.h"
#include "structs/ui.h"




extern void *pool_alloc_cell (s32, s32);

extern void *ui_use_cell (s32, s32);

extern void prompt_bar_init (s32, s32, const void *);

extern char *GetLocalizedString (s32);

extern void prompt_bar_set_texts (s32, s32, s32, s32);

extern void prompt_bar_set_text_offsets (s32, f32, f32, f32, f32, f32, f32);

extern void prompt_bar_set_spacing (s32, f32);

extern int progressive_scan_screen_update (s32, s32);

extern s32 g_progressive_scan_screen_prompt_data __attribute__ ((sda));

/* Sets up the screen-adjust menu: its button prompt bar, labels and position. */
void progressive_scan_screen_init (UiToggleScreen *self, UiPool *arg)
{
  UiPromptBar *prompt;
  s32 allocation;
  s32 textA, textB;
  *(s32 *)&self->pool = arg;
  if (arg != 0)
    {
      allocation = ui_use_cell (16, pool_alloc_cell (arg, arg));
      *(s32 *)&self->position = allocation;
      ((s32 *) allocation)[1] = 0;
      ((s32 *) allocation)[2] = 0;
      ((s32 *) allocation)[3] = 0;
      ((s32 *) allocation)[0] = 0;
    }
  prompt = &self->prompts;
  ((f32 *) (s32)self->position)[0] = 255.0f;
  ((f32 *) (s32)self->position)[1] = 195.0f;
  prompt_bar_init (prompt, arg, &g_progressive_scan_screen_prompt_data);
  textA = GetLocalizedString (12773);
  textB = GetLocalizedString (11598);
  prompt_bar_set_texts (prompt, textA, textB, GetLocalizedString (11599));
  prompt_bar_set_text_offsets (prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
  prompt_bar_set_spacing (prompt, 0.65f);
  self->selected = 0;
  prompt->unk_29C = 0;
  progressive_scan_screen_update (self, 0);
}
