#include "include_asm.h"
#include "names.h"

extern int D_L00_001A904C_1 __attribute__((sda));
extern int help_log_screen_update(int, int);

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int module_l00_call_handler_with_arg_15_us2(int a0)
{
    int v = D_L00_001A904C_1;

    if (v != 0) {
        return help_log_screen_update(v + 0x3C7E8, a0);
    }
    return 0;
}

extern int D_L00_001A904C_2 __attribute__((sda));
extern void controls_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_16_us2(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        controls_screen_draw(value + 0x3D1D8);
}

extern int menu_handle_page_input_c(int, int);

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int module_l00_call_handler_with_arg_16_us2(int a0)
{
    int v = D_L00_001A904C_1;

    if (v != 0) {
        return menu_handle_page_input_c(v + 0x3D1D8, a0);
    }
    return 0;
}

