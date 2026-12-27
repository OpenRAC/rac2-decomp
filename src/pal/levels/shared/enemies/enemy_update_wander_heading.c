#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "pal_units.h"
#include "pal_frames.h"

extern int moby_turn_toward_target_l01_pal(char *, float *);

/* Moves an enemy along a wandering heading: picks new headings now and then, steers back toward its home point when too far, and turns away from the hero when near (PAL). Hand-adapted from moby_wander_around_home_point. */
void enemy_update_wander_heading_pal(Moby *obj, WanderState *wander, MoveController *context)
{
    char *selfPos;
    float probePoint[4];
    float amount;

    int blocked;

    if (wander->turning == 0) {
        wander->yaw = wander->yaw + math_random_signed_float_range(DEG(45), DEG(150));
        wander->turn_timer = math_random_int_range(wander->min_frames, wander->max_frames);
        wander->turning = 1;
    } else {
        StepAngleTowardTarget(&obj->rot[2], 0, wander->yaw, wander->turn_speed);
        if (FastDecTimer(&wander->turn_timer) != 0)
            wander->turning = 0;
    }
    selfPos = obj->position;
    vec_copy(probePoint, selfPos);
    amount = context->max_speed;
    context->max_speed = wander->speed;
    probePoint[0] = probePoint[0] + FastCos(obj->rot[2]) * 2.0f;
    probePoint[1] = probePoint[1] + FastSin(obj->rot[2]) * 2.0f;
    context->max_speed = amount;
    blocked = moby_turn_toward_target_l01_pal(obj, probePoint);
    obj->position[2] = coll_probe_ground_height_below(selfPos, 0, 0.5f);
    amount = vec_distance_xy(selfPos, wander);
    if (blocked != 0 || wander->home_radius < amount) {
        wander->yaw = fast_arc_tan(wander->home[0] - obj->position[0],
                                              wander->home[1] - obj->position[1]);
        wander->turn_timer = math_random_int_range(PAL_FRAMES(30), PAL_FRAMES(90));
        wander->turning = 1;
    } else {
        float limit;

        amount = vec_distance_xy(selfPos, g_hero.motion.pos);
        limit = wander->hero_radius;
        if (amount < limit) {
            amount = amount / limit;
            wander->yaw = math_move_angle_toward_target(wander->yaw,
                    fast_arc_tan(obj->position[0] - g_hero.motion.pos[0],
                                  obj->position[1] - g_hero.motion.pos[1]), amount);
        }
    }
}
