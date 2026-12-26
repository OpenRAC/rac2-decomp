#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingObjectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 unk_10;
} FallingObjectVars;

extern f32 g_falling_object_target_scale __attribute__((sda));
extern f32 g_falling_object_scale_blend __attribute__((sda));
extern f32 g_falling_object_spin_rate __attribute__((sda));
extern f32 g_falling_object_collision_radius __attribute__((sda));
extern u8 *g_hit_l01_result __attribute__((nosda));
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_debris_burst(void *);
extern void anim_start_blended(void *, s32, s32, s32);
extern f32 level_get_water_height(void);
/* EE argument banks retain three integer arguments and one float argument. */
extern s32 coll_test_point(void *, s32, f32, s32);
extern void part_l01_spawn_explosion_particles(void *, void *);
extern int coll_cast_object_line(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern void vec_scale_to_length(void *, void *, f32);
extern void DeleteMoby(void *);
extern void part_queue_ground_shadow(void *, f32);
/* Moves a falling object each frame and removes it when it lands or leaves the level. */
void falling_l01_object_update(Moby *obj) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    FallingObjectVars *state = obj->pvars;
    f32 height;
    obj->scale += (obj->pclass->scale * g_falling_object_target_scale - obj->scale) * g_falling_object_scale_blend;
    qcopy(pos, obj->position);
    FastVecAdd(obj->position, obj->position, state);
    part_spawn_debris_burst(obj);
    if ((obj->anim_flags & MOBY_ANIM_ENDED) && obj->next_seq != 1) anim_start_blended(obj, 1, 0, 10);
    height = level_get_water_height();
    if ((coll_test_point(obj->position, 0, g_falling_object_collision_radius, state->unk_10) &&
          (!g_hit_l01_result || *(s16 *)(g_hit_l01_result + 0xAA) != 0x660)) || obj->position[2] < height) {
        part_l01_spawn_explosion_particles(obj, state);
        qcopy(bottom, obj->position);
        bottom[2] -= 6.0f;
        coll_cast_object_line((s32)g_hero.moby, obj->position, bottom, 0.0001f, 1.0f, 1, 0, 1, 0);
        vec_scale_to_length(state, state, g_falling_object_collision_radius);
        state->unk_08 = 0;
        FastVecAdd(obj->position, obj->position, state);
        FastVecAdd(bottom, bottom, state);
        coll_cast_object_line((s32)g_hero.moby, obj->position, bottom, 0.0001f, 1.0f, 1, 0, 1, 0);
        DeleteMoby(obj);
    } else {
        *(f32 *)&state->unk_08 -= g_falling_object_spin_rate * 0.00027777778450399637f;
        if (obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
            obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
            obj->position[2] < 2.0f || obj->position[2] > 1021.0f) { DeleteMoby(obj); return; }
        part_queue_ground_shadow(obj, obj->scale / *(f32 *)(((u8 *)obj->pclass) + 0x24));
    }
}
