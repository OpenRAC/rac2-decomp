#include "include_asm.h"
#include "names.h"

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct LeafSelect9State15Layout {
    unsigned char unknown_00[0x15c];
    int mode_15c;
    int unknown_160;
    int selected_164;
    int value_168;
} LeafSelect9State15Layout;

extern LeafSelect9State15Layout g_memcard_state_entry_select;

extern int g_save_menu_screen_entry_select;
extern void save_menu_select_entry_b(void);


