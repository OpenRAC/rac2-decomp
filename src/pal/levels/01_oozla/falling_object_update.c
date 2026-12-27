#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"


#include "pvars/falling_object2852.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern f32 g_falling_object_target_scale __attribute__((sda));
extern f32 g_falling_object_scale_blend __attribute__((sda));
extern f32 g_falling_object_spin_rate __attribute__((sda));
extern f32 g_falling_object_collision_radius __attribute__((sda));
extern CollisionHit g_collision_hit_l01 __attribute__((nosda));
extern void part_spawn_debris_burst_pal(void *);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern f32 level_get_water_height_pal(void);
extern s32 coll_test_point(void *, s32, f32, s32);
extern void part_spawn_explosion_particles_l01_pal(void *, void *);
extern int coll_cast_object_line(Moby *, void *, void *, f32, f32, s32, s32, s32, s32);

/* Updates a falling object. It drifts down while spinning and casts a shadow, then bursts into particles when it hits the ground or the water (PAL: 50 Hz rates). */
void falling_object_update_l01_pal(Moby *obj) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    FallingObject2852Vars *state = obj->pvars;
    f32 height;
    obj->scale += (obj->pclass->scale * g_falling_object_target_scale - obj->scale) * g_falling_object_scale_blend;
    qcopy(pos, obj->position);
    FastVecAdd(obj->position, obj->position, state);
    part_spawn_debris_burst_pal(obj);
    if ((obj->anim_flags & MOBY_ANIM_ENDED) && obj->next_seq != 1) anim_start_blended_pal(obj, 1, 0, 10);
    height = level_get_water_height_pal();
    if ((coll_test_point(obj->position, 0, g_falling_object_collision_radius, state->owner) &&
          (!(u8 *)g_collision_hit_l01.moby || g_collision_hit_l01.moby->oclass != MOBY_CLASS_HIT_RELAY)) || obj->position[2] < height) {
        part_spawn_explosion_particles_l01_pal(obj, state);
        qcopy(bottom, obj->position);
        bottom[2] -= 6.0f;
        coll_cast_object_line(g_hero.moby, obj->position, bottom, 0.0001f, 1.0f, 1, 0, 1, 0);
        vec_scale_to_length(state, state, g_falling_object_collision_radius);
        state->velocity_z = 0;
        FastVecAdd(obj->position, obj->position, state);
        FastVecAdd(bottom, bottom, state);
        coll_cast_object_line(g_hero.moby, obj->position, bottom, 0.0001f, 1.0f, 1, 0, 1, 0);
        DeleteMoby(obj);
    } else {
        *(f32 *)&state->velocity_z -= g_falling_object_spin_rate * 0.00040000002f;
        if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
            obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
            obj->position[2] < 2.0f || obj->position[2] > 1021.0f) { DeleteMoby(obj); return; }
        part_queue_ground_shadow(obj, obj->scale / obj->pclass->scale);
    }
}
