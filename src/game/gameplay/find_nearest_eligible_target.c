#include "common.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "pvars/dynamo.h"

/* The moby fields this unit reads. */

/* The result of the last collision line test. */


extern Moby *g_moby_list_head __attribute__((sda));   /* the first moby of the moby list */
extern float g_nearest_search_range;                        /* the search range */
extern CameraSystem g_camera;
extern CollisionHit g_collision_hit;


/* Returns the moby of class 0xCB5 or 0x12EA nearest the hero, not in state 2, that the camera
 * can see: fast_bsphere_check passes and the line from the camera hits nothing, or only the hero
 * or a 0xCB5 moby (or ends within 1.0 of a 0x12EA moby). */
Moby *FindNearestEligibleTarget(Moby *self)
{
    Moby *best = 0;
    Moby *moby = g_moby_list_head;
    float nearest;
    float sphere[4];

    nearest = g_nearest_search_range;
    while (moby != 0) {
        if ((moby->oclass == MOBY_CLASS_FLASHING_RING || moby->oclass == MOBY_CLASS_HIT_SPARK) && moby->state != 2) {
            int accept;

            qcopy(sphere, moby->position);
            sphere[3] = 0.5f;
            if (fast_bsphere_check(sphere, ((DynamoVars *)moby->pvars)->unk_08) != -1) {
                accept = 1;
                if (CollLine((char *)g_camera.pos, moby->position, 6, moby, 0)) {
                    Moby *hit = (Moby *)g_collision_hit.moby;

                    if (hit == 0 || (hit->oclass != MOBY_CLASS_FLASHING_RING && g_hero.moby != hit))
                        accept = 0;
                    if (moby->oclass == MOBY_CLASS_HIT_SPARK &&
                        vec_distance_xy(g_collision_hit.point.f, moby->position) < 1.0f)
                        accept = 1;
                }
                if (accept) {
                    float distance = fast_vec_dist(moby->position, g_hero.moby->position);

                    if (distance < nearest) {
                        nearest = distance;
                        best = moby;
                    }
                }
            }
        }
        moby = moby->next;
    }
    return best;
}
