#include "common.h"
#include "structs/moby.h"

extern void FastVecAdd(char *, char *, char *);
extern float IntToFloat(int);
extern int FastTweenColor(int, int, float);
extern int g_streak_fade_start __attribute__((sda));
extern int g_streak_fade_end __attribute__((sda));
extern int g_streak_color_a __attribute__((sda));
extern int g_streak_color_b __attribute__((sda));
extern int g_streak_color_c __attribute__((sda));
/* Steps the streak effect each frame: moves its trail points and fades its brightness as the timer runs down. */
void streak_effect_update(Moby *moby)
{
    char *pvars = moby->pvars;
    int j;
    char *column;
    if (*(short *)(pvars + 0x12)) {
        (*(short *)(pvars + 0x12))--;
        {
            int i;
            for (i = 0; i < 23; i++)
                FastVecAdd(pvars + 0x60 + i * 16, pvars + 0x60 + i * 16, pvars + 0x260 + i * 16);
        }
        {
            int i = 0;
            do {
                int next = i + 1;
                char *column_base;
                column = (char *)(i * 16 + (int)pvars);
                j = 2;
                column_base = column;
                do {
                    column += 0x460;
                } while (0);
                for (; j >= 0; j--) {
                    char *b = column_base + 0x560 + (2 - j) * 64;
                    char *a = column + (2 - j) * 64;
                    FastVecAdd(a, a, b);
                }
                i = next;
            } while (i < 4.0f);
        }
        {
            int i;
            for (i = 0; i < 4; i++) {
                unsigned char *point_indices = (unsigned char *)pvars + 0x18;
                column = (char *)(point_indices[i] * 16 + (int)pvars) + 0x20;
                qcopy(pvars + 0x420 + i * 16, column);
            }
        }
    }
    if (*(short *)(pvars + 0x12) > g_streak_fade_start) {
        float a = IntToFloat(*(short *)(pvars + 0x12) - g_streak_fade_start);
        float b = IntToFloat(*(int *)(pvars + 0x620) - g_streak_fade_start);
        *(int *)(pvars + 0x14) = FastTweenColor(g_streak_color_b, g_streak_color_a, a / b);
    } else if (*(short *)(pvars + 0x12) > g_streak_fade_end) {
        float a = IntToFloat(*(short *)(pvars + 0x12) - g_streak_fade_end);
        float b = IntToFloat(g_streak_fade_start - g_streak_fade_end);
        *(int *)(pvars + 0x14) = FastTweenColor(g_streak_color_c, g_streak_color_b, a / b);
    } else *(int *)(pvars + 0x14) = 0;
}
