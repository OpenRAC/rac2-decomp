#include "common.h"
#include "pvars/linked_door.h"
#include "structs/moby.h"

extern u8 *g_moby_record_base __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_flag_bit(u8 *, s32);
extern void moby_draw_marker_sprite(u8 *);

/* Waits until the objects linked to this one are gone, then frees its helpers, records progress for the level and finishes. */
void linked_l03_door_update(Moby *object)
{
    LinkedDoorVars *vars = object->pvars;
    u8 *other;
    s32 index;
    s32 state;
    if (vars->starts_open != 0)
        object->collision = 0;
    state = object->state;
    switch (state) {
    case 0:
        if (vars->starts_open != 0)
            object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        if (vars->first_part == -1 || vars->second_part == -1)
            moby_set_state(object, 2, -1);
        else
            moby_set_state(object, 1, -1);
    case 1:
        index = vars->first_part;
        if (index != -1) {
            other = g_moby_record_base + (index << 8);
            if (other != 0 && other[0x20] != 0xFE && other[0x20] != 0xFD)
                break;
        }
        index = vars->second_part;
        if (index != -1) {
            other = g_moby_record_base + (index << 8);
            if (other != 0 && other[0x20] != 0xFE && other[0x20] != 0xFD)
                break;
        }
        moby_set_state(object, 2, -1);
        break;
    case 3:
        other = vars->other_door;
        if (other == 0)
            break;
        if (other[0x20] != 0xFE) {
            if (other[0x20] != 0xFD)
                break;
        }
        index = vars->first_door;
        if (index != -1)
            moby_set_flag_bit(g_moby_record_base + (index << 8), 1);
        index = vars->second_door;
        if (index != -1)
            moby_set_flag_bit(g_moby_record_base + (index << 8), 1);
        if (g_current_map_index[0] == state)
            g_game_flag_table[0x78] |= 1;
        if (g_current_map_index[0] == 0xE)
            g_game_flag_table[0x78] |= 2;
        moby_set_state(object, 4, -1);
        break;
    }
    if (vars->effect_kind != 0 && object->in_view != 0)
        moby_draw_marker_sprite(object);
}
