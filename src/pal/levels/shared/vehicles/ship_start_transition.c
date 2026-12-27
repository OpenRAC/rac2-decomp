#include "common.h"
#include "pal_frames.h"
/* ship_start_transition_pal, the PAL copy of ship_start_transition: the same C, where scale frames; lit 6 becomes 5. */
extern int g_ship_state __attribute__((sda));
extern int g_ship_transition_timer __attribute__((sda));
extern char g_ship_saved_euler[] __attribute__((aligned(16))) MACRO_ADDR;
extern char g_ship_record_position[] __attribute__((aligned(16))) MACRO_ADDR;

/* Starts a ship transition: saves the position and orientation and sets its timer, scaled to 50 Hz. */
void ship_start_transition_pal(char *position, char *matrix, int frames)
{
    g_ship_state = 1;
    g_ship_transition_timer = PAL_FRAMES(frames);
    qcopy(g_ship_saved_euler, matrix);
    qcopy(g_ship_record_position, position);
}
