#include "common.h"
#include "pvars/beam_endpoint_and_particles.h"
#include "structs/moby.h"

extern float g_spinning_moby_rot_rate __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float fast_subtract_rotations(float, float);
extern void gfx_add_draw_callback_first(void *, void *);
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
        fast_subtract_rotations(vars->angle, g_spinning_moby_rot_rate * 0.0003490659f);
    gfx_add_draw_callback_first(gfx_draw_beam_effect_passes, moby);
}
