#include "common.h"

extern void text_draw_medium(int a, int b, long c, void *d, int e);
extern void gfx_enable_screen_flag(void);
extern void DoGifPaging(void);

/* Draws five text labels in a column, sized to the widest one. */
int map_page_buttons_draw_pal(int *object)
{
    int maxWidth;
    int width;
    int xPos;
    int rowStep;
    int yPos;

    VU1_addGSregister(66, 68);
    VU1_addGSregister(71, 11);
    SetupGifPaging(0);
    maxWidth = text_measure_width_medium(GetLocalizedString(2926), -1);
    width = text_measure_width_medium(GetLocalizedString(2938), -1);
    if (width >= maxWidth)
        maxWidth = width;
    if (*(int *)0x1A7A78 != 0) {
        width = text_measure_width_medium(GetLocalizedString(2927), -1);
        if (width >= maxWidth)
            maxWidth = width;
    }
    width = text_measure_width_medium(GetLocalizedString(2939), -1);
    if (width >= maxWidth)
        maxWidth = width;
    width = text_measure_width_medium(GetLocalizedString(2940), -1);
    if (width >= maxWidth)
        maxWidth = width;
    width = text_measure_width_medium(GetLocalizedString(2912), -1);
    if (width >= maxWidth)
        maxWidth = width;
    xPos = (object[8] - maxWidth) >> 1;
    if (xPos <= 1)
        xPos = 2;
    rowStep = object[9] / (*(int *)0x1A7A78 != 0 ? 7 : 6);
    gfx_disable_screen_flag();
    yPos = rowStep - 6;
    text_draw_medium(xPos, yPos, 0x80FFA888L, GetLocalizedString(2926), -1);
    yPos += rowStep;
    text_draw_medium(xPos, yPos, 0x80FFA888L, GetLocalizedString(2938), -1);
    yPos += rowStep;
    text_draw_medium(xPos, yPos, 0x80FFA888L, GetLocalizedString(2939), -1);
    yPos += rowStep;
    text_draw_medium(xPos, yPos, 0x80FFA888L, GetLocalizedString(2940), -1);
    yPos += rowStep;
    text_draw_medium(xPos, yPos, 0x80FFA888L, GetLocalizedString(2912), -1);
    gfx_enable_screen_flag();
    DoGifPaging();
    return 2;
}
