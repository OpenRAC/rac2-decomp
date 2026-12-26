#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakRockProjectileVars {
    /* 0x00 */ u8 pad_00[0x19C];
    /* 0x19C */ s32 unk_19C;
} SnivelakRockProjectileVars;

/* The private data of the object, as far as this file uses it. */
typedef struct RockProjectileVars {
    /* 0x00 */ u8 pad_00[0x24C];
    /* 0x24C */ void *unk_24C;
    /* 0x250 */ u8 pad_250[0x14];
    /* 0x264 */ f32 unk_264;
} RockProjectileVars;

typedef int BossQuadword __attribute__((mode(TI)));
extern u8 *g_beam_definition_table;
extern float g_camera_l16_position[4];
extern float g_snivelak_rock_spawn_radius __attribute__((sda));
extern float g_snivelak_rock_spawn_height __attribute__((sda));
extern float g_snivelak_rock_flight_time __attribute__((sda));
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern void moby_init_child_from_parent(u8 *, u8 *);
extern void moby_set_state(u8 *, int, int);
extern void vec_store_helper(void *);
extern int fast_bsphere_check(void *, float);
extern void transform_vector(void *, void *, void *);
extern float FastAddRotations(float, float), FastCos(float), FastSin(float);
extern int FloatToInt(float);
extern void DeleteMoby(void *), func_002A0F48(void *);
extern void debris_l16_piece_update(u8 *);

/* Creates an aimed projectile or a random trajectory across the arena. */
u8 *snivelak_spawn_rock_projectile(Moby *moby, int aimed)
{
    float position[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    RockProjectileVars *state = moby->pvars;
    Moby *object = CreateMoby(0x9b0);
    u8 *motion;
    float angle;
    if (object) {
        moby_init_child_from_parent(object, moby);
        moby_set_state(object, 0, -1);
        motion = object->pvars;
        if (aimed) {
            *(BossQuadword *)object->position = *(BossQuadword *)g_camera_l16_position;
            object->position[2] += 20.0f;
            angle = FastAddRotations(fast_arc_tan(*(float *)(((u8 *)state->unk_24C) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_24C) + 0x14) - object->position[1]), 1.5707964f);
            position[0] = FastCos(angle) * g_snivelak_rock_spawn_radius;
            position[1] = FastSin(angle) * g_snivelak_rock_spawn_radius;
            position[2] = 0.0f;
            FastVecAdd(position, position, moby->position);
            position[2] = state->unk_264 + g_snivelak_rock_spawn_height;
            *(BossQuadword *)(motion + 0x10) = *(BossQuadword *)position;
            FastVecSub(target, position, object->position);
            FastVecScale(motion, target, 1.0f / g_snivelak_rock_flight_time);
            *(int *)(motion + 0x30) = FloatToInt(g_snivelak_rock_flight_time * 1.2f);
        } else {
            SnivelakRockProjectileVars *scatterState = moby->pvars;
            vec_store_helper(position);
            position[0] = math_random_float_range(-1.0f, 1.0f);
            position[2] = math_random_float_range(-1.0f, 1.0f);
            vec_store_helper(target);
            target[0] = math_random_float_range(-1.0f, 1.0f);
            target[2] = math_random_float_range(-1.0f, 1.0f);
            position[1] = math_random_int_below(2) ? 1.0f : -1.0f;
            target[1] = -position[1];
            transform_vector(position, position, g_beam_definition_table + scatterState->unk_19C * 128);
            position[3] = 3.0f;
            if (fast_bsphere_check(position, 255.0f) != -1) { DeleteMoby(object); return 0; }
            transform_vector(target, target, g_beam_definition_table + scatterState->unk_19C * 128);
            *(BossQuadword *)object->position = *(BossQuadword *)position;
            *(BossQuadword *)(motion + 0x10) = *(BossQuadword *)target;
            FastVecSub(motion, target, position);
            FastVecScale(motion, motion, 0.0016666667f);
            *(int *)(motion + 0x30) = 600;
        }
        object->rot[2] = fast_arc_tan(*(float *)motion, *(float *)(motion + 4));
        *(void (**)(u8 *))&object->update = debris_l16_piece_update;
        func_002A0F48(object);
    }
    return object;
}
