#include "common.h"
#include "structs/moby.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "game/collision.h"


extern char *moby_get_motion_data(u8 *);
extern CollisionHit g_collision_l05_result;
extern int (*g_collision_hit_callback)(u8 *, void *);

/* Checks if the object hit the world, remembers where and which way it hit, then runs the optional extra hit callback. */
int moby_process_collision_hit(Moby *object, void *context, int keepPosition, int skipCollision)
{
    FlightMotion *vars = moby_get_motion_data(object);
    char *position;
    if (!skipCollision && coll_test_point(position = ((char *)object->position), 0, object, object->bsphere[3] * 0.0009765599970705807f)) {
        if (g_collision_l05_result.moby == 0 || !keepPosition)
            qcopy(position, g_collision_l05_result.pushed.f);
        if (g_collision_l05_result.surface > 0) {
            char *normal = vars->hit_normal;
            ++vars->wall_hits;
            FastVecScale(normal, g_collision_l05_result.normal.f, 0.0009765599970705807f);
            vec_scale_to_length(normal, normal, 1.0f);
        }
    } else {
        vars->wall_hits = 0;
    }
    if (g_collision_hit_callback != 0)
        return g_collision_hit_callback(object, context);
    return 0;
}
