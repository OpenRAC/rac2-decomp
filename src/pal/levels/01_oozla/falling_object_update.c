#include "include_asm.h"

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
extern void part_spawn_debris_burst_pal(void *);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern f32 level_get_water_height_pal(void);
extern s32 coll_test_point(void *, s32, f32, s32);
extern void part_l01_spawn_explosion_particles_pal(void *, void *);
extern int coll_cast_object_line(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern void vec_scale_to_length(void *, void *, f32);
extern void DeleteMoby(void *);
extern void part_queue_ground_shadow(void *, f32);

/* Updates a falling object. It drifts down while spinning and casts a shadow, then bursts into particles when it hits the ground or the water (PAL: 50 Hz rates). */
void falling_l01_object_update_pal(Moby *moby) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    FallingObjectVars *state = moby->pvars;
    f32 height;
    moby->scale += (moby->pclass->scale * g_falling_object_target_scale - moby->scale) * g_falling_object_scale_blend;
    qcopy(pos, moby->position);
    FastVecAdd(moby->position, moby->position, state);
    part_spawn_debris_burst_pal(moby);
    if ((moby->anim_flags & MOBY_ANIM_ENDED) && moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 10);
    height = level_get_water_height_pal();
    if ((coll_test_point(moby->position, 0, g_falling_object_collision_radius, state->unk_10) &&
          (!g_hit_l01_result || *(s16 *)(g_hit_l01_result + 0xAA) != 0x660)) || moby->position[2] < height) {
        part_l01_spawn_explosion_particles_pal(moby, state);
        qcopy(bottom, moby->position);
        bottom[2] -= 6.0f;
        coll_cast_object_line((s32)g_hero.moby, moby->position, bottom, 0.0001f, 1.0f, 1, 0, 1, 0);
        vec_scale_to_length(state, state, g_falling_object_collision_radius);
        state->unk_08 = 0;
        FastVecAdd(moby->position, moby->position, state);
        FastVecAdd(bottom, bottom, state);
        coll_cast_object_line((s32)g_hero.moby, moby->position, bottom, 0.0001f, 1.0f, 1, 0, 1, 0);
        DeleteMoby(moby);
    } else {
        *(f32 *)&state->unk_08 -= g_falling_object_spin_rate * 0.00040000002f;
        if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
            moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
            moby->position[2] < 2.0f || moby->position[2] > 1021.0f) { DeleteMoby(moby); return; }
        part_queue_ground_shadow(moby, moby->scale / *(f32 *)(((u8 *)moby->pclass) + 0x24));
    }
}
