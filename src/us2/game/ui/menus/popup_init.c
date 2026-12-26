#include "common.h"
#include "structs/ui_us2.h"

extern void *func_00336E40_2 (s32, s32);
extern void *func_00336DA8_2 (s32, s32);
extern void func_0033ABD8_2 (s32, s32, const void *);
extern void func_0033B030_2 (s32, f32, f32, f32, f32, f32, f32);
extern void sprite_init (s32, const void *, s32);
extern int *func_00335E20_2 (s32);
extern void sprite_set_image (s32, const void *, s32);
extern void popup_init_texts_hidden (s32);
extern char g_popup_derived_arrays[];
extern s32 g_popup_resource_table;
extern s32 g_popup_layout_data __attribute__ ((sda));

void popup_init_us2 (UiPopup *self, UiPool *arg)
{
  s32 p;
  *(s32 *)&self->pool = arg;
  if (arg != 0)
    {
      p = func_00336DA8_2 (16, func_00336E40_2 (arg, arg));
      *(s32 *)&self->position = p;
      ((s32 *) p)[1] = 0;
      ((s32 *) p)[2] = 0;
      ((s32 *) p)[3] = 0;
      ((s32 *) p)[0] = 0;
    }
  ((f32 *) (s32)self->position)[0] = 256.0f;
  ((f32 *) (s32)self->position)[1] = 212.0f;
  self->row = 0;
  func_0033ABD8_2 (&self->prompts, arg, &g_popup_layout_data);
  func_0033B030_2 (&self->prompts, 64.0f, -164.0f, 10.0f, 136.0f, 10.0f, 99.0f);
  sprite_init (&self->highlight, g_popup_derived_arrays, arg);
  p = func_00335E20_2 (&self->highlight);
  *(s32 *) p = 0x70FFFEED;
  sprite_set_image (&self->highlight, g_popup_resource_table + 0x8710, 214);
  popup_init_texts_hidden (self);
  self->flag = 0;
}

extern int g_menu_input_flags[4];
extern int g_popup_label_y_offsets[4] __attribute__((sda));
extern int g_popup_label_x_offset __attribute__((sda));
extern int g_popup_row_spacing __attribute__((sda));
extern void mem_store_two_floats_through_cell(char *, float, float);
extern void prompt_bar_update(char *);
extern int func_002A9588_1(int, int, int, int, int);
extern void *widget_get_colors(char *);
extern void func_00335E38_3(char *, float, float, float, float);

int popup_update_position_us2(UiPopup *p)
{
    UiPromptBar *a = &p->prompts;
    UiSprite *b;
    void *r;
    float x;
    float y;

    mem_store_two_floats_through_cell(a, ((float *)((int)p->position))[0], ((float *)((int)p->position))[1]);
    prompt_bar_update(a);
    if (g_menu_input_flags[0] & 0x5000)
        func_002A9588_1(0, 0, 1, 0, 1);
    b = &p->highlight;
    r = widget_get_colors(b);
    *(int *)r = func_002A9588_1(0x60442D00, 0x70FFFEED, 20, 0, 0);
    x = ((float *)((int)p->position))[0] + (float)g_popup_label_x_offset;
    y = ((float *)((int)p->position))[1]
        + (float)(p->row * g_popup_row_spacing);
    y = y + (float)g_popup_label_y_offsets[0];
    func_00335E38_3(b, x, y, 0.0f, 0.0f);
    return 0;
}
