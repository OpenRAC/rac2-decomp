#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/siberius_boss.h"
#include "structs/vector.h"

/* The grouped quadword copy: the R5900 lq/sq pair with both addresses in registers. */

extern void FastVecAdd(u8 *a, u8 *b, u8 *c);

extern void FastVecSub(u8 *a, u8 *b, u8 *c);

extern f32 FastVecLength(void *a);

extern void vec_scale_to_length(void *dst, void *src, f32 scale);

extern s32 CollLine(void *a, void *b, s32 c, void *d, s32 e);

extern void moby_get_pos_rel_parent(u8 *a, void *b);

extern u8 *beam_spawn(u8 *a0, u8 *a1, void *a2, void *a3, f32 a4);

extern int PlayMobySound(s32 a, s32 b, u8 *c);


extern VecQuad g_hit_position;

/* The tool's own spin: the shared vector, the two sampled ones, then the shared pass. */
/* Fires a beam from the boss toward its target: works out the line, stops it at the first thing in the way, and spawns the beam object. */
void boss_fire_beam_attack(Moby *moby)
{
    VecQuad beam_points[3];
    SiberiusBossVars *vars;
    f32 distance;

    vars = moby->pvars;
    PlayMobySound(1, 0, moby);
    moby_transform_joint_to_world(moby, 0, beam_points);
    moby_get_pos_rel_parent(moby, &beam_points[2]);
    FastVecSub(&beam_points[1], &beam_points[2], beam_points);
    distance = FastVecLength(&beam_points[1]);
    vec_scale_to_length(&beam_points[1], &beam_points[1], distance + 2.0f);
    FastVecAdd(&beam_points[1], &beam_points[1], beam_points);
    if (CollLine(beam_points, &beam_points[1], 2, moby, 0) != 0) {
        beam_points[1] = g_hit_position;
    }
    beam_spawn(moby, (s32)(void *)vars->target, beam_points, &beam_points[1], (f32)vars->info.damage);
}
