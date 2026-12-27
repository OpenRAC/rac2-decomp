#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"

#include "pvars/shot_spawn.h"
#include "structs/moby.h"

extern void *SpawnExplosion_pal(float, float, void *, int, int, int, int, int, int, int, int, int, int, void *);
extern char *tumbling_debris_create_pal(void *, void *, int, int);
extern void *g_turret_target_moby_l00 MACRO_ADDR;
extern int g_shot_fragment_count __attribute__((sda));

/* Build a surface-aligned frame, then launch the configured number of fragments. */

void shot_spawn_fragments_pal(Moby *object) {
    float basis[3][4];
    float perpendicular[4];
    float direction[4];
    ShotSpawnVars *state = object->pvars;
    char *position = object->position;
    char *fragment;
    float explosion_size = 0.7f;
    float heading;
    float elevation;
    float speed;
    int i;
    int j;

    PlayMobySound(0, 0, object);
    for (j = 1; j >= 0; j--) {
        SpawnExplosion_pal(explosion_size, 20.0f, object->position, 1, 14, 10, 15, 10, 20, 1,
                       0, 1, 0, g_turret_target_moby_l00);
        explosion_size += 0.3f;
    }
    moby_get_facing_direction(position, basis[2]);
    perpendicular[0] = basis[2][2];
    perpendicular[1] = basis[2][2];
    perpendicular[2] = -(basis[2][0] + basis[2][1]);
    vec_scale_to_length(basis[0], perpendicular, 1.0f);
    FastVecCross(basis[1], basis[0], basis[2]);
    basis[0][3] = basis[1][3] = basis[2][3] = 0.0f;
    for (i = 0; i < g_shot_fragment_count; i++) {
        heading = math_random_angle();
        if (state->mode != 0) {
            elevation = math_random_float_range(DEG(40), DEG(75));
            speed = math_random_float_range(4.0f, 12.0f) * PAL_SPEED(PER_SEC(1));
        } else {
            elevation = math_random_float_range(DEG(50), DEG(90));
            speed = math_random_float_range(4.0f, 9.0f) * PAL_SPEED(PER_SEC(1));
        }
        vec_build_spherical_offset(direction, speed, heading, elevation);
        direction[3] = 0.0f;
        matrix_mul_vec3(direction, direction, basis);
        fragment = tumbling_debris_create_pal(position, direction, i, state->mode);
        if (fragment != 0) *(int *)(fragment + 0xB8) = (int)object->parent;
    }
    effect_slot_free(state->effect_slot);
}
