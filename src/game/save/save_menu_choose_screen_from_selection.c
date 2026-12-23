#include "names.h"


/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataClearMode112Layout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataClearMode112Layout;

extern SDataClearMode112Layout g_memcard_state_selection_step;

extern int g_save_menu_flags_selection_step;

extern int g_save_menu_screen_selection_step;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataRootMarker76Layout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataRootMarker76Layout;

extern SDataRootMarker76Layout g_memcard_state_flag_step;

extern int g_save_menu_flags_flag_step;

extern int g_save_menu_screen_flag_step;

extern int ref_L00_00309638_01;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataBranch124RootLayout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataBranch124RootLayout;

extern SDataBranch124RootLayout g_memcard_state_button_step;

extern unsigned int g_save_menu_flags_button_step;

extern int g_save_menu_screen_button_step;

extern int ref_L00_00309688_01;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataAccessorRootReset44Layout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
    unsigned char unknown_14[0x150];
    int selected_164;
    int value_168;
} SDataAccessorRootReset44Layout;

extern SDataAccessorRootReset44Layout g_memcard_state_reset_step;

extern int g_save_menu_screen_reset_step;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataMoreGuard96Layout {
    unsigned char unknown_00[0x15c];
    int mode_15c;
    unsigned char unknown_160[0x4];
    int selected_164;
    unsigned char unknown_168[0x4];
    int extra_16c;
} SDataMoreGuard96Layout;

extern SDataMoreGuard96Layout g_memcard_state_card_error_step;

extern unsigned int g_save_menu_flags_card_error_step;

extern int g_save_menu_screen_card_error_step;

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SDataMoreBits76RootLayout {
    unsigned char unknown_00[0x8];
    int mode_08;
    unsigned char unknown_0c[0x4];
    int selector_10;
} SDataMoreBits76RootLayout;

extern SDataMoreBits76RootLayout g_memcard_state_selection_button_step;

extern unsigned int g_save_menu_flags_selection_button_step;

extern int g_save_menu_screen_selection_button_step;

/* Save menu screen step: clears a flag and, when the list is in mode 2, jumps to another menu screen depending on the selection. */
void save_menu_choose_screen_from_selection(void)
{
    g_save_menu_flags_selection_step &= ~0x20;
    if (g_memcard_state_selection_step.mode_08 != 2)
        return;
    if (g_memcard_state_selection_step.selector_10 == 0) {
        g_save_menu_screen_selection_step = 9;
        return;
    }
    if (g_memcard_state_selection_step.selector_10 == -1) {
        g_memcard_state_selection_step.selector_10 = 0;
        g_save_menu_screen_selection_step = 9;
        return;
    }
    if (g_memcard_state_selection_step.selector_10 == -2)
        g_save_menu_screen_selection_step = 5;
}

/* Save menu screen step: goes to screen 3 unless the selection is -2, in which case a flag can send it to screen 6. */
void save_menu_choose_screen_on_flag(void)
{
    if (g_memcard_state_flag_step.selector_10 != -2) {
        g_save_menu_screen_flag_step = 3;
        return;
    }
    if (ref_L00_00309638_01 != 0 || (g_save_menu_flags_flag_step & 2) != 0)
        g_save_menu_screen_flag_step = 6;
}

/* Save menu screen step: reacts to two button flags (screen 23 or 5, and screen 7), or goes to screen 3 when the selection is not -2. */
void save_menu_choose_screen_on_buttons(void)
{
    if (g_memcard_state_button_step.selector_10 != -2) {
        g_save_menu_screen_button_step = 3;
        return;
    }
    if ((g_save_menu_flags_button_step & 0x20u) != 0) {
        g_save_menu_flags_button_step ^= 0x20u;
        if (ref_L00_00309688_01 != 0)
            g_save_menu_screen_button_step = 23;
        else
            g_save_menu_screen_button_step = 5;
        return;
    }
    if ((g_save_menu_flags_button_step & 0x8u) != 0) {
        g_save_menu_flags_button_step ^= 0x8u;
        g_save_menu_screen_button_step = 7;
    }
}

/* Save menu screen step: clears the selection, picks entry 3 if nothing is chosen, then moves to screen 8. */
void save_menu_reset_selection(void)
{
    g_memcard_state_reset_step.selector_10 = 0;
    if (g_memcard_state_reset_step.selected_164 < 0) {
        g_memcard_state_reset_step.value_168 = 0;
        g_memcard_state_reset_step.selected_164 = 3;
    }
    g_save_menu_screen_reset_step = 8;
}

/* Save menu screen step: when the memory card is idle and no request is waiting, moves to screen 17 or 14 depending on an error word. */
void save_menu_choose_screen_on_card_error(void)
{
    if (g_memcard_state_card_error_step.mode_15c != 2 || g_memcard_state_card_error_step.selected_164 >= 0)
        return;
    if (g_memcard_state_card_error_step.extra_16c != 0) {
        g_save_menu_screen_card_error_step = 17;
        g_save_menu_flags_card_error_step |= 0x40u;
        return;
    }
    g_save_menu_screen_card_error_step = 14;
}

/* Save menu screen step: goes to screen 3, 10 or 25 depending on the selection and which button flags are set. */
void save_menu_choose_screen_on_selection_buttons(void)
{
    if (g_memcard_state_selection_button_step.selector_10 != 0) {
        g_save_menu_screen_selection_button_step = 3;
        return;
    }
    if ((g_save_menu_flags_selection_button_step & 6u) != 0) {
        g_save_menu_screen_selection_button_step = 10;
        return;
    }
    if ((g_save_menu_flags_selection_button_step & 0x200u) != 0)
        g_save_menu_screen_selection_button_step = 25;
}
