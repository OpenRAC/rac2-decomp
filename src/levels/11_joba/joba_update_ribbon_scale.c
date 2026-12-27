#include "common.h"
#include "structs/vector.h"
#include "structs/path.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "globals/d_l11001b359c_gp.h"
/* joba_update_ribbon_scale (11_joba): scale state machine at state+0x1FA. Case 1 copies the source vertex rows and
 * opens the record; cases 2 and 4 ease the scale at 0x1BC toward its target; case 5 snaps it closed. A scale
 * change rescales the vertex rows and the record's two vectors, and state 2 advances the two phase/weight rows.
 * Retail loads the record table pointer $gp-relative only in case 4's finish (the bc1f delay slot), hence the
 * GP view there; the scale is a struct member, so case 5's record load can be scheduled before its store.
 */
#include "pvars/joba_arena.h"
#include "structs/moby.h"

extern DL11001b359cGp *g_moby_pool_start_l11 __attribute__((section(".sdata")));
extern DL11001b359cGp *g_moby_l11_table_gp SDATA(D_L11_001B359C);
extern LevelPath *g_paths_l11[];
extern float g_ribbon_scale_target_a __attribute__((sda)), g_ribbon_scale_target_b __attribute__((sda));
extern float g_ribbon_scale_approach_rate __attribute__((sda)), g_ribbon_phase_speed __attribute__((sda));
/* Opens, resizes and closes the ribbon effect by easing its scale over time. */
void joba_update_ribbon_scale(Moby *moby)
{
    JobaArenaVars *state = moby->pvars;
    float previous = state->previous;
    float vector[4] __attribute__((aligned(16)));
    switch (state->crowd_mood) {
    case 1: {
        int i;
        LevelPath *dst;
        LevelPath *src;
        set_identity_rotation_rows(&g_moby_pool_start_l11[state->center_moby].rest[138]);
        previous=1.0f;
        dst=(unsigned char *)g_paths_l11[state->area_path];
        src=(unsigned char *)g_paths_l11[state->source_path];
        for(i=0;i<dst->count;i++) qcopy_nc(&dst->points[i],&src->points[i]);
        g_moby_pool_start_l11[state->center_moby].flags&=0xfffe;
        g_moby_pool_start_l11[state->center_moby].enabled=1;
        g_moby_pool_start_l11[state->center_moby].mask=255;
        state->previous=g_ribbon_scale_target_a;
        state->ribbon_level=0.5f;
        state->crowd_mood=2;
        state->ribbon_phase=0;
        /* Initialization deliberately advances the new animation immediately. */
    }
    case 2:
        ApproachValue(&state->previous,g_ribbon_scale_target_b,g_ribbon_scale_approach_rate);
        if (math_fabs(state->previous-g_ribbon_scale_target_b)<0.01f) state->crowd_mood=3;
        break;
    case 4:
        ApproachValue(&state->previous,g_ribbon_scale_target_a,g_ribbon_scale_approach_rate);
        if (math_fabs(state->previous-g_ribbon_scale_target_a)<0.01f) {
            g_moby_l11_table_gp[state->center_moby].flags|=1;
            g_moby_l11_table_gp[state->center_moby].enabled=0;
            state->crowd_mood=0;
        }
        break;
    case 5:
        state->previous=g_ribbon_scale_target_a;
        g_moby_pool_start_l11[state->center_moby].flags|=1;
        g_moby_pool_start_l11[state->center_moby].enabled=0;
        state->crowd_mood=0;
        break;
    }
    if (previous != state->previous) {
        int i;
        LevelPath *dst;
        Vec4A *vertex;
        dst=(unsigned char *)g_paths_l11[state->area_path];
        for (i=0;i<dst->count;i++) {
            vertex=(unsigned char *)&dst->points[i];
            FastVecSub(vector,vertex,g_moby_pool_start_l11[state->center_moby].position);
            FastVecScale(vector,vector,state->previous/previous);
            FastVecAdd(vertex,g_moby_pool_start_l11[state->center_moby].position,vector);
            vertex->z=g_moby_pool_start_l11[state->center_moby].position[2];
        }
        vec_scale_to_length(&g_moby_pool_start_l11[state->center_moby].rest[138],&g_moby_pool_start_l11[state->center_moby].rest[138],state->previous);
        vec_scale_to_length(&g_moby_pool_start_l11[state->center_moby].rest[154],&g_moby_pool_start_l11[state->center_moby].rest[154],state->previous);
    }
    if (state->crowd_mood==2) {
        int i = 0;
        float *phase = &state->ribbon_phase;
        float *weight = state->weights;
        for(;i<2;i++) {
            float *phase_row = phase + i;
            *phase_row+=g_ribbon_phase_speed*0.016666668f;
            if (*phase_row>1.0f) {
                float random;
                float *weight_row;
                float *opposite;
                *phase_row-=1.0f;
                random = math_random_float_range(0.333f,0.666f);
                weight_row = weight + i;
                opposite = weight + ((i+1)&1);
                *weight_row = *opposite + random;
                if(*weight_row>1.0f) *weight_row-=1.0f;
            }
        }
    }
}
