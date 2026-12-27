#include "common.h"
#include "enums/progress_flag.h"
#include "enums/level.h"
#include "pvars/linked_door.h"
#include "structs/moby.h"
#include "game/moby.h"

extern Moby *g_moby_pool_start_l03 __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_game_flag_table[];

/* Waits until the objects linked to this one are gone, then frees its helpers, records progress for the level and finishes. */
void linked_door_update_l03(Moby *object)
{
    LinkedDoorVars *vars = object->pvars;
    Moby *other;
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
            moby_set_state(object, LINKED_DOOR_IS_UNLOCKED, -1);
        else
            moby_set_state(object, LINKED_DOOR_IS_LOCKED, -1);
    case 1:
        index = vars->first_part;
        if (index != -1) {
            other = &g_moby_pool_start_l03[index];
            if (other != 0 && other->state != MOBY_FREE && other->state != MOBY_DELETED)
                break;
        }
        index = vars->second_part;
        if (index != -1) {
            other = &g_moby_pool_start_l03[index];
            if (other != 0 && other->state != MOBY_FREE && other->state != MOBY_DELETED)
                break;
        }
        moby_set_state(object, LINKED_DOOR_IS_UNLOCKED, -1);
        break;
    case 3:
        other = vars->other_door;
        if (other == 0)
            break;
        if (other->state != MOBY_FREE) {
            if (other->state != MOBY_DELETED)
                break;
        }
        index = vars->first_door;
        if (index != -1)
            moby_switch(&g_moby_pool_start_l03[index], 1);
        index = vars->second_door;
        if (index != -1)
            moby_switch(&g_moby_pool_start_l03[index], 1);
        if (g_current_map_index[0] == state)
            g_game_flag_table[PROGRESS_DOORS_OPENED] |= 1;
        if (g_current_map_index[0] == LEVEL_ARANOS_PRISON)
            g_game_flag_table[PROGRESS_DOORS_OPENED] |= 2;
        moby_set_state(object, LINKED_DOOR_IS_OPEN, -1);
        break;
    }
    if (vars->effect_kind != 0 && object->in_view != 0)
        moby_draw_marker_sprite(object);
}
