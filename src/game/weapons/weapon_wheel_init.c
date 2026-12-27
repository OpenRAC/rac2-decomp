#include "common.h"
#include "structs/hud.h"
/* weapon_wheel_init: -G8 unit. The table whose address is taken and the word cleared last
 * are sized sda objects ($gp), the two words at 0x1B18D0 an incomplete sda array (the
 * assembler's macro stores through $at); the stores are in the order whose schedule
 * gives retail's constant registers. */
extern int g_radial_slot_counts_data[2] __attribute__((sda));
extern int g_radial_menu_page_index __attribute__((sda));
extern int g_radial_slot_count[] __attribute__((sda));

/* Resets the round weapon-select menu: eight slots, first page, and the panel size. */
void weapon_wheel_init(HudElement *element)
{
    g_radial_slot_count[0] = 8;
    g_radial_slot_count[1] = (int)g_radial_slot_counts_data;
    element->anim.x_offset = 0;
    element->anim.y_offset = 0;
    element->w = 210;
    element->h = 200;
    element->shown = -2;
    element->target = 30;
    g_radial_menu_page_index = 0;
}
