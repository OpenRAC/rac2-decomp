#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
/* debris_spawn_piece_l01_pal, the PAL copy of debris_spawn_piece_l01: the same C, where wrap math_random_float_range(180.0f,240.0f) (({e}) * 5.0f + 2.0f) * 0.. */
#include "structs/moby.h"

typedef struct L01DebrisHeader {
    char pad[0x20];
    unsigned char initialized;
    char pad21[3];
    char *definition;
    int field28;
    float scale;
    unsigned char alpha, flags;
} L01DebrisHeader;

/* Creates one debris piece with a random speed, spin and size, and launches it from the given position (PAL: 50 Hz timings). */
char *debris_spawn_piece_l01_pal(Moby *parent,int kind,void *position,void *rotation,int life,int mode,void *velocity,void *spin,void *dimensions,float speed)
{
    float temp[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float matrix[12] __attribute__((aligned(16)));
    Moby *piece=CreateMoby(kind);
    char *vars;
    float angle, magnitude;
    if(piece) {
        float scale=parent->scale / parent->pclass->scale;
        vars=piece->pvars;
        ((L01DebrisHeader *)piece)->scale=*(float *)(((L01DebrisHeader *)piece)->definition+0x24)*scale;
        ((L01DebrisHeader *)piece)->flags=1;
        piece->light=(long long)parent->light;
        piece->state=1;
        qcopy(piece->position,position);
        qcopy(piece->rot,rotation);
        euler_rotation_basis(piece->rot_rows,rotation);
        piece->update_dist=255;
        piece->draw_dist=128;
        *(float *)(vars+0x40)=math_random_angle();
        *(float *)(vars+0x38)=speed;
        if(kind==MOBY_CLASS_DEBRIS_PIECE_2) {
            *(float *)(vars+0x44)=0.3490659f;
            if(speed==0.0f) *(float *)(vars+0x38)=math_random_float_range(9.0f,15.0f)*PAL_ACCEL(PER_SEC_SQ(1));
            *(float *)(vars+0x3C)=math_random_float_range(-3.0f,-1.5f)*0.020000001f;
        } else {
            *(float *)(vars+0x44)=1.5707965f;
            if(!math_random_int_below(1)) *(float *)(vars+0x44)=-*(float *)(vars+0x44);
            if(*(float *)(vars+0x38)==0.0f) *(float *)(vars+0x38)=math_random_float_range(9.0f,12.0f)*PAL_ACCEL(PER_SEC_SQ(1));
            *(float *)(vars+0x3C)=math_random_float_range(-100.0f,-200.0f)*0.020000001f;
        }
        piece->collision=0;
        if(!life) *(int *)(vars+0x30)=FloatToInt(((math_random_float_range(180.0f,240.0f)) * 5.0f + 2.0f) * 0.16666667f);
        else *(int *)(vars+0x30)=life;
        *(int *)(vars+0x34)=mode;
        if(FastVecLength(velocity)==0.0f) {
            if(FastVecLength(dimensions)==0.0f && *(float *)((char *)dimensions+0xC)==0.0f) angle=math_random_angle();
            else {
                euler_rotation_basis(matrix,rotation);
                matrix_mul_vec3(direction,dimensions,matrix);
                angle=fast_arc_tan(direction[0],direction[1]);
                angle=FastAddRotations(angle,math_random_float_range(-DEG(60),DEG(60)));
            }
            magnitude=math_random_float_range(0.7f,1.8f)*PAL_SPEED(PER_SEC(1));
            temp[0]=FastCos(angle)*magnitude;
            temp[1]=FastSin(angle)*magnitude;
            temp[2]=0;
            qcopy(vars,temp);
        } else qcopy(vars,velocity);
        if(FastVecLength(spin)==0.0f) {
            temp[2]=math_random_float_range(PAL_SPEED(PER_SEC(DEG(45))),PAL_SPEED(DEG_PER_SEC(110)));
            qcopy(vars+0x10,temp);
        } else qcopy(vars+0x10,spin);
        if(FastVecLength(dimensions)==0.0f && *(float *)((char *)dimensions+0xC)==0.0f) {
            qcopy(temp,piece->pclass->bsphere);
            magnitude=piece->scale;
            magnitude*=0.0009765625f;
            FastVecScale(temp,temp,magnitude);
            temp[3]*=magnitude;
            qcopy(((char *)vars)+0x20,temp);
        } else qcopy(((char *)vars)+0x20,dimensions);
        refresh_moby_spatial_bounds(piece);
    }
    return piece;
}
