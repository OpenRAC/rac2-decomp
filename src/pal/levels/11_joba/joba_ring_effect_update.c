#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"

#include "structs/moby.h"
typedef struct {
    float points[8][4];
    s32 count;
    float min_radius;
    float max_radius;
    float max_elevation;
    float min_elevation;
    float f94;
    float f98;
    float f9C;
    float fA0;
    float fA4;
} JobaRingState;
extern Moby *g_damage_target_list[];
extern void joba_ring_effect_draw_sprites(void);

/* Keeps the ring's points inside the configured radial and angular limits. */
void joba_ring_effect_update_pal(Moby *obj)
{
    JobaRingState *state = obj->pvars;
    float *point;
    int i, j;
    float scratch[4];
    float radius, azimuth, elevation, step;

    if (obj->state == 0) {
        if (state->count > 8)
            state->count = 8;
        obj->state = 1;
        for (i = 0; i < state->count; i++) {
            float new_radius, new_azimuth;

            new_radius = math_random_float_range(state->min_radius, state->max_radius);
            new_azimuth = math_random_angle();
            vec_build_spherical_offset(state->points[i], new_radius, new_azimuth, math_random_angle());
            FastVecAdd(state->points[i], obj->position, state->points[i]);
        }
    }

    if (obj->state == 1) {
        gfx_add_draw_callback_third(joba_ring_effect_draw_sprites, (char *)obj);
        for (j = 0; j < state->count; j++) {
            point = state->points[j];
            FastVecSub(scratch, obj->position, point);
            azimuth = fast_arc_tan(point[0] - obj->position[0], point[1] - obj->position[1]);
            elevation = fast_arc_tan(vec_distance_xy(obj->position, point),
                                      point[2] - obj->position[2]);
            azimuth = fast_subtract_rotations(azimuth, state->f9C * DEG(1));
            elevation = fast_subtract_rotations(elevation,
                                      math_random_signed_float_range(state->fA4, state->fA0) * DEG(1));
            if (state->max_elevation < elevation)
                elevation = state->max_elevation;
            if (elevation < state->min_elevation)
                elevation = state->min_elevation;

            radius = fast_vec_dist(obj->position, point);
            step = math_random_signed_float_range(state->f98 * PAL_SPEED(PER_SEC(1)), state->f94 * PAL_SPEED(PER_SEC(1)));
            radius += step;
            if (state->max_radius < radius)
                radius = state->max_radius;
            if (radius < state->min_radius)
                radius = state->min_radius;

            vec_build_spherical_offset(point, radius, azimuth, elevation);
            FastVecAdd(point, obj->position, point);
        }
    }
}
