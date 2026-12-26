#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
typedef struct Ent Ent;
typedef struct {
    u8 pad0[0x28];
    unsigned char f28;
    unsigned char f29;
    u8 pad2A[0x6];
    float f30;
    u8 pad34[0x14];
    unsigned char f48;
    u8 pad49[0x1];
    unsigned char f4A;
    u8 pad4B[0x15];
    unsigned char f60;
    unsigned char f61;
    unsigned char f62;
    u8 pad63[0x3];
    unsigned char f66;
    unsigned char f67;
    u8 pad68[0x2];
    unsigned char f6A;
    u8 pad6B[0x1];
    float f6C;
    float f70;
    float f74;
    float f78;
    float f7C;
    float f80;
    float f84;
    short f88;
    u8 pad8A[0x2];
    float f8C;
    u8 pad90[0x8];
    int f98;
    u8 pad9C[0x20];
    unsigned char fBC;
    unsigned char fBD;
    unsigned char fBE;
    unsigned char fBF;
    u8 padC0[0x2];
    unsigned char fC2;
    unsigned char fC3;
    unsigned char fC4;
    u8 padC5[0x1];
    unsigned char fC6;
    u8 padC7[0x95];
    float f15C;
    u8 pad160[0x28];
    unsigned char f188;
    unsigned char f189;
    unsigned char f18A;
    u8 pad18B[0x5];
    int f190;
    int f194;
    int f198;
    int f19C;
    int f1A0;
    int f1A4;
    int f1A8;
    u8 pad1AC[0x4];
    float f1B0;
    u8 pad1B4[0xA];
    short f1BE;
    float f1C0;
} InitState1348;
extern int FloatToInt(f32);
extern f32 func_3278F0(f32, f32);
extern void func_2F9DF0(void *, void *, void *);
extern void vehicle_compute_height_limits(Ent *);
extern int g_frame_l08_counter[] __attribute__((sda));
extern void *g_path_list_table[];
extern float coll_point_depth_in_volumes(void *, int, int, int, int);
extern float path_l01_compute_segment_lengths(void *);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void sandfly_pick_random_target(Ent *);

/* Sets up a new Mutant Sandfly: its health, sizes, timers and start position, and its first state. */
void sandfly_init(Moby *object)
{
    InitState1348 *state = object->pvars;
    float position[4], radius;
    state->f48 = FloatToInt(15.0f);
    state->f4A = FloatToInt(3.2f);
    state->f29 = 1;
    if (!g_frame_l08_counter[0]) **(int **)((char *)state+0x1CC)=0;
    qcopy((char *)state+0x150,object->position);
    vehicle_compute_height_limits((Ent *)object);
    object->position[2]=state->f1B0;
    qcopy((char *)state+0x150,object->position);
    state->f188=object->update_dist;
    *(VecQuad *)position=*(VecQuad *)object->position;
    radius=coll_point_depth_in_volumes(position,state->f190,state->f198,state->f194,-1);
    if(radius>0) object->update_dist=FloatToInt(radius+2.0f);
    state->f188=state->f189=object->update_dist;
    *(VecQuad *)position=*(VecQuad *)object->position;
    radius=coll_point_depth_in_volumes(position,state->f19C,state->f1A4,state->f1A0,-1);
    if(radius>0) state->f188=FloatToInt(radius+2.0f);
    if(state->f1A8!=-1) path_l01_compute_segment_lengths(g_path_list_table[state->f1A8]);
    *(void **)((char *)state+0x10)=(char *)state+0x50;
    state->f60=9; state->f98=-1;
    state->f88=0; state->f6A=0;
    state->f62=state->f61=255; state->f67=state->f66=5;
    state->f6C=0.25f; state->f70=0.13333334028720856f;
    state->f74=0.004166666883975267f; state->f78=0.008333333767950535f;
    state->f7C=0.0027777778450399637f; state->f80=0.3f;
    state->f8C=0.4f;
    state->f84=0;
    state->fBC=1; state->fBD=3; state->fBE=1; state->fBF=3; state->fC2=1; state->fC3=3; state->fC6=1; state->fC4=0;
    state->f1BE=0; state->f28=0; state->f30=0;
    qcopy((char *)state+0x160,object->position);
    state->f1C0=0;
    switch((unsigned char)state->f18A) {
    case 0:
        object->position[2]=state->f1B0-1.7f;
        qcopy((char *)state+0x150,object->position); qzero_nc((char *)state+0x170);
        object->flags&=~MOBY_IS_TARGET;
        if((unsigned char)object->next_seq!=1) anim_start_blended(object,1,0,3);
        object->in_view=0; object->flags|=MOBY_HIDDEN;
        moby_set_state(object,1,-1); break;
    case 1:
        object->position[2]=state->f1B0+2.7f;
        qcopy((char *)state+0x150,object->position); qzero_nc((char *)state+0x170);
        sandfly_pick_random_target((Ent *)object);
        object->flags|=MOBY_IS_TARGET;
        if((unsigned char)object->next_seq!=1) anim_start_blended(object,1,0,3);
        moby_set_state(object,6,0); break;
    case 2:
        qcopy((char *)state+0x170,(char *)state+0xD0);
        func_2F9DF0(object->position,object->position,(char *)state+0x170);
        qcopy((char *)state+0x150,object->position);
        if((unsigned char)object->next_seq!=5) anim_start_blended(object,5,0,3);
        object->in_view=1;
        object->flags=(object->flags|MOBY_IS_TARGET)&~MOBY_HIDDEN;
        moby_set_state(object,4,-1); break;
    }
    state->f15C=func_3278F0(0,1);
}
