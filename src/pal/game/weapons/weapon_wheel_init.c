#include "common.h"
#include "structs/hud.h"

extern int g_radial_slot_counts_data[2] __attribute__((sda));
extern int g_radial_menu_page_index __attribute__((sda));
extern int g_radial_slot_count[] __attribute__((sda));

/* Resets the round weapon-select menu: eight slots, first page, and the panel size (PAL: 25 instead of 30). */
void weapon_wheel_init_pal(HudElement *element)
{
    g_radial_slot_count[0] = 8;
    g_radial_slot_count[1] = (int)g_radial_slot_counts_data;
    element->anim.x_offset = 0;
    element->anim.y_offset = 0;
    element->w = 0xD2;
    element->h = 0xC8;
    element->shown = -2;
    element->target = 0x19;
    g_radial_menu_page_index = 0;
}
