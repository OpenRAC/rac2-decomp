#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "pvars/falling_object2852.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/particles.h"


extern f32 g_falling_object_target_scale __attribute__((sda));
extern f32 g_falling_object_scale_blend __attribute__((sda));
extern f32 g_falling_object_spin_rate __attribute__((sda));
extern f32 g_falling_object_collision_radius __attribute__((sda));
extern CollisionHit g_collision_hit_l01 __attribute__((nosda));
extern void part_spawn_debris_burst(void *);
extern f32 level_get_water_height(void);
/* EE argument banks retain three integer arguments and one float argument. */
extern s32 coll_test_point(void *, s32, f32, s32);
extern void part_spawn_explosion_particles_l01(void *, void *);
extern int coll_cast_object_line(Moby *, void *, void *, s32, f32, f32, s32, s32, s32);
/* Moves a falling object each frame and removes it when it lands or leaves the level. */
void falling_object_update_l01(Moby *obj) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    FallingObject2852Vars *state = obj->pvars;
    f32 height;
    obj->scale += (obj->pclass->scale * g_falling_object_target_scale - obj->scale) * g_falling_object_scale_blend;
    qcopy(pos, obj->position);
    FastVecAdd(obj->position, obj->position, state);
    part_spawn_debris_burst(obj);
    if ((obj->anim_flags & MOBY_ANIM_ENDED) && obj->next_seq != 1) anim_start_blended(obj, 1, 0, 10);
    height = level_get_water_height();
    if ((coll_test_point(obj->position, 0, g_falling_object_collision_radius, state->owner) &&
          (!(u8 *)g_collision_hit_l01.moby || g_collision_hit_l01.moby->oclass != MOBY_CLASS_HIT_RELAY)) || obj->position[2] < height) {
        part_spawn_explosion_particles_l01(obj, state);
        qcopy(bottom, obj->position);
        bottom[2] -= 6.0f;
        coll_cast_object_line(g_hero.moby, obj->position, bottom, 1, 0.0001f, 1.0f, 0, 1, 0);
        vec_scale_to_length(state, state, g_falling_object_collision_radius);
        state->velocity_z = 0;
        FastVecAdd(obj->position, obj->position, state);
        FastVecAdd(bottom, bottom, state);
        coll_cast_object_line(g_hero.moby, obj->position, bottom, 1, 0.0001f, 1.0f, 0, 1, 0);
        DeleteMoby(obj);
    } else {
        *(f32 *)&state->velocity_z -= g_falling_object_spin_rate * 0.00027777778f;
        if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
            obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
            obj->position[2] < 2.0f || obj->position[2] > 1021.0f) { DeleteMoby(obj); return; }
        part_queue_ground_shadow(obj, obj->scale / obj->pclass->scale);
    }
}
