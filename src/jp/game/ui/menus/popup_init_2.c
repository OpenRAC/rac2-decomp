#include "common.h"
#include "structs/ui_kr.h"
#include "game/particles.h"
#include "game/ui.h"

extern void prompt_bar_init_jp(struct UiPromptBar *object, struct UiPool *owner, void *list);
extern void prompt_bar_set_text_offsets_jp(struct UiPromptBar *bar, float text_aX, float text_aY, float text_bX,
    float text_bY, float text_cX, float text_cY);
extern void *pool_alloc_cell (s32, s32);
extern void popup_init_texts_hidden_jp (s32);

extern char g_circle_menu_icon_data_l04[];

extern UiState *g_ui_l04;

extern s32 g_popup_layout_data __attribute__ ((sda));

/* Sets up a small pop-up message box at the lower middle of the screen with its title text. */
void popup_init_jp (UiPopup *popup, UiPool *parent)
{
  s32 cell;
  popup->pool = parent;
  if (parent != 0)
    {
      cell = ui_use_cell (16, pool_alloc_cell (parent, parent));
      *(s32 *)&popup->position = cell;
      ((s32 *) cell)[1] = 0;
      ((s32 *) cell)[2] = 0;
      ((s32 *) cell)[3] = 0;
      ((s32 *) cell)[0] = 0;
    }
  ((f32 *) (s32)popup->position)[0] = 256.0f;
  ((f32 *) (s32)popup->position)[1] = 212.0f;
  popup->row = 0;
  prompt_bar_init_jp (&popup->prompts, parent, &g_popup_layout_data);
  prompt_bar_set_text_offsets_jp (&popup->prompts, 64.0f, -164.0f, 10.0f, 136.0f, 10.0f, 99.0f);
  sprite_init (&popup->highlight, g_circle_menu_icon_data_l04, parent);
  cell = widget_get_colors (&popup->highlight);
  *(s32 *) cell = 0x70FFFEED;
  sprite_set_image (&popup->highlight, g_ui_l04->images, 214);
  popup_init_texts_hidden_jp (popup);
  popup->flag = 0;
}
