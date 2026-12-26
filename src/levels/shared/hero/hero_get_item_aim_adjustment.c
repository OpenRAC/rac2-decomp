#include "common.h"
extern float g_item_aim_angle;
/* Uses the level's existing kind table to choose a vertical adjustment. */
/* Says whether an item kind needs an aim tweak, and gives the up or down angle for it. */
int hero_get_item_aim_adjustment(int kind, float *out)
{
    *out = 0.0f;
    switch (kind) {
    case 55:
            *out = -0.9599311947822571f;
            return 1;
    case 49:
    case 50:
    case 71:
    case 72:
    case 77:
    case 89:
    case 102:
    case 103:
        yes:
            return 1;
    case 28:
    case 29:
    case 31:
            if (g_item_aim_angle > 25.0f) *out = -1.3089970350265503f;
            goto yes;
    default:
            return 0;
    }
}
