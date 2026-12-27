#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/beam_endpoint_and_particles.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"

/* projectile_l02_spawn is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it;
   -g gives the two nops retail has before its `div.s` (a -g unit's line labels). */


extern void moby_rebuild_frame_from_transform(u8 *);
extern float g_projectile_start_value __attribute__((sda));
extern float g_projectile_l02_speed __attribute__((sda));
extern float g_projectile_range __attribute__((sda));

/* Creates a new moving object (moby class 3336) at the given position, aimed along the given direction, and starts it. Returns the new object, or 0 if none could be made. */
u8 *projectile_l02_spawn(u8 *position, int owner, u8 *direction, float speed) {
    Moby *spawned = CreateMoby(MOBY_CLASS_BEAM_ENDPOINT_AND_PARTICLES);
    BeamEndpointAndParticlesVars *vars;
    int steps;
    float frameTime;

    if (spawned != 0) {
        spawned->state = 0;
        spawned->update_dist = 0xFF;
        frameTime = g_projectile_l02_speed * PER_SEC(1);
        vars = spawned->pvars;
        vars->speed = speed;
        vec_scale_to_length(vars->velocity, direction, frameTime);
        vec_copy(spawned->position, position);
        vec_copy(spawned->rot_rows, vars->velocity);
        FastVecCross(spawned->rot_rows[1], spawned->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(spawned->rot_rows[1], spawned->rot_rows[1], -1.0f);
        FastVecCross(spawned->rot_rows[2], spawned->rot_rows[1], spawned->rot_rows);
        frameTime = g_projectile_l02_speed * PER_SEC(1);
        steps = FloatToInt(g_projectile_range / frameTime);
        vars->timer = steps;
        vars->step = 1.0f / IntToFloat(steps);
        *(int *)&vars->owner = owner;
        spawned->state = 0;
        vars->progress = g_projectile_start_value;
        moby_rebuild_frame_from_transform(spawned);
        PlayMobySound(1, 0, spawned);
    }
    return spawned;
}
