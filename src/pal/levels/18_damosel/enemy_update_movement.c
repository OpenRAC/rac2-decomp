#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int moby_step_at_own_position_factor_pal(void *,float);
extern int moby_step_at_own_position_pal(void *);
extern int ComputeRegionRouteHeading(void *,void *,void *,void *,int,void *,void *,float,float);
extern int moby_step_controller_pal(void *,void *,float);
extern int moby_turn_toward_target_and_step_pal(void *,void *,float);
extern void moby_set_state(void *,int,int);
extern void vec_add_random_offset(void *,float);

/* Moves an enemy each frame: walks it along its path or toward its target, and drops it into state 3 when it takes a hit. (PAL version) */
void enemy_update_movement_pal(Moby *obj) {
    u8 *state = obj->pvars;
    int mode = obj->seq;
    if (mode<0) return;
    if (mode<6) goto low;
    if (mode>=8) return;
    goto high;
low:
        if (*(s16 *)(state+0x766)) moby_step_at_own_position_factor_pal(obj,*(float *)(state+0x724));
        else moby_step_at_own_position_pal(obj);
    return;
high:
        if (*(int *)(state+0x71C)!=-1 && *(s16 *)(state+0x76A)) {
            u8 *p=state+0x700;
            ComputeRegionRouteHeading(obj->position,p,state+0x748,state+0x200,*(int *)(state+0x730),state+0x73C,state+0x740,0.0f,0.4f);
            moby_step_controller_pal(obj,p,*(float *)(state+0x748));
        } else moby_turn_toward_target_and_step_pal(obj,state+0x700,*(float *)(state+0x720));
        if (obj->state!=9 && obj->state!=4 && obj->state!=3) {
            if (*(int *)(state+0x190)>=5) moby_set_state(obj,3,-1);
            if (*(int *)(state+0x1A4)&3) {
                vec_add_random_offset(obj->position,0.01f);
                moby_set_state(obj,3,-1);
            }
        }

}
