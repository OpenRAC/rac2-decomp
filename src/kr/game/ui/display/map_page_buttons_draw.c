#include "common.h"
#include "enums/text_id_kr.h"

extern void text_draw_small_kr(int a, int b, long c, void *d, int e);
extern void gfx_enable_screen_flag(void);
extern void DoGifPaging(void);

/* Draws five text labels in a column, sized to the widest one (a sixth when the extra flag is set). */
int map_page_buttons_draw_kr(int *object)
{
    int maxWidth;
    int width;
    int xPos;
    int rowStep;
    int yPos;

    VU1_addGSregister(66, 68);
    VU1_addGSregister(71, 11);
    SetupGifPaging(0);
    maxWidth = text_measure_width_large_2_kr(GetLocalizedString(TEXT_VIEW_MISSIONS), -1);
    width = text_measure_width_large_2_kr(GetLocalizedString(TEXT_PREVIOUS_MAP), -1);
    if (width >= maxWidth)
        maxWidth = width;
    if (*(int *)0x1A79F8 != 0) {
        width = text_measure_width_large_2_kr(GetLocalizedString(TEXT_PLAY_INFOBOT), -1);
        if (width >= maxWidth)
            maxWidth = width;
    }
    width = text_measure_width_large_2_kr(GetLocalizedString(TEXT_NEXT_MAP), -1);
    if (width >= maxWidth)
        maxWidth = width;
    width = text_measure_width_large_2_kr(GetLocalizedString(TEXT_TRACK_ZOOM), -1);
    if (width >= maxWidth)
        maxWidth = width;
    width = text_measure_width_large_2_kr(GetLocalizedString(TEXT_EXIT), -1);
    if (width >= maxWidth)
        maxWidth = width;
    xPos = (object[8] - maxWidth) >> 1;
    if (xPos <= 1)
        xPos = 2;
    rowStep = object[9] / (*(int *)0x1A79F8 != 0 ? 7 : 6);
    gfx_disable_screen_flag();
    yPos = rowStep - 6;
    text_draw_small_kr(xPos, yPos, 0x80FFA888L, GetLocalizedString(TEXT_VIEW_MISSIONS), -1);
    yPos += rowStep;
    text_draw_small_kr(xPos, yPos, 0x80FFA888L, GetLocalizedString(TEXT_PREVIOUS_MAP), -1);
    yPos += rowStep;
    text_draw_small_kr(xPos, yPos, 0x80FFA888L, GetLocalizedString(TEXT_NEXT_MAP), -1);
    yPos += rowStep;
    text_draw_small_kr(xPos, yPos, 0x80FFA888L, GetLocalizedString(TEXT_TRACK_ZOOM), -1);
    yPos += rowStep;
    text_draw_small_kr(xPos, yPos, 0x80FFA888L, GetLocalizedString(TEXT_EXIT), -1);
    gfx_enable_screen_flag();
    DoGifPaging();
    return 2;
}
