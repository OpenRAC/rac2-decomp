#include "common.h"
#include "structs/hit_info.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/impact_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/render.h"

extern float g_rotation_step_degrees __attribute__((sda));
extern int g_ground_effect_texture_a __attribute__((sda));
extern int g_ground_effect_texture_b __attribute__((sda));
extern CollisionHit g_collision_hit_l16;
extern Vec4 g_zero_vector_l16 __attribute__((sda));
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);
extern void gfx_draw_two_layered_sprites(void *);

/* Updates the moving object, handles impact/timeout, and emits its death particles. */
/* Moves a flying shot and removes it with a burst when it hits something or times out. */
void UpdateImpactProjectile(Moby *object)
{
    float position[4];
    HitInfo collision;
    float velocity[4];
    float direction[4];
    ImpactProjectileVars *state = object->pvars;
    float size;
    if (++state->frames > 240) {
        coll_sweep_from_object(object, object->position, 0.6f, 0x10001, state->damage, 0.0f, 0, 1, 0);
        moby_set_state(object, 1, -1);
    }
    switch (object->state) {
    case 0:
        FastVecAdd(position, object->position, state);
        make_hit_descriptor(&collision, object, 1, state, state->damage);
        collision.source_class = (u16)object->oclass;
        if ((CollLine(object->position, position, 0, object, &collision) ||
             coll_test_point(object->position, 0, object, 0.3f)) &&
             ((char *)g_collision_hit_l16.moby == 0 || (char *)g_collision_hit_l16.moby != state->owner)) {
            coll_sweep_from_object(object, object->position, 0.6f, 0x10001, state->damage, 0.0f, 0, 1, 0);
            moby_set_state(object, 1, -1);
            return;
        }
        vec_copy(object->position, position);
        FastVecScale(velocity, state, -0.5f);
        vec_clear_128(direction);
        break;
    case 1:
        size = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(object->position, 15, size * 0.3f, size, g_ground_effect_texture_a, 0, 10, &g_zero_vector_l16, 0.0f, 0);
        part_spawn_ground_effect(object->position, 15, size * 0.04f, size * 0.4f, g_ground_effect_texture_b, 1, -10, &g_zero_vector_l16, 0.0f, 0);
        DeleteMoby(object);
        return;
    }
    math_apply_axis_rotation_to_quat(object->rot_rows[2], object->rot_rows[2], object->rot_rows[1], g_rotation_step_degrees * DEG(1));
    math_apply_axis_rotation_to_quat(object->rot_rows, object->rot_rows, object->rot_rows[1], g_rotation_step_degrees * DEG(1));
    gfx_add_draw_callback_third(gfx_draw_two_layered_sprites, object);
}
