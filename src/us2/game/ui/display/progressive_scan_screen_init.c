#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"


extern char *GetLocalizedString (s32);
extern s32 g_progressive_scan_screen_prompt_data __attribute__ ((sda));

/* Sets up the screen adjust menu: prompt bar and texts. */
void progressive_scan_screen_init_us2 (UiToggleScreen *self, UiPool *arg)
{
  UiPromptBar *bar;
  s32 state;
  s32 text, second_text;
  *(s32 *)&self->pool = arg;
  if (arg != 0)
    {
      state = ui_use_cell (16, pool_alloc_cell (arg, arg));
      self->position = state;
      ((s32 *) state)[1] = 0;
      ((s32 *) state)[2] = 0;
      ((s32 *) state)[3] = 0;
      ((s32 *) state)[0] = 0;
    }
  bar = &self->prompts;
  ((f32 *) (s32)self->position)[0] = 255.0f;
  ((f32 *) (s32)self->position)[1] = 195.0f;
  prompt_bar_init (bar, arg, &g_progressive_scan_screen_prompt_data);
  text = GetLocalizedString (12411);
  second_text = GetLocalizedString (11236);
  prompt_bar_set_texts (bar, text, second_text, GetLocalizedString (11237));
  prompt_bar_set_text_offsets (bar, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 125.0f);
  prompt_bar_set_spacing (bar, 0.65f);
  self->selected = 0;
  bar->unk_29C = 0;
  progressive_scan_screen_update (self, 0);
}

extern f32 g_camera_screen_prompt_data[2] __attribute__((sda));
extern void prompt_bar_set_text_offsets_us2(u8 *, f32, f32, f32, f32, f32, f32);
extern void prompt_bar_set_spacing_us2(u8 *, f32);

/* Sets up the four option menu: prompt bar, texts and widgets. */
void camera_screen_init_us2(UiToggleScreen *self, UiPool *arg) {
    UiPromptBar *sub;
    void *first, *second, *third;
    *(s32 *)&self->pool = arg;
    if (arg != 0) {
        void *t = pool_alloc_cell(arg);
        void *p = ui_use_cell(16, t);
        self->position = p;
        ((s32 *)p)[1] = 0;
        ((s32 *)p)[2] = 0;
        ((s32 *)p)[3] = 0;
        ((s32 *)p)[0] = 0;
    }
    sub = &self->prompts;
    ((f32 *)(void *)self->position)[0] = 255.0f;
    ((f32 *)(void *)self->position)[1] = 195.0f;
    prompt_bar_init_us2(sub, arg, g_camera_screen_prompt_data);
    first = GetLocalizedString(11310);
    second = GetLocalizedString(11236);
    third = GetLocalizedString(11237);
    prompt_bar_set_texts_us2(sub, first, second, third);
    prompt_bar_set_text_offsets_us2(sub, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(sub, 0.65f);
    self->selected = 0;
    UpdateFourOptionMenuInput(self, 0);
}

extern f32 g_prompt_menu_data[2] __attribute__((sda));
extern void *pool_alloc_cell(void *);
extern void prompt_bar_init_us2(u8 *, void *, f32 *);
extern void prompt_bar_set_texts_us2(u8 *, void *, void *, void *);
extern int menu_handle_page_input_a(u8 *, s32);

/* Sets up the prompt menu: prompt bar and texts. */
void helpdesk_screen_init_us2(UiToggleScreen *self, UiPool *arg) {
    UiPromptBar *sub;
    void *first, *second, *third;
    *(s32 *)&self->pool = arg;
    if (arg != 0) {
        void *t = pool_alloc_cell(arg);
        void *p = ui_use_cell(16, t);
        self->position = p;
        ((s32 *)p)[1] = 0;
        ((s32 *)p)[2] = 0;
        ((s32 *)p)[3] = 0;
        ((s32 *)p)[0] = 0;
    }
    sub = &self->prompts;
    ((f32 *)(void *)self->position)[0] = 255.0f;
    ((f32 *)(void *)self->position)[1] = 195.0f;
    prompt_bar_init_us2(sub, arg, g_prompt_menu_data);
    first = GetLocalizedString(11305);
    second = GetLocalizedString(11236);
    third = GetLocalizedString(11237);
    prompt_bar_set_texts_us2(sub, first, second, third);
    prompt_bar_set_text_offsets_us2(sub, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    prompt_bar_set_spacing_us2(sub, 0.2f);
    self->selected = 0;
    menu_handle_page_input_a(self, 0);
}
