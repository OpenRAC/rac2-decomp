#include "common.h"
#include "structs/ui_pal.h"
#include "game/audio.h"

static inline void WrapLow(int *index, int last)
{
    if (*index < 0)
        *index = last;
}

/* Moves the list selection up or down on pad input, skipping empty entries, and returns 1 when the selected entry is confirmed. (PAL) */
void *option_list_update_pal(UiOptionList *menu, int buttons)
{
    int direction = 0;
    int last;
    int start_selection;

    if (buttons & 0x1000) {
        direction = -1;
    } else if (buttons & 0x4000) {
        direction = 1;
    } else if (buttons & 0x40) {
        if ((void *)menu->enabled[menu->selected] != 0)
            return 1;
    }
    if (direction != 0) {
        start_selection = menu->selected;
        snd_play_from_global_bank(3, 0, 0);
        last = menu->count - 1;
        do {
            int index = menu->selected + direction;
            int wrapped;
            if (last < index)
                index = 0;
            wrapped = index;
            WrapLow(&wrapped, last);
            menu->selected = wrapped;
        } while ((void *)menu->enabled[menu->selected] == 0 && start_selection != menu->selected);
    }
    return 0;
}
