#include "names.h"
/* func_L11_004461E8 (11_joba): scale state machine at state+0x1FA. Case 1 copies the source vertex rows and
 * opens the record; cases 2 and 4 ease the scale at 0x1BC toward its target; case 5 snaps it closed. A scale
 * change rescales the vertex rows and the record's two vectors, and state 2 advances the two phase/weight rows.
 * Retail loads the record table pointer $gp-relative only in case 4's finish (the bc1f delay slot), hence the
 * GP view there; the scale is a struct member, so case 5's record load can be scheduled before its store.
 */
#include "common.h"
#include "pvars/joba_arena.h"
#include "structs/moby.h"

typedef struct { u8 pad0[0x10]; float position[4]; u8 pad20[0x11]; u8 enabled; u16 mask, flags; u8 rest[0xCA]; } JobaRecord461E8;
extern JobaRecord461E8 *g_moby_l11_table __attribute__((section(".sdata")));
extern JobaRecord461E8 *D_L11_001B359C_GP SDATA(D_L11_001B359C);
extern u8 *g_path_l11_table[];
extern float g_ribbon_scale_target_a __attribute__((sda)), g_ribbon_scale_target_b __attribute__((sda));
extern float g_ribbon_scale_approach_rate __attribute__((sda)), g_ribbon_phase_speed __attribute__((sda));
extern void set_identity_rotation_rows(void *);
extern float ApproachValue(float *,float,float);
extern float math_fabs(float);
extern void FastVecSub(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern float math_random_float_range(float,float);
/* Opens, resizes and closes the ribbon effect by easing its scale over time. */
void joba_update_ribbon_scale(Moby *moby)
{
    JobaArenaVars *state = moby->pvars;
    float previous = (state->previous);
    float vector[4] __attribute__((aligned(16)));
    switch (state->crowd_mood) {
    case 1: {
        int i;
        u8 *dst, *src;
        set_identity_rotation_rows(&g_moby_l11_table[state->center_moby].rest[138]);
        previous=1.0f;
        dst=g_path_l11_table[state->area_path];
        src=g_path_l11_table[state->source_path];
        for(i=0;i<*(int *)(dst + 0);i++) qcopy_nc(dst+16+i*16,src+16+i*16);
        g_moby_l11_table[state->center_moby].flags&=0xfffe;
        g_moby_l11_table[state->center_moby].enabled=1;
        g_moby_l11_table[state->center_moby].mask=255;
        (state->previous)=g_ribbon_scale_target_a;
        state->ribbon_level=0.5f;
        state->crowd_mood=2;
        state->ribbon_phase=0;
        /* Initialization deliberately advances the new animation immediately. */
    }
    case 2:
        ApproachValue(&state->previous,g_ribbon_scale_target_b,g_ribbon_scale_approach_rate);
        if (math_fabs((state->previous)-g_ribbon_scale_target_b)<0.01f) state->crowd_mood=3;
        break;
    case 4:
        ApproachValue(&state->previous,g_ribbon_scale_target_a,g_ribbon_scale_approach_rate);
        if (math_fabs((state->previous)-g_ribbon_scale_target_a)<0.01f) {
            D_L11_001B359C_GP[state->center_moby].flags|=1;
            D_L11_001B359C_GP[state->center_moby].enabled=0;
            state->crowd_mood=0;
        }
        break;
    case 5:
        (state->previous)=g_ribbon_scale_target_a;
        g_moby_l11_table[state->center_moby].flags|=1;
        g_moby_l11_table[state->center_moby].enabled=0;
        state->crowd_mood=0;
        break;
    }
    if (previous != (state->previous)) {
        int i;
        u8 *dst, *vertex;
        dst=g_path_l11_table[state->area_path];
        for (i=0;i<*(int *)(dst + 0);i++) {
            vertex=dst+16+i*16;
            FastVecSub(vector,vertex,g_moby_l11_table[state->center_moby].position);
            FastVecScale(vector,vector,(state->previous)/previous);
            FastVecAdd(vertex,g_moby_l11_table[state->center_moby].position,vector);
            *(float *)(vertex + 8)=g_moby_l11_table[state->center_moby].position[2];
        }
        vec_scale_to_length(&g_moby_l11_table[state->center_moby].rest[138],&g_moby_l11_table[state->center_moby].rest[138],(state->previous));
        vec_scale_to_length(&g_moby_l11_table[state->center_moby].rest[154],&g_moby_l11_table[state->center_moby].rest[154],(state->previous));
    }
    if (state->crowd_mood==2) {
        int i = 0;
        float *phase = &state->ribbon_phase;
        float *weight = (float *)(state->weights);
        for(;i<2;i++) {
            float *phase_row = phase + i;
            *phase_row+=g_ribbon_phase_speed*0.01666666753590107f;
            if (*phase_row>1.0f) {
                float random;
                float *weight_row;
                float *opposite;
                *phase_row-=1.0f;
                random = math_random_float_range(0.3330000042915344f,0.6660000085830688f);
                weight_row = weight + i;
                opposite = weight + ((i+1)&1);
                *weight_row = *opposite + random;
                if(*weight_row>1.0f) *weight_row-=1.0f;
            }
        }
    }
}
