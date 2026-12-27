#include "common.h"
#include "game/gameplay.h"
#include "game/ui.h"
extern void SetupGifPaging(long);
unsigned long long gadgets_page_draw(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws the gadgets page of the menu. */
unsigned long long gadgets_page_draw_pal(void)
{
  SetupGifPaging(0);
  ui_draw_gadget_screen();
  DoGifPaging();
  return 0;
}
