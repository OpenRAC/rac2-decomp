#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemyVars {
    /* 0x000 */ u8 pad_000[0x190];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 pad_194[0x10];
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ u8 pad_1A8[0x58];
    /* 0x200 */ u8 route_nodes[0x400];
    /* 0x600 */ u8 pad_600[0x100];
    /* 0x700 */ f32 point[4];
    /* 0x710 */ u8 pad_710[0xC];
    /* 0x71C */ s32 unk_71C;
    /* 0x720 */ f32 unk_720;
    /* 0x724 */ f32 unk_724;
    /* 0x728 */ u8 pad_728[0x8];
    /* 0x730 */ s32 unk_730;
    /* 0x734 */ u8 pad_734[0x8];
    /* 0x73C */ s32 route_state_a;
    /* 0x740 */ s32 route_state_b;
    /* 0x744 */ u8 pad_744[0x4];
    /* 0x748 */ f32 heading;
    /* 0x74C */ u8 pad_74C[0x1A];
    /* 0x766 */ s16 unk_766;
    /* 0x768 */ u8 pad_768[0x2];
    /* 0x76A */ s16 unk_76A;
} DamoselEnemyVars;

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
