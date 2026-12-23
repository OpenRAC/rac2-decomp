typedef signed int s32;
typedef float f32;
#include "names.h"




extern void *func_00336E40_2 (s32, s32);

extern void *func_00336DA8_2 (s32, s32);

extern void func_0033ABD8_2 (s32, s32, const void *);

extern void func_0033B030_2 (s32, f32, f32, f32, f32, f32, f32);

extern void object_init_derived_arrays (s32, const void *, s32);

extern int *func_00335E20_2 (s32);

extern void object_set_helper_result (s32, const void *, s32);

extern void popup_init_texts_hidden (s32);

extern char g_popup_derived_arrays[];

extern s32 g_popup_resource_table;

extern s32 g_popup_layout_data __attribute__ ((sda));

/* Sets up a small pop-up message box at the lower middle of the screen with its title text. */
void popup_init (s32 popup, s32 parent)
{
  s32 cell;
  *(s32 *) popup = parent;
  if (parent != 0)
    {
      cell = func_00336DA8_2 (16, func_00336E40_2 (parent, parent));
      *(s32 *) (popup + 756) = cell;
      ((s32 *) cell)[1] = 0;
      ((s32 *) cell)[2] = 0;
      ((s32 *) cell)[3] = 0;
      ((s32 *) cell)[0] = 0;
    }
  ((f32 *) *(s32 *) (popup + 756))[0] = 256.0f;
  ((f32 *) *(s32 *) (popup + 756))[1] = 212.0f;
  *(s32 *) (popup + 760) = 0;
  func_0033ABD8_2 (popup + 8, parent, &g_popup_layout_data);
  func_0033B030_2 (popup + 8, 64.0f, -164.0f, 10.0f, 136.0f, 10.0f, 99.0f);
  object_init_derived_arrays (popup + 680, g_popup_derived_arrays, parent);
  cell = func_00335E20_2 (popup + 680);
  *(s32 *) cell = 0x70FFFEED;
  object_set_helper_result (popup + 680, g_popup_resource_table + 0x8710, 214);
  popup_init_texts_hidden (popup);
  *(s32 *) (popup + 768) = 0;
}
