#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/leviathan.h"
extern float math_random_float_range(float, float);
extern void moby_transform_joint_point(void *, int, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float math_random_angle(void);
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern void part_spawn_random_direction_effect(void *, float, float);
extern void gfx_draw_billboard_quad(void *, int, int, float, int, float, float);
extern char *part_spawn_fading_drift(void *, void *, int, int, int, int, int, int, float, float, float);

/* Draws the Leviathan's charge-up flash in front of it and shoots sparks outward while the flash grows (PAL version). */
void leviathan_draw_charge_flash_pal(Moby *obj)
{
    float mat[16] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    float vel[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    LeviathanVars *state = obj->pvars;
    float primary_radius, secondary_radius, phase;
    int particle_type;

    moby_transform_joint_point(obj, 0, mat);
    qcopy(pos, mat + 12);
    vec_scale_to_length(scaled, mat, 0.25f);
    FastVecAdd(pos, pos, scaled);
    pos[2] += 2.0f;
    primary_radius = state->primary_radius * 2.0f;
    phase = math_random_angle();
    gfx_draw_billboard_quad(pos, 0x31, 0x60804020, primary_radius, 1, 0.08f, phase);
    secondary_radius = state->primary_radius;
    secondary_radius *= 1.5f;
    gfx_draw_billboard_quad(pos, 0x31, 0x80808080, secondary_radius, 1, 0.08f, math_random_angle());
    state->primary_radius += 0.03f;
    if (state->primary_radius < 1.15f) {
        float *particle_pos = point;
        float *particle_vel = vel;
        int i;

        for (i = 19; i >= 0; i--) {
            particle_type = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            part_spawn_random_direction_effect(particle_pos, 2.5f, 3.0f);
            FastVecAdd(particle_pos, particle_pos, pos);
            FastVecSub(particle_vel, pos, particle_pos);
            vec_scale_to_length(particle_vel, particle_vel, 0.060000002f);
            part_spawn_fading_drift(particle_pos, particle_vel, 25, 0x804020, particle_type, 0, 127, 5,
                          math_random_float_range(0.2f, 0.5f) * 210000.0f, 126000.0078125f, 0.0f);
        }
    }
}

