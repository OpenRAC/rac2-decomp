#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"

typedef int Quadword __attribute__((mode(TI)));
extern int math_random_int_range(int, int);
extern float math_random_signed_float_range(float, float);
extern int moby_move_over_ground(char *, char *, float *, int, float, float, float, float);
extern float coll_probe_ground_height_below(char *, int, float);
extern float math_move_angle_toward_target(float, float, float);
extern void StepAngleTowardTarget(float *, int, float, float);
extern int FastDecTimer(char *);
extern float FastCos(float);
extern float FastSin(float);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(char *, char *);

/* Runs the timer state, then integrates a copied position vector through two sine helpers
   and applies the result to the object's 0x24 field, either from the target position or from
   the hero position. The unit needs -frac2-qcopy -frac2-qcopy-barrier so the 16-byte copy
   reaches addiu/lq/sq, and -g for the two nops in front of the division. */
void moby_wander_around_home_point_pal(char *moby, char *home, float speed, float max_step)
{
    Moby *obj = moby;
    WanderState *st = home;
    Quadword *pos;
    float v[4];
    float f;
    float limit;
    int r;

    if (st->turning == 0) {
        st->yaw = st->yaw + math_random_signed_float_range(0.78539824f, 2.6179941f);
        st->turn_timer = math_random_int_range(st->min_frames, st->max_frames);
        st->turning = 1;
    } else {
        StepAngleTowardTarget(&obj->rot[2], 0, st->yaw, st->turn_speed);
        if (FastDecTimer((u8 *)st + 0x2A) != 0)
            st->turning = 0;
    }
    pos = (Quadword *)obj->position;
    *(Quadword *)v = *pos;
    v[0] = v[0] + FastCos(obj->rot[2]) * st->speed;
    v[1] = v[1] + FastSin(obj->rot[2]) * st->speed;
    r = moby_move_over_ground(obj, (char *)pos, v, 0, speed, st->height, max_step, 0.52359885f);
    obj->position[2] = coll_probe_ground_height_below((char *)pos, 0, 0.5f);
    f = vec_distance_xy((char *)pos, st);
    if (r == 0 || st->home_radius < f) {
        st->yaw = fast_arc_tan(st->home[0] - obj->position[0],
                                              st->home[1] - obj->position[1]);
        st->turn_timer = math_random_int_range(25, 75);
        st->turning = 1;
    } else {
        float t;

        f = vec_distance_xy((char *)pos, (&g_hero.motion));
        limit = st->hero_radius;
        if (f < limit) {
            t = f / limit;
            st->yaw = math_move_angle_toward_target(st->yaw,
                    fast_arc_tan(obj->position[0] - g_hero.motion.pos[0],
                                  obj->position[1] - g_hero.motion.pos[1]), t);
        }
    }
}
