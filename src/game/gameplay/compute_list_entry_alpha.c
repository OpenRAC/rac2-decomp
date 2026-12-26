#include "common.h"
#include "structs/ui.h"

/* List-entry alpha falls off with scaled distance from the upper bound. */
extern double __extendsfdf2(float);
extern int __cmpdf2(double, double);
extern double __subdf3(double, double);
extern double __muldf3(double, double);
extern float __truncdfsf2(double);

/* Returns the alpha (0 to 255) of a list entry, fading with its scaled vertical distance from
   the full-strength position towards the fade edge, and capped at the given maximum. */
int item_list_get_alpha(UiItemList *unused, int max_alpha, float fade_edge, float entry_y, float full_y, float distance_scale)
{
    double distance = __extendsfdf2(full_y - entry_y);
    float scaled;
    float ratio;
    double value;
    int result;

    if (__cmpdf2(distance, 0.0) < 0)
        distance = __subdf3(0.0, distance);
    scaled = __truncdfsf2(__muldf3(distance, __extendsfdf2(distance_scale)));

    ratio = full_y - fade_edge;
    if (ratio < scaled)
        scaled = ratio;
    value = __extendsfdf2(scaled / ratio);
    if (__cmpdf2(value, 0.0) < 0)
        value = __subdf3(0.0, value);
    ratio = __truncdfsf2(value);

    scaled = (1.0f - ratio) * 255.0f;
    result = (int)scaled;
    return max_alpha < result ? max_alpha : result;
}

