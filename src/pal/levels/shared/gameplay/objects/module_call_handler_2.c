#include "common.h"

extern int D_L00_001A904C_2 __attribute__((sda));
extern void sub_object_get_value_second(int);

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void module_l00_l00_call_handler_2_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        sub_object_get_value_second(value + 0x36F28);
}

extern void hud_item_bolt_draw(int);

/* Reads a word from a shared global; when it is non-zero, calls a one-argument helper with that word plus a fixed byte offset. */
void module_l00_call_handler_3_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        hud_item_bolt_draw(value + 0x36F28);
}

extern void choice_list_draw_pal(int);

/* module_l00_call_handler_4_pal, the PAL copy of module_l00_call_handler_4: the same C, where the offset becomes 0x39160 and the handler choice_list_draw_pal. */
void module_l00_call_handler_4_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        choice_list_draw_pal(value + 0x39160);
}

extern int choice_list_update_pal(int, int);

/* module_l00_call_handler_with_arg_5_pal, the PAL copy of module_l00_call_handler_with_arg_5: the same C, where the offset becomes 0x39160 and the handler choice_list_update_pal. */
int module_l00_call_handler_with_arg_5_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return choice_list_update_pal(value + 0x39160, argument);
    return 0;
}
