#include "structs/moby.h"
#include "names.h"
#include "structs/particle.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float f[4];
} Vector4;

/* What this file reads of the owner's own data. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s16 weapon; /* (assumed) */
} WeaponOwnerVars;

/* The last hit that the collision code found. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ Vector4 position;
} CollisionResult;

extern CollisionResult g_collision_result;
extern Vector4 g_camera_l00_position;

/* The angle of a direction. */
extern Particle *part_spawn_streak_effect(void *position, void *velocity);
extern Particle *part_spawn_trailing_spark(void *position, void *velocity, unsigned int color,
                                           unsigned int color_end, int life, int has_trail, float size);
extern void part_l00_spawn_spark_pairs(Vector4 *position, int count);

/* Throws 20 streaks and 10 sparks in random directions from where a shot hit, and 10 pairs of sparks more for weapon
   43. */
void part_spawn_weapon_impact_sparks(Moby *owner)
{
    Vector4 velocity, position;
    float tilt, unused_heading, pitch;
    int i;

    FastVecSub(&velocity, &g_camera_l00_position, &g_collision_result.position);
    tilt = -fast_arc_tan(vec_length_xy(&velocity), velocity.f[2]);
    /* BUG: nothing uses the heading; the yaws below are turned by the tilt instead (assumed). */
    unused_heading = fast_arc_tan(velocity.f[0], velocity.f[1]);
    for (i = 19; i >= 0; --i) {
        pitch = FastAddRotations(math_random_signed_float_range(0.0f, 3.1415927f), tilt);
        vec_build_spherical_offset(velocity.f, 0.2f,
                                   FastAddRotations(math_random_signed_float_range(0.0f, 3.1415927f), tilt), pitch);
        FastVecScale(&position, &velocity, math_random_float_range(1.0f, 3.0f));
        FastVecAdd(&position, &position, &g_collision_result.position);
        part_spawn_streak_effect(&position, &velocity);
    }
    for (i = 9; i >= 0; --i) {
        position.f[0] = g_collision_result.position.f[0] + math_random_signed_float_range(0.0f, 0.1f);
        position.f[1] = g_collision_result.position.f[1] + math_random_signed_float_range(0.0f, 0.1f);
        position.f[2] = g_collision_result.position.f[2] + math_random_signed_float_range(0.0f, 0.1f);
        pitch = FastAddRotations(math_random_signed_float_range(0.0f, 3.1415927f), tilt);
        vec_build_spherical_offset(velocity.f, 0.05f,
                                   FastAddRotations(math_random_signed_float_range(0.0f, 3.1415927f), tilt), pitch);
        part_spawn_trailing_spark(&position, &velocity, 0x4F007FFF, 0x1FFFFFFF, math_random_int_range(10, 20), 1,
                                  20000.0f);
    }
    if (((WeaponOwnerVars *)owner->pvars)->weapon == 43) {
        part_l00_spawn_spark_pairs(&g_collision_result.position, 10);
    }
}
