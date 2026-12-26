#include "common.h"

extern int D_L00_001A904C_1 __attribute__((sda));
extern int D_L00_001A904C_2 __attribute__((sda));
extern int item_screen_update_pal(int, int);
extern void tab_screen_draw(int);

/* module_l00_call_handler_with_arg_11_pal, the PAL copy of module_l00_call_handler_with_arg_11: the same C, where the offset becomes 0x3A0B0 and the handler item_screen_update_pal. */
int module_l00_call_handler_with_arg_11_pal(int argument)
{
    int value = D_L00_001A904C_1;

    if (value != 0) {
        return item_screen_update_pal(value + 0x3A0B0, argument);
    }
    return 0;
}

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_12_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        tab_screen_draw(value + 0x3C210);
}
