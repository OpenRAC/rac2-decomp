#include "common.h"
#include "enums/text_id_us2.h"
#include "structs/ui_us2.h"
#include "game/ui.h"


extern char *GetLocalizedString (s32);
extern s32 g_progressive_scan_screen_prompt_data __attribute__ ((sda));

/* Sets up the screen adjust menu: prompt bar and texts. */
void progressive_scan_screen_init_us2 (UiToggleScreen *self, UiPool *arg)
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
  prompt_bar_init (prompt, arg, &g_progressive_scan_screen_prompt_data);
  textA = GetLocalizedString (12411);
  textB = GetLocalizedString (11236);
  prompt_bar_set_texts (prompt, textA, textB, GetLocalizedString (11237));
  prompt_bar_set_text_offsets (prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 125.0f);
  prompt_bar_set_spacing (prompt, 0.65f);
  self->selected = 0;
  prompt->unk_29C = 0;
  progressive_scan_screen_update (self, 0);
}

extern f32 g_camera_screen_prompt_data[2] __attribute__((sda));
extern void prompt_bar_set_text_offsets_us2(u8 *, f32, f32, f32, f32, f32, f32);
extern void prompt_bar_set_spacing_us2(u8 *, f32);

/* Sets up the four option menu: prompt bar, texts and widgets. */
void camera_screen_init_us2(UiToggleScreen *self, UiPool *arg) {
    UiPromptBar *prompt;
    void *textA, *textB, *textC;
    self->pool = arg;
    if (arg != 0) {
        void *owner = pool_alloc_cell(arg);
        void *allocation = ui_use_cell(16, owner);
        self->position = allocation;
        ((s32 *)allocation)[1] = 0;
        ((s32 *)allocation)[2] = 0;
        ((s32 *)allocation)[3] = 0;
        ((s32 *)allocation)[0] = 0;
    }
    prompt = &self->prompts;
    ((f32 *)self->position)[0] = 255.0f;
    ((f32 *)self->position)[1] = 195.0f;
    prompt_bar_init_us2(prompt, arg, g_camera_screen_prompt_data);
    textA = GetLocalizedString(TEXT_CAMERA);
    textB = GetLocalizedString(TEXT_TOGGLE);
    textC = GetLocalizedString(TEXT_EXIT);
    prompt_bar_set_texts_us2(prompt, textA, textB, textC);
    prompt_bar_set_text_offsets_us2(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(prompt, 0.65f);
    self->selected = 0;
    camera_screen_update(self, 0);
}

extern f32 g_prompt_menu_data[2] __attribute__((sda));
extern void *pool_alloc_cell(void *);
extern void prompt_bar_init_us2(u8 *, void *, f32 *);
extern void prompt_bar_set_texts_us2(u8 *, void *, void *, void *);
extern int helpdesk_screen_update_l00(u8 *, s32);

/* Sets up the prompt menu: prompt bar and texts. */
void helpdesk_screen_init_us2(UiToggleScreen *self, UiPool *arg) {
    UiPromptBar *prompt;
    void *textA, *textB, *textC;
    self->pool = arg;
    if (arg != 0) {
        void *owner = pool_alloc_cell(arg);
        void *allocation = ui_use_cell(16, owner);
        self->position = allocation;
        ((s32 *)allocation)[1] = 0;
        ((s32 *)allocation)[2] = 0;
        ((s32 *)allocation)[3] = 0;
        ((s32 *)allocation)[0] = 0;
    }
    prompt = &self->prompts;
    ((f32 *)self->position)[0] = 255.0f;
    ((f32 *)self->position)[1] = 195.0f;
    prompt_bar_init_us2(prompt, arg, g_prompt_menu_data);
    textA = GetLocalizedString(TEXT_HELPDESK);
    textB = GetLocalizedString(TEXT_TOGGLE);
    textC = GetLocalizedString(TEXT_EXIT);
    prompt_bar_set_texts_us2(prompt, textA, textB, textC);
    prompt_bar_set_text_offsets_us2(prompt, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(prompt, 0.2f);
    self->selected = 0;
    helpdesk_screen_update_l00(self, 0);
}
