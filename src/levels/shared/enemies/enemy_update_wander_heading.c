#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern int math_random_int_range(int, int);
extern float math_random_signed_float_range(float, float);
extern int moby_l01_turn_toward_target(char *, float *);
extern float coll_probe_ground_height_below(char *, int, float);
extern float math_move_angle_toward_target(float, float, float);
extern void StepAngleTowardTarget(float *, int, float, float);
extern int FastDecTimer(char *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(char *, char *);

/* Hand-adapted from func_002AE8C0. */
/* Moves a wandering enemy: picks a new heading when its timer runs out, turns away from walls and edges, and turns away from the hero when close. */
void enemy_update_wander_heading(Moby *obj, WanderState *wander, MoveController *context)
{
    char *selfPos;
    float probePoint[4];
    float amount;

    int blocked;

    if (wander->turning == 0) {
        wander->yaw = wander->yaw + math_random_signed_float_range(0.78539824f, 2.6179941f);
        wander->turn_timer = math_random_int_range(wander->min_frames, wander->max_frames);
        wander->turning = 1;
    } else {
        StepAngleTowardTarget(&obj->rot[2], 0, wander->yaw, wander->turn_speed);
        if (FastDecTimer(&wander->turn_timer) != 0)
            wander->turning = 0;
    }
    selfPos = obj->position;
    *(VecQuad *)probePoint = *(VecQuad *)selfPos;
    amount = context->max_speed;
    context->max_speed = wander->speed;
    probePoint[0] = probePoint[0] + FastCos(obj->rot[2]) * 2.0f;
    probePoint[1] = probePoint[1] + FastSin(obj->rot[2]) * 2.0f;
    context->max_speed = amount;
    blocked = moby_l01_turn_toward_target(obj, probePoint);
    obj->position[2] = coll_probe_ground_height_below(selfPos, 0, 0.5f);
    amount = vec_distance_xy(selfPos, wander);
    if (blocked != 0 || wander->home_radius < amount) {
        wander->yaw = fast_arc_tan(*(float *)((char *)wander + 0x0) - obj->position[0],
                                              wander->home[1] - obj->position[1]);
        wander->turn_timer = math_random_int_range(30, 90);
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
