#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/joba_beam_shot.h"
extern void joba_effect_update_particles(char *p);
extern float g_effect_offset_angle __attribute__((sda));

/* Rebuilds the state's offset block from its rotation and installs the next handler. */
void joba_effect_prepare_offsets_pal(Moby *moby)
{
    JobaBeamShotVars *vars = moby->pvars;
    float rotation[4];

    vec_scale_to_length(rotation, vars->direction, 1.0f);
    math_build_axis_angle_quat(rotation, rotation, vars->angle);
    FastVecScale(vars->beam_start, vars, vars->progress);
    vec_rotate_by_quaternion(vars->beam_start, vars->beam_start, rotation);
    vars->beam_end[0] = -vars->beam_start[0];
    vars->beam_end[1] = -vars->beam_start[1];
    vars->beam_end[2] = -vars->beam_start[2];
    FastVecAdd(vars->beam_start, moby->position, vars->beam_start);
    FastVecAdd(vars->beam_end, moby->position, vars->beam_end);
    vars->angle = fast_subtract_rotations(vars->angle,
                                         g_effect_offset_angle * PAL_SPEED(DEG_PER_SEC(1)));
    gfx_add_draw_callback_first(joba_effect_update_particles, moby);
}
