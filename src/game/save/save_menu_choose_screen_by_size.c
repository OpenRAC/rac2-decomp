#include "names.h"


/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataMoreThreshold156Layout {
    unsigned char unknown_00[0xc];
    int value_0c;
    int selector_10;
    unsigned char unknown_14[0x4];
    short phase_18;
    unsigned char unknown_1a[0x6];
    int value_20;
    unsigned char unknown_24[0x138];
    int mode_15c;
    unsigned char unknown_160[0x4];
    int selected_164;
    unsigned char unknown_168[0x4];
    int extra_16c;
} SDataMoreThreshold156Layout;

extern SDataMoreThreshold156Layout g_memcard_state_size_step;

extern int g_save_menu_screen_size_step;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataAccessorRoot56Layout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataAccessorRoot56Layout;

extern SDataAccessorRoot56Layout g_memcard_state_confirm_step;

extern int g_save_menu_flags_confirm_step;

extern int g_save_menu_screen_confirm_step;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataBranch120RootLayout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataBranch120RootLayout;

extern SDataBranch120RootLayout g_memcard_state_confirm_flag_step;

extern unsigned int g_save_menu_flags_confirm_flag_step;

extern int g_save_menu_screen_confirm_flag_step;

extern int ref_L00_00309900_01;

/* Save menu screen step: when the memory card is idle, picks screen 12, 3, 19 or 16 depending on the error word, the selection and the saved size. */
void save_menu_choose_screen_by_size(void)
{
    short phase;
    if (g_memcard_state_size_step.mode_15c != 2 || g_memcard_state_size_step.selected_164 >= 0)
        return;
    if (g_memcard_state_size_step.extra_16c != 0) {
        g_save_menu_screen_size_step = 12;
        return;
    }
    if (g_memcard_state_size_step.selector_10 < -1) {
        g_save_menu_screen_size_step = 3;
        return;
    }
    phase = g_memcard_state_size_step.phase_18;
    if (phase == -2) {
        if (g_memcard_state_size_step.value_0c + g_memcard_state_size_step.value_20 < 475)
            g_save_menu_screen_size_step = 19;
        else
            g_save_menu_screen_size_step = 12;
        return;
    }
    if (phase >= -1)
        g_save_menu_screen_size_step = 16;
}

/* Save menu screen step: goes to screen 3 when something is selected, or to screen 13 when a flag is set. */
void save_menu_choose_screen_on_confirm(void)
{
    if (g_memcard_state_confirm_step.selector_10 != 0) {
        g_save_menu_screen_confirm_step = 3;
        return;
    }
    if ((g_save_menu_flags_confirm_step & 2) != 0)
        g_save_menu_screen_confirm_step = 13;
}

/* Save menu screen step: goes to screen 3, or reacts to two flags by moving to screen 24, 12 or 14. */
void save_menu_choose_screen_on_confirm_flags(void)
{
    if (g_memcard_state_confirm_flag_step.selector_10 != 0) {
        g_save_menu_screen_confirm_flag_step = 3;
        return;
    }
    if ((g_save_menu_flags_confirm_flag_step & 0x20u) != 0) {
        g_save_menu_flags_confirm_flag_step ^= 0x20u;
        if (ref_L00_00309900_01 != 0)
            g_save_menu_screen_confirm_flag_step = 24;
        else
            g_save_menu_screen_confirm_flag_step = 12;
        return;
    }
    if ((g_save_menu_flags_confirm_flag_step & 0x10u) != 0) {
        g_save_menu_flags_confirm_flag_step ^= 0x10u;
        g_save_menu_screen_confirm_flag_step = 14;
    }
}
