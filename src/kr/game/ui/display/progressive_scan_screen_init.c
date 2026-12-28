#include "common.h"
#include "structs/ui_kr.h"
#include "game/ui.h"

extern void prompt_bar_init_kr(struct UiPromptBar *object, struct UiPool *owner, void *list);
extern void prompt_bar_set_texts_kr(struct UiPromptBar *object, unsigned int text_a, unsigned int text_b, void *text_c);
extern void prompt_bar_set_text_offsets_kr(struct UiPromptBar *bar, float text_aX, float text_aY, float text_bX,
    float text_bY, float text_cX, float text_cY);
extern void prompt_bar_set_spacing_kr(struct UiPromptBar *bar, float spacing);
extern int progressive_scan_screen_update_kr(struct UiToggleScreen *object, int mask);
extern char *GetLocalizedString (s32);
extern s32 g_progressive_scan_screen_prompt_data __attribute__ ((sda));

/* Sets up the screen adjust menu: prompt bar and texts. */
void progressive_scan_screen_init_kr (UiToggleScreen *self, UiPool *arg)
{
  UiPromptBar *prompt;
  s32 allocation;
  s32 textA, textB, textC;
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
  prompt_bar_init_kr (prompt, arg, &g_progressive_scan_screen_prompt_data);
  textA = GetLocalizedString (12603);
  textB = GetLocalizedString (11236);
  textC = GetLocalizedString (11237);
  prompt_bar_set_texts_kr (prompt, textA, textB, textC);
  prompt_bar_set_text_offsets_kr (prompt, 0.0f, -144.0f, 0.0f, 113.0f, 0.0f, 139.0f);
  prompt_bar_set_spacing_kr (prompt, 0.65f);
  self->selected = 0;
  prompt->unk_29C = 1;
  progressive_scan_screen_update_kr (self, 0);
}

extern void *pool_alloc_cell(void *);
