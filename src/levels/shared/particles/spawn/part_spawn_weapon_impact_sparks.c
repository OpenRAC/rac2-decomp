#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/collision.h"
#include "pvars/wrench.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"

extern struct Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
    int has_trail, float size);


extern CollisionHit g_collision_hit_l00;
extern CameraSystem g_camera_l00;

/* The angle of a direction. */
extern Particle *part_spawn_streak_effect(void *position, void *velocity);
extern void part_l00_spawn_spark_pairs(Vec4 *position, int count);

/* Throws 20 streaks and 10 sparks in random directions from where a shot hit, and 10 pairs of sparks more for weapon
   43. */
void part_spawn_weapon_impact_sparks(Moby *owner)
{
    Vec4 velocity, position;
    float tilt, unused_heading, pitch;
    int i;

    FastVecSub(&velocity, g_camera_l00.pos, &g_collision_hit_l00.point);
    tilt = -fast_arc_tan(vec_length_xy(&velocity), velocity.f[2]);
    /* BUG: nothing uses the heading; the yaws below are turned by the tilt instead (assumed). */
    unused_heading = fast_arc_tan(velocity.f[0], velocity.f[1]);
    for (i = 19; i >= 0; --i) {
        pitch = FastAddRotations(math_random_signed_float_range(0.0f, PI), tilt);
        vec_build_spherical_offset(velocity.f, 0.2f,
                                   FastAddRotations(math_random_signed_float_range(0.0f, PI), tilt), pitch);
        FastVecScale(&position, &velocity, math_random_float_range(1.0f, 3.0f));
        FastVecAdd(&position, &position, &g_collision_hit_l00.point);
        part_spawn_streak_effect(&position, &velocity);
    }
    for (i = 9; i >= 0; --i) {
        position.f[0] = g_collision_hit_l00.point.f[0] + math_random_signed_float_range(0.0f, 0.1f);
        position.f[1] = g_collision_hit_l00.point.f[1] + math_random_signed_float_range(0.0f, 0.1f);
        position.f[2] = g_collision_hit_l00.point.f[2] + math_random_signed_float_range(0.0f, 0.1f);
        pitch = FastAddRotations(math_random_signed_float_range(0.0f, PI), tilt);
        vec_build_spherical_offset(velocity.f, 0.05f,
                                   FastAddRotations(math_random_signed_float_range(0.0f, PI), tilt), pitch);
        part_spawn_trailing_spark(&position, &velocity, 0x4F007FFF, 0x1FFFFFFF, math_random_int_range(10, 20), 1,
                                  20000.0f);
    }
    if (((WrenchVars *)owner->pvars)->last_sequence == 43) {
        part_l00_spawn_spark_pairs(&g_collision_hit_l00.point, 10);
    }
}
