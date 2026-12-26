#include "common.h"
#include "structs/moby.h"
#include "pvars/vaporizer_bolt.h"
#include "structs/vector.h"
extern char *level_get_slot_body(int,int);
extern char *level_get_slot_header(int,int);
extern int FastDecTimer(char *);
extern void vec_scale_to_length(char *,char *,float);
extern void FastVecAdd(char *,char *,char *);
extern float g_vaporizer_trail_age_step __attribute__((sda));
extern float g_vaporizer_trail_scale_step __attribute__((sda));
extern float g_vaporizer_trail_step_speed __attribute__((sda));
/* Moves the bolt's trail record along with the bolt each frame and counts its life down.
   Returns 0 when the trail has ended, otherwise 1. */
int vaporizer_bolt_update_trail_sample(Moby *object)
{
    VecQuad step;
    int index;
    VaporizerBoltVars *state = object->pvars;
    char *base = level_get_slot_body(MOBY_CLASS_VAPORIZER,state->weapon_slot);
    base += *(int *)level_get_slot_header(MOBY_CLASS_VAPORIZER,state->weapon_slot);
    if (*(short *)((base + state->point_index * 0x60) + 0x50) == 0) return 0;
    if (FastDecTimer((base + state->point_index * 0x60) + 0x52) != 0) {
        *(short *)((base + state->point_index * 0x60) + 0x50) = 0;
        return 0;
    }
    index = state->point_index;
    qcopy(base + index*0x60 + 0x20,object->position);
    *(float *)(base + index*0x60 + 0x54) += g_vaporizer_trail_age_step;
    if (*(float *)((base + state->point_index * 0x60) + 0x54) >= 4.0f) *(float *)((base + state->point_index * 0x60) + 0x54) -= 4.0f;
    *(float *)((base + state->point_index * 0x60) + 0x58) += g_vaporizer_trail_scale_step;
    if (*(float *)((base + state->point_index * 0x60) + 0x58) >= 4.0f) *(float *)((base + state->point_index * 0x60) + 0x58) -= 4.0f;
    vec_scale_to_length((char *)&step,state,g_vaporizer_trail_step_speed * 0.016666668f);
    FastVecAdd((base + state->point_index * 0x60),(base + state->point_index * 0x60),(char *)&step);
    FastVecAdd((base + state->point_index * 0x60)+0x10,(base + state->point_index * 0x60)+0x10,(char *)&step);
    return 1;
}
