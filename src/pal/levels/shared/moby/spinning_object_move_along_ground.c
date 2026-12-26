#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningObjectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x24];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} SpinningObjectVars;

typedef int Vector128 __attribute__((mode(TI)));
typedef struct { Vector128 difference, local, previous, velocity, lateral; } MotionWorkspace;
extern float g_spinning_move_length __attribute__((sda));
extern void hero_resolve_stick_direction(int,float);
extern void FastVecSub(void *,void *,void *);
extern void FastVecCross(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void vec_transform_by_object_or_given(char *,char *,char *,char *);
extern void vec_set_length_xy(void *,void *,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern float FastVecDot(void *,void *);
extern float ApproachValue(float *,float,float);
extern void FastVecAdd(void *,void *,void *);
extern void FastMemZero16(void *,int);
extern void vec_clamp_length(float *,float);

/* Moves a spinning object across the ground, pushing it along with the player's facing and
 * tracking how much it has spun (PAL). */
void spinning_object_move_along_ground_pal(Moby *object)
{
    MotionWorkspace local;
    SpinningObjectVars *vars=object->pvars;
    float alignment;
    hero_resolve_stick_direction(0,1.0f);
    qcopy(&local.previous,g_hero.motion.move_dir);
    FastVecSub(&local.difference,g_hero.motion.pos,object->position);
    FastVecCross(g_hero.motion.move_dir,&local.difference,object->rot_rows[2]);
    vec_scale_to_length(g_hero.motion.move_dir,g_hero.motion.move_dir,1.0f);
    vec_transform_by_object_or_given(object,(char *)&local.local,(char *)&local.difference,0);
    vec_set_length_xy(&local.velocity,&local.local,g_spinning_move_length);
    matrix_mul_vec3(&local.velocity,&local.velocity,object->rot_rows);
    alignment=FastVecDot(&local.previous,g_hero.motion.move_dir);
    if (g_hero.stick_magnitude>0.5f && alignment>0.5f)
        ApproachValue(&vars->unk_30,alignment*0.10000001f,0.002f);
    else ApproachValue(&vars->unk_30,0.0f,0.002f);
    if (vars->unk_30!=0.0f) {
        vec_scale_to_length(&local.lateral,g_hero.motion.move_dir,vars->unk_30);
        FastVecAdd(&local.velocity,&local.velocity,&local.lateral);
        vars->unk_34+=vars->unk_30/(vars->unk_08*6.28318548f);
        if (vars->unk_34>1.0f) vars->unk_34=1.0f;
    }
    FastVecAdd(&local.velocity,&local.velocity,object->position);
    FastMemZero16(g_hero.motion.velocity,0xa0);
    FastVecSub(g_hero.motion.velocity,&local.velocity,g_hero.motion.pos);
    vec_clamp_length(g_hero.motion.velocity,0.120000005f);
}
