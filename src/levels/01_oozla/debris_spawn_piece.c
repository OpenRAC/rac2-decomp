#include "common.h"
#include "pvars/debris_piece.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
extern float math_random_angle(void),math_random_float_range(float,float),FastCos(float),FastSin(float);
extern void func_002A0F48(char *);
typedef struct L01DebrisHeader {
    char pad[0x20];
    unsigned char initialized;
    char pad21[3];
    char *definition;
    int field28;
    float scale;
    unsigned char alpha, flags;
} L01DebrisHeader;
/* Creates one debris piece with a random speed, spin and size, and launches it from the given position. */
char *debris_l01_spawn_piece(Moby *parent,int kind,void *position,void *rotation,int life,int mode,void *velocity,void *spin,void *dimensions,float speed)
{
    float temp[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float matrix[12] __attribute__((aligned(16)));
    Moby *piece=CreateMoby(kind);
    DebrisPieceVars *vars;
    float angle, magnitude;
    if(piece) {
        float scale=parent->scale / parent->pclass->scale;
        vars=piece->pvars;
        ((L01DebrisHeader *)piece)->scale=*(float *)(((L01DebrisHeader *)piece)->definition+0x24)*scale;
        ((L01DebrisHeader *)piece)->flags=1;
        *(long long *)&piece->light=(long long)parent->light;
        piece->state=1;
        qcopy(piece->position,position);
        qcopy(piece->rot,rotation);
        euler_rotation_basis(piece->rot_rows,rotation);
        piece->update_dist=255;
        piece->draw_dist=128;
        vars->sway_phase=math_random_angle();
        vars->fall_speed=speed;
        if(kind==0xA28 /* moby class 2600 */) {
            vars->target_pitch=0.349065899848938f;
            if(speed==0.0f) vars->fall_speed=math_random_float_range(9.0f,15.0f)*0.0002777777845f;
            vars->floor_height=math_random_float_range(-3.0f,-1.5f)*0.0166666675f;
        } else {
            vars->target_pitch=1.5707964897155762f;
            if(!math_random_int_below(1)) vars->target_pitch=-vars->target_pitch;
            if(vars->fall_speed==0.0f) vars->fall_speed=math_random_float_range(9.0f,12.0f)*0.0002777777845f;
            vars->floor_height=math_random_float_range(-100.0f,-200.0f)*0.0166666675f;
        }
        piece->collision=0;
        if(!life) vars->timer=FloatToInt(math_random_float_range(180.0f,240.0f));
        else vars->timer=life;
        *(int *)(((char *)vars)+0x34)=mode;
        if(FastVecLength(velocity)==0.0f) {
            if(FastVecLength(dimensions)==0.0f && *(float *)((char *)dimensions+0xC)==0.0f) angle=math_random_angle();
            else {
                euler_rotation_basis(matrix,rotation);
                matrix_mul_vec3(direction,dimensions,matrix);
                angle=fast_arc_tan(direction[0],direction[1]);
                angle=FastAddRotations(angle,math_random_float_range(-1.047197699546814f,1.047197699546814f));
            }
            magnitude=math_random_float_range(0.7f,1.8f)*0.0166666675f;
            temp[0]=FastCos(angle)*magnitude;
            temp[1]=FastSin(angle)*magnitude;
            temp[2]=0;
            qcopy(vars,temp);
        } else qcopy(vars,velocity);
        if(FastVecLength(spin)==0.0f) {
            temp[2]=math_random_float_range(0.013089971616864204f,0.03199770674109459f);
            qcopy(vars->velocity_10,temp);
        } else qcopy(vars->velocity_10,spin);
        if(FastVecLength(dimensions)==0.0f && *(float *)((char *)dimensions+0xC)==0.0f) {
            qcopy(temp,piece->pclass->bsphere);
            magnitude=piece->scale;
            magnitude*=0.0009765625f;
            FastVecScale(temp,temp,magnitude);
            temp[3]*=magnitude;
            qcopy(((char *)vars)+0x20,temp);
        } else qcopy(((char *)vars)+0x20,dimensions);
        func_002A0F48(piece);
    }
    return piece;
}
