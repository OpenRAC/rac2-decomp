#include "common.h"
#include "structs/ui_pal.h"

extern int snd_play_from_global_bank(int, int, void *);
static inline void WrapLow(int *index, int last)
{
    if (*index < 0)
        *index = last;
}

/* Moves the list selection up or down on pad input, skipping empty entries, and returns 1 when the selected entry is confirmed. (PAL) */
void *option_list_update_pal(UiOptionList *object, int flags)
{
    int direction = 0;
    int last;
    int original;

    if (flags & 0x1000) {
        direction = -1;
    } else if (flags & 0x4000) {
        direction = 1;
    } else if (flags & 0x40) {
        if ((void *)object->enabled[object->selected] != 0)
            return 1;
    }
    if (direction != 0) {
        original = object->selected;
        snd_play_from_global_bank(3, 0, 0);
        last = object->count - 1;
        do {
            int index = object->selected + direction;
            int wrapped;
            if (last < index)
                index = 0;
            wrapped = index;
            WrapLow(&wrapped, last);
            object->selected = wrapped;
        } while ((void *)object->enabled[object->selected] == 0 && original != object->selected);
    }
    return 0;
}
