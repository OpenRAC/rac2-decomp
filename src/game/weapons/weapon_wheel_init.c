#include "common.h"
/* weapon_wheel_init: -G8 unit. The table whose address is taken and the word cleared last
 * are sized sda objects ($gp), the two words at 0x1B18D0 an incomplete sda array (the
 * assembler's macro stores through $at); the stores are in the order whose schedule
 * gives retail's constant registers. */
extern int g_radial_slot_counts_data[2] __attribute__((sda));
extern int g_radial_menu_page_index __attribute__((sda));
extern int g_radial_slot_count[] __attribute__((sda));

/* Resets the round weapon-select menu: eight slots, first page, and the panel size. */
void weapon_wheel_init(void *menu)
{
    g_radial_slot_count[0] = 8;
    g_radial_slot_count[1] = (int)g_radial_slot_counts_data;
    *(short *)((char *)menu + 0x48) = 0;
    *(short *)((char *)menu + 0x4A) = 0;
    *(int *)((char *)menu + 0x58) = 0xD2;
    *(int *)((char *)menu + 0x5C) = 0xC8;
    *(int *)((char *)menu + 0x74) = -2;
    *(int *)((char *)menu + 0x78) = 0x1E;
    g_radial_menu_page_index = 0;
}
