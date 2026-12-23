typedef signed int s32;
typedef float f32;
#include "include_asm.h"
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

/* Sets up the popup: allocates its position cell, builds the prompt bar and label, and hides the texts (PAL version). */
void popup_init_pal (s32 self, s32 pool)
{
  s32 cell;
  *(s32 *) self = pool;
  if (pool != 0)
    {
      cell = func_00336DA8_2 (16, func_00336E40_2 (pool, pool));
      *(s32 *) (self + 804) = cell;
      ((s32 *) cell)[1] = 0;
      ((s32 *) cell)[2] = 0;
      ((s32 *) cell)[3] = 0;
      ((s32 *) cell)[0] = 0;
    }
  ((f32 *) *(s32 *) (self + 804))[0] = 256.0f;
  ((f32 *) *(s32 *) (self + 804))[1] = 212.0f;
  *(s32 *) (self + 808) = 0;
  func_0033ABD8_2 (self + 8, pool, &g_popup_layout_data);
  func_0033B030_2 (self + 8, 64.0f, -164.0f, 10.0f, 136.0f, 10.0f, 99.0f);
  object_init_derived_arrays (self + 728, g_popup_derived_arrays, pool);
  cell = func_00335E20_2 (self + 728);
  *(s32 *) cell = 0x70FFFEED;
  object_set_helper_result (self + 728, g_popup_resource_table + 0x8710, 214);
  popup_init_texts_hidden (self);
  *(s32 *) (self + 816) = 0;
}

extern int g_menu_input_flags[4];
extern int g_popup_label_y_offsets[4] __attribute__((sda));
extern int g_popup_label_x_offset __attribute__((sda));
extern int g_popup_row_spacing __attribute__((sda));
extern void mem_store_two_floats_through_cell(char *, float, float);
extern void prompt_bar_update(char *);
extern int func_002A9588_1(int, int, int, int, int);
extern void *object_get_fourth_field(char *);
extern void func_00335E38_3(char *, float, float, float, float);

/* Moves the popup prompt bar and label to the popup position, and updates the label colour (PAL version). */
int popup_update_position_pal(char *popup)
{
    char *prompt_bar = popup + 8;
    char *label;
    void *color_ptr;
    float x;
    float y;

    mem_store_two_floats_through_cell(prompt_bar, ((float *)(*(int *)(popup + 804)))[0], ((float *)(*(int *)(popup + 804)))[1]);
    prompt_bar_update(prompt_bar);
    if (g_menu_input_flags[0] & 0x5000)
        func_002A9588_1(0, 0, 1, 0, 1);
    label = popup + 728;
    color_ptr = object_get_fourth_field(label);
    *(int *)color_ptr = func_002A9588_1(0x60442D00, 0x70FFFEED, 20, 0, 0);
    x = ((float *)(*(int *)(popup + 804)))[0] + (float)g_popup_label_x_offset;
    y = ((float *)(*(int *)(popup + 804)))[1]
        + (float)(*(int *)(popup + 808) * g_popup_row_spacing);
    y = y + (float)g_popup_label_y_offsets[0];
    func_00335E38_3(label, x, y, 0.0f, 0.0f);
    return 0;
}
