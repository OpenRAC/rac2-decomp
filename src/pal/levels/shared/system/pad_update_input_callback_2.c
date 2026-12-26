#include "names.h"
#include "structs/pad.h"
/*
 * Three particle updates of level 0, the nearest point on a path, and the small functions that the pages of the pause
 * menu call. The functions stay together because they are one compiled object.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/fading_drift_alt.h"
#include "structs/particles/growing_fading.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/gameplay.h"


/* ---- Particles ---- */

/*
 * KEPT: these are the shared helpers by other linker names, which are part of the object. The
 * comment gives the name in the headers.
 */

/* Turns a vector along with what the hero stands on (assumed). */

/* ---- Path ---- */


/* Moves an index of a list by delta. With wrap it goes round, else it stops at the ends. */
/* Moves a point along a path; returns whether it came to the end. */
/* Gives the nearest place on a piece of a path, and returns how far it is. */


/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* ---- Pause menu ---- */

typedef struct MenuPage {
    /* 0x00 */ u8 unk_00[0xE0];
    /* 0xE0 */ struct MenuPage *back; /* the page for the back button, 0: none */
} MenuPage;

/* The first part of PauseMenu in src/game/particles/part_update_fading_drift_alt.c. KEPT: a shorter copy, since the
   object notes the size of an extern. */
typedef struct {
    /* 0x000 */ u8 unk_000[0x14];
    /* 0x014 */ MenuPage *current;
    /* 0x018 */ MenuPage *next; /* the page asked for */
    /* 0x01C */ u8 unk_01C[0x118];
    /* 0x134 */ s32 close_locked; /* not 0: the buttons do not close the menu */
} PauseMenu;


extern PauseMenu g_pause_input_state;


extern void SetupGifPaging(long arg);
/* KEPT: the same two by other linker names, which are part of the object. */

/* These call into the module: they draw a part of the menu, */
extern void module_l00_call_handler_18(void);
extern void module_l00_call_handler_19(void);
extern void level_l00_call_module_handler_4(void);
extern void level_l00_call_module_handler_5(void);
/* and these give it the pressed buttons. */
extern int module_l00_call_handler_with_arg_18(int pressed);
extern int module_l00_call_handler_with_arg_19(int pressed);
extern int level_l00_call_module_handler_with_arg_3(int pressed);
extern int level_l00_call_module_handler_with_arg_4(int pressed);

/*
 * The functions that handle the buttons of a page are alike. Triangle goes to the page before this one, or returns -1
 * to close the menu when there is none. Start and Select return 1, which closes it too. Else they return 0.
 *
 * KEPT: a goto to one return, because separate returns compile to other branches.
 */

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_2_pal(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        module_l00_call_handler_with_arg_18(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
unsigned long long level_l00_run_setup_return_zero_long_4_pal(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_18();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_3_pal(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        module_l00_call_handler_with_arg_19(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_5_pal(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_19();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_4_pal(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        level_l00_call_module_handler_with_arg_4(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_6_pal(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_5();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_5_pal(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        level_l00_call_module_handler_with_arg_3(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_7_pal(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_4();
    DoGifPaging();
    return 0;
}
