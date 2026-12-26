#include "names.h"
/* func_L11_004461E8 (11_joba): scale state machine at state+0x1FA. Case 1 copies the source vertex rows and
 * opens the record; cases 2 and 4 ease the scale at 0x1BC toward its target; case 5 snaps it closed. A scale
 * change rescales the vertex rows and the record's two vectors, and state 2 advances the two phase/weight rows.
 * Retail loads the record table pointer $gp-relative only in case 4's finish (the bc1f delay slot), hence the
 * GP view there; the scale is a struct member, so case 5's record load can be scheduled before its store.
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RibbonScaleVars {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ s32 unk_D0;
    /* 0xD4 */ f32 unk_D4;
    /* 0xD8 */ u8 pad_D8[0xE0];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ u8 pad_1BC[0xC];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ u8 pad_1D0[0x2A];
    /* 0x1FA */ s16 unk_1FA;
} RibbonScaleVars;

typedef struct { u8 pad0[0x10]; float position[4]; u8 pad20[0x11]; u8 enabled; u16 mask, flags; u8 rest[0xCA]; } JobaRecord461E8;
typedef struct { u8 pad0[0x1bc]; float scale; } JobaState461E8;
#define SCALE(p) (((JobaState461E8 *)(p))->scale)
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
    RibbonScaleVars *state = moby->pvars;
    float previous = SCALE((u8 *)state);
    float vector[4] __attribute__((aligned(16)));
    switch (state->unk_1FA) {
    case 1: {
        int i;
        u8 *dst, *src;
        set_identity_rotation_rows((u8 *)&g_moby_l11_table[state->unk_1B8]+0xc0);
        previous=1.0f;
        dst=g_path_l11_table[state->unk_1C8];
        src=g_path_l11_table[state->unk_1CC];
        for(i=0;i<*(int *)(dst + 0);i++) qcopy_nc(dst+16+i*16,src+16+i*16);
        g_moby_l11_table[state->unk_1B8].flags&=0xfffe;
        g_moby_l11_table[state->unk_1B8].enabled=1;
        g_moby_l11_table[state->unk_1B8].mask=255;
        SCALE((u8 *)state)=g_ribbon_scale_target_a;
        state->unk_D4=0.5f;
        state->unk_1FA=2;
        state->unk_D0=0;
        /* Initialization deliberately advances the new animation immediately. */
    }
    case 2:
        ApproachValue(&SCALE((u8 *)state),g_ribbon_scale_target_b,g_ribbon_scale_approach_rate);
        if (math_fabs(SCALE((u8 *)state)-g_ribbon_scale_target_b)<0.01f) state->unk_1FA=3;
        break;
    case 4:
        ApproachValue(&SCALE((u8 *)state),g_ribbon_scale_target_a,g_ribbon_scale_approach_rate);
        if (math_fabs(SCALE((u8 *)state)-g_ribbon_scale_target_a)<0.01f) {
            D_L11_001B359C_GP[state->unk_1B8].flags|=1;
            D_L11_001B359C_GP[state->unk_1B8].enabled=0;
            state->unk_1FA=0;
        }
        break;
    case 5:
        SCALE((u8 *)state)=g_ribbon_scale_target_a;
        g_moby_l11_table[state->unk_1B8].flags|=1;
        g_moby_l11_table[state->unk_1B8].enabled=0;
        state->unk_1FA=0;
        break;
    }
    if (previous != SCALE((u8 *)state)) {
        int i;
        u8 *dst, *vertex;
        dst=g_path_l11_table[state->unk_1C8];
        for (i=0;i<*(int *)(dst + 0);i++) {
            vertex=dst+16+i*16;
            FastVecSub(vector,vertex,(u8 *)&g_moby_l11_table[state->unk_1B8]+16);
            FastVecScale(vector,vector,SCALE((u8 *)state)/previous);
            FastVecAdd(vertex,(u8 *)&g_moby_l11_table[state->unk_1B8]+16,vector);
            *(float *)(vertex + 8)=*(float *)(((u8 *)&g_moby_l11_table[state->unk_1B8]) + 0x18);
        }
        vec_scale_to_length((u8 *)&g_moby_l11_table[state->unk_1B8]+0xc0,(u8 *)&g_moby_l11_table[state->unk_1B8]+0xc0,SCALE((u8 *)state));
        vec_scale_to_length((u8 *)&g_moby_l11_table[state->unk_1B8]+0xd0,(u8 *)&g_moby_l11_table[state->unk_1B8]+0xd0,SCALE((u8 *)state));
    }
    if (state->unk_1FA==2) {
        int i = 0;
        float *phase = &state->unk_D0;
        float *weight = (float *)((u8 *)state + 0xD8);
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
