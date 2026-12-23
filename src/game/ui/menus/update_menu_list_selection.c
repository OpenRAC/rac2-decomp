#include "names.h"
/* Menu selection stepping: up or down moves through the entries, wrapping at both ends and
   skipping empty ones. Its own unit: the low wrap goes through a pointer, so its branch only
   becomes a conditional move after the loop pass, which leaves retail's -1 inside the loop. That
   needs the jump pass after gcse gone (-frac2-gcse-unsplit-edges). The padding nop at the loop
   head follows from it. */
typedef unsigned char u8;
extern int snd_play_from_global_bank(int, int, void *);

typedef struct {
    u8 pad00[0x50];
    int selection;
    u8 pad54[8];
    void *entries[16];
    u8 pad9C[0x14];
    int count;
} SelectionMenu;

static inline void WrapLow(int *index, int last)
{
    if (*index < 0)
        *index = last;
}

/* Moves the menu selection up or down from the button mask, wrapping around and skipping empty
   entries. Returns 1 if button 0x40 (probably confirm) is pressed on a filled entry, otherwise
   0. */
void *UpdateMenuListSelection(SelectionMenu *menu, int buttons)
{
    int direction = 0;
    int last;
    int start_selection;

    if (buttons & 0x1000) {
        direction = -1;
    } else if (buttons & 0x4000) {
        direction = 1;
    } else if (buttons & 0x40) {
        if (menu->entries[menu->selection] != 0)
            return 1;
    }
    if (direction != 0) {
        start_selection = menu->selection;
        snd_play_from_global_bank(3, 0, 0);
        last = menu->count - 1;
        do {
            int index = menu->selection + direction;
            int wrapped;
            if (last < index)
                index = 0;
            wrapped = index;
            WrapLow(&wrapped, last);
            menu->selection = wrapped;
        } while (menu->entries[menu->selection] == 0 && start_selection != menu->selection);
    }
    return 0;
}
