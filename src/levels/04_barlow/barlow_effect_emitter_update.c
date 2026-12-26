#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowEffectEmitterVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *child;
} BarlowEffectEmitterVars;

typedef int BarlowEffectQuad __attribute__((mode(TI)));
typedef union { BarlowEffectQuad q; float f[4]; } BarlowEffectVector;
extern void FastVecScale(void *, void *, float);
extern char *part_spawn_object_following_effect(void *, void *, unsigned int, int, int, int, int, int, float, float);
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, int, int, int, int, int, unsigned char, void *);
extern void SpawnParticleBurst(void *, void *, void *, void *, void *, int, unsigned char);
extern void vec_local_offset_to_world(void *, void *, float, float, float);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void DeleteMoby(void *);
extern float g_barlow_emitter_pieces_a[] SDATA(D_L04_001B1830);
extern float g_barlow_emitter_pieces_b[] SDATA(D_L04_001B1828);
extern float g_barlow_emitter_pieces_c[] SDATA(D_L04_001B1820);
extern int g_barlow_emitter_pieces_param SDATA(D_L04_001B1850);

/* Launches a burst of effects from the object: it spawns a stream, waits, then fires the main burst and removes itself. */
void barlow_effect_emitter_update(Moby *object)
{
    BarlowEffectVector velocity, lower, upper, min_offset, max_offset;
    BarlowEffectEmitterVars *state = object->pvars;
    velocity.q = 0;
    velocity.f[0] = -21.5f;
    switch (object->state) {
    case 0:
        FastVecScale(&velocity, &velocity, object->scale);
        state->child = part_spawn_object_following_effect(&velocity, object, 0x40208080, -1, 1, -1, 0, -1,
                                                object->scale * 5250000.0f, object->scale * 15.0f);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_get_hit(object, 0x4010000, 0) && !*(int *)state) moby_set_state(object, 2, -1);
        object->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(object, g_barlow_emitter_pieces_a, g_barlow_emitter_pieces_b, g_barlow_emitter_pieces_c, 65535, 0, g_barlow_emitter_pieces_param, 8, 65535, 255, 0);
        min_offset.q = 0;
        max_offset.q = 0;
        lower.q = 0;
        upper.q = 0;
        upper.f[0] = lower.f[0] = -15.0f;
        min_offset.f[0] = -10.0f;
        min_offset.f[2] = min_offset.f[1] = -4.0f;
        max_offset.f[0] = -3.0f;
        max_offset.f[1] = 5.0f;
        max_offset.f[2] = 4.0f;
        SpawnParticleBurst(object, &lower, &upper, &min_offset, &max_offset, 45, 0);
        vec_local_offset_to_world(object, &velocity, -21.5f, 0.0f, 0.0f);
        SpawnExplosion(object->position, 0, 25, 20, 20, 20, 45, 1,
                     object->scale * 5.0f, 20.0f, 1, 1, 0, 0);
        DeleteMoby(object);
        break;
    }
}
