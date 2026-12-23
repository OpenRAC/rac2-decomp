#include "names.h"
/* func_L00_002FC058 (184 bytes, 27 levels): a small state machine. State 1 arms the
   counter from the saved word; state 2 counts it down, runs the two hooks when
   func_L00_002FC018 says so, and otherwise advances or resets on the 0x10 pad flag.
   The empty case 0 gives retail's slti dispatch. */
#include "common.h"

extern int g_triangle_hold_state __attribute__((sda));
extern int g_triangle_hold_duration __attribute__((sda));
extern int g_triangle_hold_countdown __attribute__((sda));
extern char g_pad_pressed_flags[];

extern int level_get_flag_d(void);
extern void level_clear_flag_e(void);
extern void level_clear_flag_f(void);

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
        if (level_get_flag_d() != 0) {
            level_clear_flag_e();
            level_clear_flag_f();
        } else if (g_triangle_hold_countdown == 0) {
            if (*(int *)g_pad_pressed_flags & 0x10)
                g_triangle_hold_state++;
            else
                g_triangle_hold_state = 0;
        } else if ((*(int *)g_pad_pressed_flags & 0x10) == 0) {
            g_triangle_hold_state = 0;
        }
        break;
    }
}
