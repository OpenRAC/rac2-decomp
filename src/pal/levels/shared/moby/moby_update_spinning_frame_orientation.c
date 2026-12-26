#include "common.h"
#include "pal_units.h"
#include "pvars/beam_endpoint_and_particles.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"

extern float g_spinning_moby_rot_rate __attribute__((sda));
extern void gfx_draw_beam_effect_passes(int);

/* Rebuilds the record's second frame and folds the resident angle step in. */
void moby_update_spinning_frame_orientation_pal(Moby *moby) {
    float buf[4];
    BeamEndpointAndParticlesVars *vars = moby->pvars;
    char *moby_pos = moby->position;
    char *vars_pos = &vars->half_size;

    vec_scale_to_length(buf, vars->velocity, 1.0f);
    math_build_axis_angle_quat(buf, buf, vars->angle);
    FastVecScale(vars_pos, vars, vars->progress);
    vec_rotate_by_quaternion(vars_pos, vars_pos, buf);
    vars->start[0] = -vars->half_size;
    vars->start[1] = -vars->unk_14;
    vars->start[2] = -vars->unk_18;
    FastVecAdd(vars_pos, moby_pos, vars_pos);
    FastVecAdd(vars->start, moby_pos, vars->start);
    vars->angle =
        fast_subtract_rotations(vars->angle, g_spinning_moby_rot_rate * PAL_SPEED(DEG_PER_SEC(1)));
    gfx_add_draw_callback_first(gfx_draw_beam_effect_passes, moby);
}
