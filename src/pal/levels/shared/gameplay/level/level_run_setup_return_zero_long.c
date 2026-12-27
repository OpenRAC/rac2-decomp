#include "common.h"
#include "game/gameplay.h"

unsigned long long gadgets_page_draw_l00(void);
extern void SetupGifPaging(long);

/* Draws the gadgets page of the menu. */
unsigned long long gadgets_page_draw_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_gadget_screen_l00();
  DoGifPaging();
  return 0;
}
