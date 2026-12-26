#include "common.h"

extern int D_L00_001A904C_2 __attribute__((sda));
extern int radial_menu_update_pal(int, int);

/* level_l00_call_module_handler_with_arg_8_pal, the PAL copy of level_l00_call_module_handler_with_arg_8: the same C, where 0x3A388 becomes 0x3A570
   and the callee is PAL's own radial_menu_update_pal. */
int level_l00_call_module_handler_with_arg_8_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return radial_menu_update_pal(value + 0x3A570, argument);
    return 0;
}

void level_l00_call_module_handler_8_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        quick_select_screen_draw(value + 0x3A570);
}

extern int D_L00_001A904C_7 __attribute__((sda));
extern void msg_box_init_short_pal(int a, int b, int c);

/* Reads a bound global word; when it is zero it returns its first argument, otherwise it calls a helper with that value plus a fixed base offset and both of its arguments. */
int level_l00_call_module_handler_with_arg_9_pal(int a0, int a1)
{
    int v = D_L00_001A904C_7;

    if (v == 0) return a0;
    msg_box_init_short_pal(v + 0x36F28, a0, a1);
}
