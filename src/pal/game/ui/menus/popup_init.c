#include "common.h"
#include "structs/pad.h"
#include "structs/ui_pal.h"
#include "game/particles.h"
#include "game/ui.h"


extern void *pool_alloc_cell (s32, s32);
extern void prompt_bar_init_pal (s32, s32, const void *);
extern void prompt_bar_set_text_offsets_pal (s32, f32, f32, f32, f32, f32, f32);
extern void popup_init_texts_hidden (s32);
extern char g_circle_menu_icon_data_l04[];
extern UiState *g_ui_l04;
extern s32 g_popup_layout_data __attribute__ ((sda));

/* Sets up the popup: allocates its position cell, builds the prompt bar and label, and hides the texts (PAL version). */
void popup_init_pal (UiPopup *popup, UiPool *parent)
{
  s32 cell;
  popup->pool = parent;
  if (parent != 0)
    {
      cell = ui_use_cell (16, pool_alloc_cell (parent, parent));
      popup->position = cell;
      ((s32 *) cell)[1] = 0;
      ((s32 *) cell)[2] = 0;
      ((s32 *) cell)[3] = 0;
      ((s32 *) cell)[0] = 0;
    }
  ((f32 *) (s32)popup->position)[0] = 256.0f;
  ((f32 *) (s32)popup->position)[1] = 212.0f;
  popup->row = 0;
  prompt_bar_init_pal (&popup->prompts, parent, &g_popup_layout_data);
  prompt_bar_set_text_offsets_pal (&popup->prompts, 64.0f, -164.0f, 10.0f, 136.0f, 10.0f, 99.0f);
  sprite_init (&popup->highlight, g_circle_menu_icon_data_l04, parent);
  cell = widget_get_colors (&popup->highlight);
  *(s32 *) cell = 0x70FFFEED;
  sprite_set_image (&popup->highlight, (int)g_ui_l04->images, 214);
  popup_init_texts_hidden (popup);
  popup->flag = 0;
}

extern int g_popup_label_y_offsets[4] __attribute__((sda));
extern int g_popup_label_x_offset __attribute__((sda));
extern int g_popup_row_spacing __attribute__((sda));
extern void prompt_bar_set_position_l00(char *, float, float);
extern int math_ping_pong_blend_values_pal(int, int, int, int, int);

/* Moves the popup prompt bar and label to the popup position, and updates the label colour (PAL version). */
int popup_update_position_pal(UiPopup *popup)
{
    UiPromptBar *box = &popup->prompts;
    UiSprite *label;
    void *colorSlot;
    float labelX;
    float labelY;

    prompt_bar_set_position_l00(box, ((float *)((int)popup->position))[0], ((float *)((int)popup->position))[1]);
    prompt_bar_update(box);
    if (g_pad_state.pressed_unmasked & (PAD_UP | PAD_DOWN))
        math_ping_pong_blend_values_pal(0, 0, 1, 0, 1);
    label = &popup->highlight;
    colorSlot = widget_get_colors(label);
    *(int *)colorSlot = math_ping_pong_blend_values_pal(0x60442D00, 0x70FFFEED, 20, 0, 0);
    labelX = ((float *)((int)popup->position))[0] + (float)g_popup_label_x_offset;
    labelY = ((float *)((int)popup->position))[1]
        + (float)(popup->row * g_popup_row_spacing);
    labelY = labelY + (float)g_popup_label_y_offsets[0];
    widget_set_position(label, labelX, labelY, 0.0f, 0.0f);
    return 0;
}
