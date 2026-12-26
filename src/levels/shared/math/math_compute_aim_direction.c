#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

/* func_L00_0037FA90 is a unit of its own: the 16-byte constant the level copies into
   the local vector needs the opt-in grouped quadword-copy profile (-frac2-qcopy,
   config/cflags.txt), which gives retail's `lui $v1 ; addiu $v1 ; lq $v0,0($v1) ;
   sq $v0,0($sp)`. The default profile keeps the address in $v0 and the quadword in
   $v1, the two registers swapped.

   The block is built from the level's stored vectors, placed, and the reach against
   the level's limit decides the near or the far branch. */

typedef int Quadword __attribute__((mode(TI)));

extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastCos(float);
extern void FastVecCross(void *, void *, void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void FastVecScale(void *, void *, float);

extern Quadword g_hero_l00_position;
/* The input at +0x230 and the lower vector share this measured data block. */
extern char g_camera_l00_position[0x240];



/* Works out a smooth aim direction from the level's stored vectors, bending it toward a fixed direction when it is close, or straight to it otherwise. */
void math_compute_aim_direction(char *result, char *target, float blend, float lookAhead, float maxAngle)
{
    char *origin = g_camera_l00_position + 0x230;
    char probe[16];
    char axis[16];
    float alignment;

    vec_scale_to_length(probe, origin, lookAhead);
    origin -= 0x230;
    FastVecAdd(probe, probe, origin);
    if (CollLine(origin, probe, 0, g_hero.moby, 0) != 0)
        *(Quadword *)probe = g_hero_l00_position;
    FastVecSub(result, probe, target);
    vec_scale_to_length(result, result, 1.0f);
    alignment = FastVecDot(result, (g_hero.facing));
    if (alignment < FastCos(maxAngle)) {
        FastVecCross(axis, result, (g_hero.facing));
        math_apply_axis_rotation_to_quat(result, (g_hero.facing), axis, maxAngle);
        vec_scale_to_length(result, result, blend);
    } else {
        FastVecScale(result, result, blend);
    }
}
