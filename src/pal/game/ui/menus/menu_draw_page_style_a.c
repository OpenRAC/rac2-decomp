#include "include_asm.h"
#include "names.h"
extern void SetupGifPaging(long);
extern void DoGifPaging(void);
unsigned long long gadgets_page_draw(void);
extern void resident_gadget_screen_draw(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws a menu page of the first style between SetupGifPaging and DoGifPaging (PAL). */
unsigned long long gadgets_page_draw_pal(void)
{
  SetupGifPaging(0);
  resident_gadget_screen_draw();
  DoGifPaging();
  return 0;
}
