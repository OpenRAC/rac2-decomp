#include "common.h"
#include "structs/ui_kr.h"
#include "game/gameplay.h"
#include "game/text.h"

extern void text_draw_small_kr(int, int y, u64 style, void *text, int length);
extern void text_draw_right_aligned_small_kr(int, int y, u64 style, void *text, int length);

extern void SetupGifPaging(long);

/* Draws two small text labels on either side of a menu item. Returns 0. */
int save_question_buttons_draw_kr (int *item)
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
  text_draw_small_kr (left_x, item[7], (long) 0x80f0f0f0, text, -1);
  text = GetLocalizedString (12740);
  text_draw_right_aligned_small_kr (right_x, item[7], (long) 0x80f0f0f0, text, -1);
  DoGifPaging ();
  return 0;
}
