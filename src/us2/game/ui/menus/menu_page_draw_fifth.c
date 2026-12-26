#include "include_asm.h"
#include "names.h"

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);
extern void resident_planet_screen_draw(void);

/* Draws a fifth kind of menu page between the start and end of screen drawing. */
int planet_info_draw_us2(void) {
    SetupGifPaging(0);
    resident_planet_screen_draw();
    DoGifPaging();
    return 0;
}

