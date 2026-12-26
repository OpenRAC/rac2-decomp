#include "common.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"

extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(float *, float *, float *);
extern float FastVecLength(float *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecScale(void *, void *, float);
extern int PlayMobySound(int, int, void *);
extern float math_ease_out_quad(float);
extern int moby_move_and_collide(void *, void *, int, float, float, float);
extern float MobySpringTurn(void *, float, float, float, float, void *);
extern char g_effect_target_records[];

/* Steps the follower's weight toward its goal and blends the state vectors; returns 1 on arrival. */
int actor_move_toward_goal(Moby *moby, float accel, float maxSpeed, float targetYaw, float blend)
{
    char *handleRecord;
    float distance;
    float speed;
    NotakPathGunnerVars *vars = moby->pvars;
    int done = 0;
    float maxStep = maxSpeed * 0.016666668f;
    float brakeRatio;
    char *velocity;
    float toGoal[4];
    float accelStep = accel * 0.00027777778f;

    FastVecSub(toGoal, vars->unk_220, moby->position);
    distance = FastVecLength(toGoal);
    speed = FastVecLength(vars->movement);
    handleRecord = g_effect_target_records + vars->sound * 0x70;
    brakeRatio = speed / accelStep;
    if (*(char **)(handleRecord + 0x88) != moby || *(unsigned char *)(handleRecord + 0x74) == 0)
        vars->sound = PlayMobySound(0, 4, moby);
    if (distance < speed * brakeRatio) {
        speed -= accelStep;
        done = 1;
    } else {
        speed += accelStep * math_ease_out_quad((maxStep - speed) / maxStep);
    }
    vec_scale_to_length(toGoal, toGoal, speed);
    velocity = vars->movement;
    FastVecScale(velocity, velocity, blend);
    FastVecScale(toGoal, toGoal, 1.0f - blend);
    FastVecAdd(velocity, velocity, toGoal);
    moby_move_and_collide(moby, velocity, 0, 0.0f, 1.5f, 0.0f);
    MobySpringTurn(moby, targetYaw, 0.0005817765f, 0.0017453294713050127f, 0.03490659222006798f, (char *)vars + 0x25C);
    return done;
}
