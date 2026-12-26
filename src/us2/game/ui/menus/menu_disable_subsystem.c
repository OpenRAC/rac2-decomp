#include "common.h"
#include "structs/ui_us2.h"
#include "game/gameplay.h"
#include "game/text.h"

extern UiState *g_ui[] __attribute__((sda));
extern void popup_set_box_value(void *, int);
extern UiState *g_ui[] __attribute__((sda));
extern void popup_set_box_value(void *, int);
extern void SetupGifPaging(long);

/* Tells the sound or menu system to turn off, then returns 0. */
int menu_disable_subsystem_us2(void) {
    if (g_ui[0] != 0)
        popup_set_box_value(&g_ui[0]->popup, 0);
    return 0;
}

/* Tells the sound or menu system to turn on, then returns 0. */
int menu_enable_subsystem_us2(void) {
    if (g_ui[0] != 0)
        popup_set_box_value(&g_ui[0]->popup, 1);
    return 0;
}

/* save_question_buttons_draw_us2, a v2.00 copy of save_question_buttons_draw: the same two draw calls with string ids 12744
   and 12740, bracketed by SetupGifPaging(0) and DoGifPaging(). */
/* Draws two small text labels on either side of a menu item. Returns 0. */
int save_question_buttons_draw_us2 (int *item)
{
  int center_x;
  int half_width;
  int left_x;
  int right_x;
  int text;

  SetupGifPaging (0);
  center_x = item[6];
  half_width = item[8] >> 1;
  left_x = center_x - half_width;
  right_x = center_x + half_width;

  text = GetLocalizedString (12744);
  text_draw_medium (left_x, item[7], (long) 0x80f0f0f0, text, -1);
  text = GetLocalizedString (12740);
  text_draw_right_aligned_medium (right_x, item[7], (long) 0x80f0f0f0, text, -1);
  DoGifPaging ();
  return 0;
}
