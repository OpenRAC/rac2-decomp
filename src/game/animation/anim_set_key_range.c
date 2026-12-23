#include "names.h"
typedef struct { float a[3]; float b[3]; } Pair;
/* Stores a start and an end value for one slot of an animation object. */
void anim_set_key_range(char *widget, int index, float first, float second) {
    Pair *pairs = (Pair *)widget;
    pairs->a[index] = first;
    pairs->b[index] = second;
}
