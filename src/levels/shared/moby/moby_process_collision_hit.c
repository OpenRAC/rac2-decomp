#include "common.h"
#include "structs/moby.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "game/collision.h"


extern FlightMotion *moby_get_flight_motion(u8 *);
extern CollisionHit g_collision_hit_l05;
extern int (*g_collision_hit_callback)(u8 *, void *);

/* Checks if the object hit the world, remembers where and which way it hit, then runs the optional extra hit callback. */
int moby_process_collision_hit(Moby *object, void *context, int keepPosition, int skipCollision)
{
    FlightMotion *vars = moby_get_flight_motion(object);
    char *position;
    if (!skipCollision && coll_test_point(position = ((char *)object->position), 0, object, object->bsphere[3] * 0.00097656f)) {
        if (g_collision_hit_l05.moby == 0 || !keepPosition)
            qcopy(position, g_collision_hit_l05.pushed.f);
        if (g_collision_hit_l05.surface > 0) {
            char *normal = vars->hit_normal;
            ++vars->wall_hits;
            FastVecScale(normal, g_collision_hit_l05.normal.f, 0.00097656f);
            vec_scale_to_length(normal, normal, 1.0f);
        }
    } else {
        vars->wall_hits = 0;
    }
    if (g_collision_hit_callback != 0)
        return g_collision_hit_callback(object, context);
    return 0;
}
