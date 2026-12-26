#include "common.h"
#include "pvars/beam_endpoint_and_particles.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* func_PAL_L02_00426700, the PAL copy of func_L02_004216F0: the same C, where scale func_00283CF0(D_L02_001B1FA4 / step). */

/* func_PAL_L02_00426700 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it;
   -g gives the two nops retail has before its `div.s` (a -g unit's line labels). */


extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern void moby_rebuild_frame_from_transform(u8 *);
extern int PlayMobySound(int, int, void *);
extern float g_projectile_start_value __attribute__((sda));
extern float g_projectile_l02_speed __attribute__((sda));
extern float g_projectile_range __attribute__((sda));

/* Creates a projectile moby at the given position, flying along the direction, and plays its launch sound. (PAL: 50 Hz speed scale) */
u8 *projectile_l02_spawn_pal(u8 *position, int target_id, u8 *direction, float damage) {
    Moby *projectile = CreateMoby(0xD08);
    BeamEndpointAndParticlesVars *vars;
    int frame_count;
    float step;

    if (projectile != 0) {
        projectile->state = 0;
        projectile->update_dist = 0xFF;
        step = g_projectile_l02_speed * 0.020000001f;
        vars = projectile->pvars;
        vars->speed = damage;
        vec_scale_to_length(vars->velocity, direction, step);
        *(VecQuad *)projectile->position = *(VecQuad *)position;
        *(VecQuad *)projectile->rot_rows = *(VecQuad *)vars->velocity;
        FastVecCross(projectile->rot_rows[1], projectile->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], -1.0f);
        FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], projectile->rot_rows);
        step = g_projectile_l02_speed * 0.020000001f;
        frame_count = (((int)(FloatToInt(g_projectile_range / step)) * 5 + 2) / 6);
        vars->timer = frame_count;
        vars->step = 1.0f / IntToFloat(frame_count);
        *(int *)&vars->owner = target_id;
        projectile->state = 0;
        vars->progress = g_projectile_start_value;
        moby_rebuild_frame_from_transform(projectile);
        PlayMobySound(1, 0, projectile);
    }
    return projectile;
}
