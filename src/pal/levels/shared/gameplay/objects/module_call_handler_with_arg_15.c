#include "common.h"

extern int D_L00_001A904C_1 __attribute__((sda));
extern int help_log_screen_update_pal(int, int);

/* module_l00_call_handler_with_arg_15_pal, the PAL copy of module_l00_call_handler_with_arg_15: the same C with its own offset and
 * handler. */
int module_l00_call_handler_with_arg_15_pal(int argument)
{
    int value = D_L00_001A904C_1;

    if (value != 0) {
        return help_log_screen_update_pal(value + 0x3C898, argument);
    }
    return 0;
}

extern int D_L00_001A904C_2 __attribute__((sda));
extern void controls_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_16_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        controls_screen_draw(value + 0x3D288);
}

extern int menu_handle_page_input_c_pal(int, int);

/* module_l00_call_handler_with_arg_16_pal, the PAL copy of module_l00_call_handler_with_arg_16: the same C with its own offset and
 * handler. */
int module_l00_call_handler_with_arg_16_pal(int argument)
{
    int value = D_L00_001A904C_1;

    if (value != 0) {
        return menu_handle_page_input_c_pal(value + 0x3D288, argument);
    }
    return 0;
}

extern int camera_screen_update_pal(int, int);

/* module_l00_call_handler_with_arg_17_pal, the PAL copy of module_l00_call_handler_with_arg_17: the same C with its own offset and
 * handler. */
int module_l00_call_handler_with_arg_17_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return camera_screen_update_pal(value + 0x3D568, argument);
    return 0;
}

extern void camera_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_17_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        camera_screen_draw(value + 0x3D568);
}

extern int menu_handle_page_input_a_pal(int, int);

/* module_l00_call_handler_with_arg_18_pal, the PAL copy of module_l00_call_handler_with_arg_18: the same C with its own offset and
 * handler. */
int module_l00_call_handler_with_arg_18_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return menu_handle_page_input_a_pal(value + 0x3D848, argument);
    return 0;
}

extern void helpdesk_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_18_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        helpdesk_screen_draw(value + 0x3D848);
}

extern int subtitles_screen_update_pal(int, int);

/* module_l00_call_handler_with_arg_19_pal, the PAL copy of module_l00_call_handler_with_arg_19: the same C with its own offset and
 * handler. */
int module_l00_call_handler_with_arg_19_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return subtitles_screen_update_pal(value + 0x3DE98, argument);
    return 0;
}

extern void subtitles_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void module_l00_call_handler_19_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        subtitles_screen_draw(value + 0x3DE98);
}

extern int progressive_scan_screen_update_pal(int, int);

/* module_l00_call_handler_with_arg_20_pal, the PAL copy of module_l00_call_handler_with_arg_20: the same C with its own offset and
 * handler. */
int module_l00_call_handler_with_arg_20_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return progressive_scan_screen_update_pal(value + 0x3E178, argument);
    return 0;
}

extern void progressive_scan_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void level_l00_call_module_handler_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        progressive_scan_screen_draw(value + 0x3E178);
}

extern int widescreen_screen_update_pal(int, int);

/* level_l00_call_module_handler_with_arg_pal, the PAL copy of level_l00_call_module_handler_with_arg: the same C with its own offset and
 * handler. */
int level_l00_call_module_handler_with_arg_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return widescreen_screen_update_pal(value + 0x3E458, argument);
    return 0;
}

extern void widescreen_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void level_l00_call_module_handler_2_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        widescreen_screen_draw(value + 0x3E458);
}

extern int list_page_update_pal(int, int);

/* level_l00_call_module_handler_with_arg_2_pal, the PAL copy of level_l00_call_module_handler_with_arg_2: the same C with its own offset and
 * handler. */
int level_l00_call_module_handler_with_arg_2_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return list_page_update_pal(value + 0x3F4A0, argument);
    return 0;
}

void level_l00_call_module_handler_3_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        list_page_draw(value + 0x3F4A0);
}

extern int sound_screen_update_pal(int, int);

/* level_l00_call_module_handler_with_arg_3_pal, the PAL copy of level_l00_call_module_handler_with_arg_3: the same C with its own offset and
 * handler. */
int level_l00_call_module_handler_with_arg_3_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return sound_screen_update_pal(value + 0x3DB28, argument);
    return 0;
}

void level_l00_call_module_handler_4_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        sound_screen_draw(value + 0x3DB28);
}

extern int menu_update_two_part_flags_a_pal(int, int);

/* level_l00_call_module_handler_with_arg_4_pal, the PAL copy of level_l00_call_module_handler_with_arg_4: the same C with its own offset and
 * handler. */
int level_l00_call_module_handler_with_arg_4_pal(int argument)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        return menu_update_two_part_flags_a_pal(value + 0x3EC00, argument);
    return 0;
}

void level_l00_call_module_handler_5_pal(void)
{
    int value = D_L00_001A904C_2;

    if (value != 0)
        vibration_screen_draw(value + 0x3EC00);
}
