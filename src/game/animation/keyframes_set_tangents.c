#include "common.h"
#include "structs/ui.h"

typedef struct { float a[3]; float b[3]; } KeyframesTangentsPair;
/* Stores a start and an end value for one slot of an animation object. */
void keyframes_set_tangents(UiKeyframes *widget, int index, float first, float second) {
    KeyframesTangentsPair *pairs = (KeyframesTangentsPair *)widget;
    pairs->a[index] = first;
    pairs->b[index] = second;
}
