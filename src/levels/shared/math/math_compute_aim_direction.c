#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"

/* math_compute_aim_direction is a unit of its own: the 16-byte constant the level copies into
   the local vector needs the opt-in grouped quadword-copy profile (-frac2-qcopy,
   config/cflags.txt), which gives retail's `lui $v1 ; addiu $v1 ; lq $v0,0($v1) ;
   sq $v0,0($sp)`. The default profile keeps the address in $v0 and the quadword in
   $v1, the two registers swapped.

   The block is built from the level's stored vectors, placed, and the reach against
   the level's limit decides the near or the far branch. */


extern CollisionHit g_collision_hit_l00;
/* The input at +0x230 and the lower vector share this measured data block. */
extern CameraSystem g_camera_l00;


/* Works out a smooth aim direction from the level's stored vectors, bending it toward a fixed direction when it is close, or straight to it otherwise. */
void math_compute_aim_direction(char *result, char *target, float blend, float lookAhead, float maxAngle)
{
    char *origin = (char *)g_camera_l00.matrix[0];
    char probe[16];
    char axis[16];
    float alignment;

    vec_scale_to_length(probe, origin, lookAhead);
    origin -= 0x230;
    FastVecAdd(probe, probe, origin);
    if (CollLine(origin, probe, 0, g_hero.moby, 0) != 0)
        vec_copy(probe, ((u8 *)&g_collision_hit_l00 + 0x20));
    FastVecSub(result, probe, target);
    vec_scale_to_length(result, result, 1.0f);
    alignment = FastVecDot(result, g_hero.facing);
    if (alignment < FastCos(maxAngle)) {
        FastVecCross(axis, result, g_hero.facing);
        math_apply_axis_rotation_to_quat(result, g_hero.facing, axis, maxAngle);
        vec_scale_to_length(result, result, blend);
    } else {
        FastVecScale(result, result, blend);
    }
}
