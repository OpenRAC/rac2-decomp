#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/levels/enemy_update_movement.h"


/* Moves an enemy each frame: walks it along its path or toward its target, and
   drops it into state 3 when it takes a hit. */
void enemy_update_movement(Moby *obj) {
    DamoselEnemyVars *state = obj->pvars;
    int mode = obj->seq;
    if (mode<0) return;
    if (mode >= 6) {
        if (mode>=8) return;
    } else {
        if (state->unk_766) moby_step_at_own_position_factor(obj,state->unk_724);
        else moby_step_at_own_position(obj);
    return;
    }
        if (state->unk_71C!=-1 && state->unk_76A) {
            u8 *p=(u8 *)state+0x700;
            ComputeRegionRouteHeading(obj->position,p,&state->heading,state->route_nodes,state->unk_730,&state->route_state_a,&state->route_state_b,0.0f,0.4f);
            moby_step_controller(obj,p,state->heading);
        } else moby_turn_toward_target_and_step(obj,state->point,state->unk_720);
        if (obj->state!=9 && obj->state!=4 && obj->state!=3) {
            if (state->unk_190>=6) moby_set_state(obj,3,-1);
            if (state->unk_1A4&3) {
                vec_add_random_offset(obj->position,0.01f);
                moby_set_state(obj,3,-1);
            }
        }

}
