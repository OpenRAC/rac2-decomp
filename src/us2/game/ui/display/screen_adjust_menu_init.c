typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#include "include_asm.h"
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

/* Sets up the screen adjust menu: prompt bar and texts. */
void screen_adjust_menu_init_us2 (s32 self, s32 arg)
{
  s32 bar;
  s32 state;
  s32 text, second_text;
  *(s32 *) self = arg;
  if (arg != 0)
    {
      state = ui_return_second_arg (16, pool_alloc_cell (arg, arg));
      *(s32 *) (self + 732) = state;
      ((s32 *) state)[1] = 0;
      ((s32 *) state)[2] = 0;
      ((s32 *) state)[3] = 0;
      ((s32 *) state)[0] = 0;
    }
  bar = self + 8;
  ((f32 *) *(s32 *) (self + 732))[0] = 255.0f;
  ((f32 *) *(s32 *) (self + 732))[1] = 195.0f;
  prompt_bar_init (bar, arg, &g_screen_adjust_prompt_data);
  text = GetLocalizedString (12411);
  second_text = GetLocalizedString (11236);
  prompt_bar_set_texts (bar, text, second_text, GetLocalizedString (11237));
  prompt_bar_set_text_offsets (bar, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 125.0f);
  prompt_bar_set_spacing (bar, 0.65f);
  *(s32 *) (self + 728) = 0;
  *(s32 *) (bar + 716) = 0;
  screen_adjust_menu_update (self, 0);
}

extern f32 g_four_option_prompt_data[2] __attribute__((sda));
extern void *func_00336E40_3(void *);
extern void *func_00336DA8_3(s32, void *);
extern void func_0033ABD8_3(u8 *, void *, f32 *);
extern char *func_00288FB8_2(s32);
extern void func_0033B050_2(u8 *, void *, void *, void *);
extern void func_0033B030_3(u8 *, f32, f32, f32, f32, f32, f32);
extern void func_0033B0A8_2(u8 *, f32);
extern int UpdateFourOptionMenuInput(u8 *, s32);

/* Sets up the four option menu: prompt bar, texts and widgets. */
void four_option_menu_init_us2(u8 *self, void *arg) {
    u8 *sub;
    void *first, *second, *third;
    *(void **)self = arg;
    if (arg != 0) {
        void *t = func_00336E40_3(arg);
        void *p = func_00336DA8_3(16, t);
        *(void **)(self + 732) = p;
        ((s32 *)p)[1] = 0;
        ((s32 *)p)[2] = 0;
        ((s32 *)p)[3] = 0;
        ((s32 *)p)[0] = 0;
    }
    sub = self + 8;
    ((f32 *)*(void **)(self + 732))[0] = 255.0f;
    ((f32 *)*(void **)(self + 732))[1] = 195.0f;
    func_0033ABD8_3(sub, arg, g_four_option_prompt_data);
    first = func_00288FB8_2(11310);
    second = func_00288FB8_2(11236);
    third = func_00288FB8_2(11237);
    func_0033B050_2(sub, first, second, third);
    func_0033B030_3(sub, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    func_0033B0A8_2(sub, 0.65f);
    *(s32 *)(self + 728) = 0;
    UpdateFourOptionMenuInput(self, 0);
}

extern f32 g_prompt_menu_data[2] __attribute__((sda));
extern void *func_00336E40_1(void *);
extern void *func_00336DA8_1(s32, void *);
extern void func_0033ABD8_1(u8 *, void *, f32 *);
extern char *func_00288FB8_1(s32);
extern void func_0033B050_1(u8 *, void *, void *, void *);
extern void func_0033B030_1(u8 *, f32, f32, f32, f32, f32, f32);
extern void func_0033B0A8_1(u8 *, f32);
extern int menu_handle_page_input_a(u8 *, s32);

/* Sets up the prompt menu: prompt bar and texts. */
void prompt_menu_init_us2(u8 *self, void *arg) {
    u8 *sub;
    void *first, *second, *third;
    *(void **)self = arg;
    if (arg != 0) {
        void *t = func_00336E40_1(arg);
        void *p = func_00336DA8_1(16, t);
        *(void **)(self + 732) = p;
        ((s32 *)p)[1] = 0;
        ((s32 *)p)[2] = 0;
        ((s32 *)p)[3] = 0;
        ((s32 *)p)[0] = 0;
    }
    sub = self + 8;
    ((f32 *)*(void **)(self + 732))[0] = 255.0f;
    ((f32 *)*(void **)(self + 732))[1] = 195.0f;
    func_0033ABD8_1(sub, arg, g_prompt_menu_data);
    first = func_00288FB8_1(11305);
    second = func_00288FB8_1(11236);
    third = func_00288FB8_1(11237);
    func_0033B050_1(sub, first, second, third);
    func_0033B030_1(sub, 0.0f, -143.0f, 0.0f, 114.0f, 0.0f, 140.0f);
    func_0033B0A8_1(sub, 0.2f);
    *(s32 *)(self + 728) = 0;
    menu_handle_page_input_a(self, 0);
}
