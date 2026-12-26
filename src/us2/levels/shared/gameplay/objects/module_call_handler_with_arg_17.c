#include "include_asm.h"
#include "names.h"

extern int D_L00_001A904C_2 __attribute__((sda));
extern int UpdateFourOptionMenuInput(int, int);

/* Reads a bound global word; when it is non-zero it calls the object's handler with that value
 * plus a fixed base offset as the first argument and the function's own argument as the second,
 * returning the handler's result, otherwise returns 0. */
int module_l00_call_handler_with_arg_17_us2(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return UpdateFourOptionMenuInput(value + 0x3D4B8, argument);
    return 0;
}

extern void camera_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_17_us2(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        camera_screen_draw(value + 0x3D4B8);
}

extern int menu_handle_page_input_a(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int module_l00_call_handler_with_arg_18_us2(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return menu_handle_page_input_a(value + 0x3D798, argument);
    return 0;
}

extern void helpdesk_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_18_us2(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        helpdesk_screen_draw(value + 0x3D798);
}

extern int menu_handle_page_input_b(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int module_l00_call_handler_with_arg_19_us2(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return menu_handle_page_input_b(value + 0x3DDE8, argument);
    return 0;
}

extern void subtitles_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_19_us2(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        subtitles_screen_draw(value + 0x3DDE8);
}

extern int progressive_scan_screen_update(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int module_l00_call_handler_with_arg_20_us2(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return progressive_scan_screen_update(value + 0x3E0C8, argument);
    return 0;
}

extern void progressive_scan_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void level_l00_call_module_handler_us2(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        progressive_scan_screen_draw(value + 0x3E0C8);
}

extern int widescreen_screen_update(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int level_l00_call_module_handler_with_arg_us2(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return widescreen_screen_update(value + 0x3E3A8, argument);
    return 0;
}

extern void widescreen_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void level_l00_call_module_handler_2_us2(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        widescreen_screen_draw(value + 0x3E3A8);
}

