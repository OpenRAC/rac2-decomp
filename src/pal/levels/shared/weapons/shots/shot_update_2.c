#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} ShotVars;

typedef int TI128 __attribute__((mode(TI)));
typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;
typedef union { TI128 q; float f[4]; } EffectVector;
typedef struct CollisionFilter { Quad16 direction; int owner, mode; u16 unknown18, objectType; float radius; int active; } CollisionFilter;
extern char *g_hit_l11_result NOT_SDA;
extern int g_glow_flare_disabled __attribute__((sda));
extern u32 g_shot_light_sprite __attribute__((sda));
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);
extern void moby_set_state(u8 *, u8, int);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(char *, int, int, float, Quad16 *);
extern int CollLine(void *, void *, int, void *, CollisionFilter *);
extern int coll_test_point(void *, int, void *, float);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern float math_random_float_range(float, float);
extern void *part_spawn_gravity_fade(void *, void *, int, u32, int, int, int, float, float, float, int);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, void *, float, float);
extern void DeleteMoby(void *);
extern void part_draw_shot_glow_sprites(u8 *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);

/* Per-frame update of a moving shot (moby class 3545): flies it forward, explodes it on a hit or after
   240 frames, adds glow effects, and draws it (PAL: 50 Hz timings). */
void shot_l11_update_pal(Moby *object) {
    EffectVector destination;
    CollisionFilter filter;
    EffectVector backward, light;
    ShotVars *data = object->pvars;
    float size, growth, size2, growth2;
    data->unk_24 += 1;
    if (data->unk_24 > 240) {
        coll_sweep_from_object(object, 0.6f, object->position, 0x10001, data->unk_14, 0.0f, 0, 1, 0);
        moby_set_state(object, 1, -1);
    }
    switch (object->state) {
    case 0:
        FastVecAdd(&destination, object->position, data);
        make_hit_descriptor((char *)&filter, (int)object, 1, data->unk_14, (Quad16 *)data);
        filter.objectType = (u16)object->oclass;
        if (CollLine(object->position, &destination, 0, object, &filter) || coll_test_point(object->position, 0, object, 0.3f)) {
            if (!g_hit_l11_result || g_hit_l11_result != data->unk_10) {
                coll_sweep_from_object(object, 0.6f, object->position, 0x10001, data->unk_14, 0.0f, 0, 1, 0);
                moby_set_state(object, 1, -1);
                return;
            }
        }
        qcopy(object->position, &destination);
        FastVecScale(&backward, data, -0.5f);
        if (g_glow_flare_disabled) {
            vec_scale_to_length(&light, data, 0.5f);
            FastVecAdd(&light, object->position, &light);
            size = math_random_float_range(1.2f, 1.45f) * 210000.0f;
            growth = math_random_float_range(0.1f, 0.2f);
            part_spawn_gravity_fade(&light, &backward, 2, g_shot_light_sprite, 3, 127, 47, size, growth * 210000.0f, 0.0f, 0);
            vec_scale_to_length(&light, data, -0.03f);
            FastVecAdd(&light, object->position, &light);
            size2 = math_random_float_range(0.7f, 0.9f) * 210000.0f;
            growth2 = math_random_float_range(0.1f, 0.3f);
            part_spawn_gravity_fade(&light, &backward, 2, g_shot_light_sprite, 7, 127, 47, size2, growth2 * 210000.0f, 0.0f, 0);
        }
        break;
    case 1:
        SpawnExplosion_pal(object->position, 0, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0.25f, 20.0f);
        DeleteMoby(object);
        return;
    }
    gfx_add_draw_callback_third((void (*)(void *))part_draw_shot_glow_sprites, object);
}
