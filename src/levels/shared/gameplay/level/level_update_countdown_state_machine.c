#include "common.h"
#include "structs/pad.h"
#include "game/gameplay.h"
/* level_update_countdown_state_machine (184 bytes, 27 levels): a small state machine. State 1 arms the
   counter from the saved word; state 2 counts it down, runs the two hooks when
   triangle_is_double_pressed says so, and otherwise advances or resets on the 0x10 pad flag.
   The empty case 0 gives retail's slti dispatch. */

extern int g_triangle_hold_state __attribute__((sda));
extern int g_triangle_hold_duration __attribute__((sda));
extern int g_triangle_hold_countdown __attribute__((sda));

/* Per-tick state machine that probably detects the button with bit 0x10 being held. State 1
   loads the countdown; state 2 counts it down and returns to idle if the button is let go, or
   goes to state 3 if it is still down when the count reaches zero. While level flag D is set, it
   clears flags E and F instead. */
void level_update_countdown_state_machine(void)
{
    switch (g_triangle_hold_state) {
    case 0:
        break;
    case 1:
        g_triangle_hold_state = 2;
        g_triangle_hold_countdown = g_triangle_hold_duration;
        break;
    case 2:
        g_triangle_hold_countdown = g_triangle_hold_countdown - 1;
        if (triangle_is_double_pressed() != 0) {
            triangle_clear_double_press();
            triangle_clear_hold();
        } else if (g_triangle_hold_countdown == 0) {
            if (g_pad_state.held & PAD_TRIANGLE)
                g_triangle_hold_state++;
            else
                g_triangle_hold_state = 0;
        } else if ((g_pad_state.held & PAD_TRIANGLE) == 0) {
            g_triangle_hold_state = 0;
        }
        break;
    }
}
