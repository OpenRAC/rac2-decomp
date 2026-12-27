#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/beam_endpoint_and_particles.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"

/* projectile_l02_spawn_pal, the PAL copy of projectile_l02_spawn: the same C, where scale FloatToInt(g_projectile_range / step). */

/* projectile_l02_spawn_pal is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it;
   -g gives the two nops retail has before its `div.s` (a -g unit's line labels). */


extern void moby_rebuild_frame_from_transform(u8 *);
extern float g_projectile_start_value __attribute__((sda));
extern float g_projectile_l02_speed __attribute__((sda));
extern float g_projectile_range __attribute__((sda));

/* Creates a projectile moby at the given position, flying along the direction, and plays its launch sound. (PAL: 50 Hz speed scale) */
u8 *projectile_l02_spawn_pal(u8 *position, int target_id, u8 *direction, float damage) {
    Moby *projectile = CreateMoby(MOBY_CLASS_BEAM_ENDPOINT_AND_PARTICLES);
    BeamEndpointAndParticlesVars *vars;
    int frame_count;
    float step;

    if (projectile != 0) {
        projectile->state = 0;
        projectile->update_dist = 0xFF;
        step = g_projectile_l02_speed * PAL_SPEED(PER_SEC(1));
        vars = projectile->pvars;
        vars->speed = damage;
        vec_scale_to_length(vars->velocity, direction, step);
        vec_copy(projectile->position, position);
        vec_copy(projectile->rot_rows, vars->velocity);
        FastVecCross(projectile->rot_rows[1], projectile->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(projectile->rot_rows[1], projectile->rot_rows[1], -1.0f);
        FastVecCross(projectile->rot_rows[2], projectile->rot_rows[1], projectile->rot_rows);
        step = g_projectile_l02_speed * PAL_SPEED(PER_SEC(1));
        frame_count = PAL_FRAMES(FloatToInt(g_projectile_range / step));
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
