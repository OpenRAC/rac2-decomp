#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_0033F738, the PAL copy of func_0033D868: the same C, where template sibling func_PAL_L00_00437BA8; rename-macro func_0033AE28 becomes func_PAL_0033CD50; rename Fc558ca70_D_001A7B95 becomes D_PAL_001A7C3A; rename Fc558ca70_D_001A7B94 becomes D_PAL_001A7C3B. */
/* Calls a helper with a pointer to the second 16-byte field of the record and returns the record pointer. */
/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

extern void Fc558ca70_FUN_0033AE28(char *p);
extern void Fc558ca70_FUN_0033B018(char *p, float a, float b);
extern int Fc558ca70_FUN_002E5E58(int a, int b, int c);
extern unsigned char g_pal_toggle_flags[] __attribute__((sda));

/* Updates a menu with two on/off options: the left and right buttons switch the selected option and the cross button flips it (PAL: option flags in g_pal_toggle_flags). */
int controls_screen_update_pal(UiToggleScreen *object, int buttons)
{
    UiPromptBar *child = &object->prompts;
    float *position;
    int value;

    Fc558ca70_FUN_0033AE28(child);
    position = object->position;
    Fc558ca70_FUN_0033B018(child, position[0], position[1]);
    if (buttons & 0x1000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        value = object->selected;
        object->selected = (value + 1) % 2;
    } else if (buttons & 0x4000) {
        Fc558ca70_FUN_002E5E58(3, 0, 0);
        value = object->selected;
        object->selected = (value + 1) % 2;
    } else if (buttons & 0x40) {
        Fc558ca70_FUN_002E5E58(4, 0, 0);
        switch (object->selected) {
        case 0:
            g_pal_toggle_flags[2] = g_pal_toggle_flags[2] == 0;
            break;
        case 1:
            g_pal_toggle_flags[3] = g_pal_toggle_flags[3] == 0;
            break;
        }
    }
    return (buttons >> 6) & 1;
}

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

/* func_0033B540 is matched in 0033AE20-g8.c (-G8 small data). */

