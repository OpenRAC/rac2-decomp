#include "common.h"

extern int g_letterbox_grow_flag;

extern int g_triangle_double_press_flag;

extern int g_triangle_double_press_flag_query;

extern int g_triangle_double_press_flag_clear;

extern int g_triangle_hold_state_clear;

/* Makes the black bars at the top and bottom grow. */
void letterbox_start(void)
{
    g_letterbox_grow_flag = 1;
}

/* Notes that the triangle button was pressed twice in a row. */
void triangle_note_double_press(void)
{
    g_triangle_double_press_flag = 1;
}

/* Tells if the triangle button was pressed twice in a row. */
int triangle_is_double_pressed(void)
{
    return g_triangle_double_press_flag_query;
}

/* Forgets the double press of the triangle button. */
void triangle_clear_double_press(void)
{
    g_triangle_double_press_flag_clear = 0;
}

/* Forgets that the triangle button is held. */
void triangle_clear_hold(void)
{
    g_triangle_hold_state_clear = 0;
}


extern int cam_init_scene_state();

/* rac1-decomp src/core/00119D88.c: func_0011CCB0 */
/* Returns its callee's value: retail keeps the frame and calls, and
   2.9-ee would tail-call it (a bare `j`) if it were void. */
int level_call_helper_b(void) {
    return cam_init_scene_state();
}

extern int gfx_restore_draw_position();

/* rac1-decomp src/core/00119D88.c: func_0011CCB0 */
/* Returns its callee's value: retail keeps the frame and calls, and
   2.9-ee would tail-call it (a bare `j`) if it were void. */
int level_call_helper_c(void) {
    return gfx_restore_draw_position();
}

extern int seq_update_disc_player();

/* rac1-decomp src/core/00119D88.c: func_0011CCB0 */
/* Returns its callee's value: retail keeps the frame and calls, and
   2.9-ee would tail-call it (a bare `j`) if it were void. */
int update_credits_frame(void) {
    return seq_update_disc_player();
}

extern int text_draw_screen_wipe();

/* rac1-decomp src/core/00119D88.c: func_0011CCB0 */
/* Returns its callee's value: retail keeps the frame and calls, and
   2.9-ee would tail-call it (a bare `j`) if it were void. */
int draw_credits_frame(void) {
    return text_draw_screen_wipe();
}
