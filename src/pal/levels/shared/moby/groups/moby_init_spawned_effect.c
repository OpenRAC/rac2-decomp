#include "common.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "globals/feltzin_challenge_state.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyInitSpawnedEffectVars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x34];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ u8 pad_1BC[0x4];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8;
} MobyInitSpawnedEffectVars;

extern Cuboid *g_spheres_l05 __attribute__((sda));
extern FeltzinChallengeState g_level_challenge_state_l05;
extern void moby_init_spawned_sub_object_pal(char *object, int flag);

/* Spawns the object's effect: marks the object, takes one record of the shared
   128-byte table by the global index and gives it a random position. */
void moby_init_spawned_effect_pal(Moby *object)
{
    MobyInitSpawnedEffectVars *sub = object->pvars;
    Cuboid *table;
    float radius, yaw, pitch;

    object->state = 1;
    object->flags = object->flags | MOBY_OWN_MATRIX;
    moby_get_motion_data(object)->max_health = 1;
    moby_init_spawned_sub_object_pal(object, 1);
    table = &g_spheres_l05[g_level_challenge_state_l05.count];
    sub->unk_1C8 = 0x64;
    sub->unk_1C0 = -1;
    sub->unk_1C4 = -1;
    sub->unk_180 = 1.0f;
    radius = math_random_float_range(0.0f, table->axes[0][0]);
    yaw = math_random_angle();
    pitch = math_random_angle();
    vec_build_spherical_offset(object->position, radius, yaw, pitch);
    FastVecAdd(object->position, table->position, object->position);
    sub->unk_1B8 = 0;
    object->scale = 0.02f;
}
