#include "common.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/ui.h"


extern void *pool_alloc_cell (s32, s32);
extern void prompt_bar_init_pal (s32, s32, const void *);
extern void prompt_bar_set_text_offsets_pal (s32, f32, f32, f32, f32, f32, f32);
extern void popup_init_texts_hidden (s32);
extern char g_popup_derived_arrays[];
extern s32 g_popup_resource_table;
extern s32 g_popup_layout_data __attribute__ ((sda));

/* Sets up the popup: allocates its position cell, builds the prompt bar and label, and hides the texts (PAL version). */
void popup_init_pal (UiPopup *self, UiPool *pool)
{
  s32 cell;
  *(s32 *)&self->pool = pool;
  if (pool != 0)
    {
      cell = ui_use_cell (16, pool_alloc_cell (pool, pool));
      *(s32 *)&self->position = cell;
      ((s32 *) cell)[1] = 0;
      ((s32 *) cell)[2] = 0;
      ((s32 *) cell)[3] = 0;
      ((s32 *) cell)[0] = 0;
    }
  ((f32 *) (s32)self->position)[0] = 256.0f;
  ((f32 *) (s32)self->position)[1] = 212.0f;
  self->row = 0;
  prompt_bar_init_pal (&self->prompts, pool, &g_popup_layout_data);
  prompt_bar_set_text_offsets_pal (&self->prompts, 64.0f, -164.0f, 10.0f, 136.0f, 10.0f, 99.0f);
  sprite_init (&self->highlight, g_popup_derived_arrays, pool);
  cell = widget_get_colors (&self->highlight);
  *(s32 *) cell = 0x70FFFEED;
  sprite_set_image (&self->highlight, g_popup_resource_table + 0x8710, 214);
  popup_init_texts_hidden (self);
  self->flag = 0;
}

extern int g_menu_input_flags[4];
extern int g_popup_label_y_offsets[4] __attribute__((sda));
extern int g_popup_label_x_offset __attribute__((sda));
extern int g_popup_row_spacing __attribute__((sda));
extern void mem_store_two_floats_through_cell(char *, float, float);
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);

/* Moves the popup prompt bar and label to the popup position, and updates the label colour (PAL version). */
int popup_update_position_pal(UiPopup *popup)
{
    UiPromptBar *prompt_bar = &popup->prompts;
    UiSprite *label;
    void *color_ptr;
    float x;
    float y;

    mem_store_two_floats_through_cell(prompt_bar, ((float *)((int)popup->position))[0], ((float *)((int)popup->position))[1]);
    prompt_bar_update(prompt_bar);
    if (g_menu_input_flags[0] & 0x5000)
        math_ping_pong_blend_values_pal(0, 0, 1, 0, 1);
    label = &popup->highlight;
    color_ptr = widget_get_colors(label);
    *(int *)color_ptr = math_ping_pong_blend_values_pal(0x60442D00, 0x70FFFEED, 20, 0, 0);
    x = ((float *)((int)popup->position))[0] + (float)g_popup_label_x_offset;
    y = ((float *)((int)popup->position))[1]
        + (float)(popup->row * g_popup_row_spacing);
    y = y + (float)g_popup_label_y_offsets[0];
    widget_set_position(label, x, y, 0.0f, 0.0f);
    return 0;
}
