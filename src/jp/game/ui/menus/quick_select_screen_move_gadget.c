#include "common.h"
#include "structs/hud.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "game/ui.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/moby.h"
#include "globals/d001fce0.h"

/* Sets words 20 and 21 of an item grid descriptor to their defaults, 0 and 1. */
static __inline__ void initDescriptor_340498(int *f) { f[20] = 0; f[21] = 1; }

/* the table, in the memory a program replaces from 0x1A7C80 on: every program has
   its own copy of it at that address */
extern D001fce0 D_001FCE0[];
extern void quick_select_screen_add_item(UiQuickSelectScreen *, D001fce0 *, int);

/* Moves the selection of a menu's table: the buttons 0x1000 and 0x4000 move the page,
   0x8000 and 0x2000 the column and 0x40 asks for the entry's value, which is then kept
   in the state. The page moves compare against a variable, so that the compiler keeps
   the -1 in a register, as the retail code does. */
/* Handles the d-pad and the confirm button on the item page of the menu. */
void quick_select_screen_move_gadget_jp(UiQuickSelectScreen *state, unsigned int buttons)
{
    if (buttons & 0x1000) {
        int v = state->row - 1;
        int lower = -1;
        v = (v > lower) ? v : 1;
        state->row = state->column ? v : 0;
        snd_play_from_global_bank(3, 0, 0);
    } else if (buttons & 0x4000) {
        int v = state->row + 1;
        v = (v > 1) ? 0 : v;
        state->row = state->column ? v : 0;
        snd_play_from_global_bank(3, 0, 0);
    } else if (buttons & 0x8000) {
        state->column = state->column - 1;
        snd_play_from_global_bank(3, 0, 0);
        if (state->column < 0 || (state->column == 0 && state->row == 1)) {
            state->column = 3;
            state->row += 4;
            state->selected = 0;
        }
    } else if (buttons & 0x2000) {
        state->column = state->column + 1;
        snd_play_from_global_bank(3, 0, 0);
        if (state->column >= 3) {
            state->column = 0;
            state->row += 4;
            state->selected = 0;
        }
    } else if (buttons & 0x60) {
        quick_select_screen_add_item(state, D_001FCE0, 3);
    }
    state->in_ring = D_001FCE0[state->column + 3 * state->row].item;
}
