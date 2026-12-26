#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/sandfly.h"
typedef struct { float f0, f4, f8, fC; } Quad;
extern float vec_distance_xy(void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern f32 coll_find_ground_height(Quad *, f32, f32, f32, f32);
extern void FastVecSub(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float vec_length_xy(void *);
/* The EE ABI assigns integer and FP argument registers independently. */
extern float MobySpringTurn(void *, float, float, float, float, void *);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int moby_move_and_collide(void *, void *, int, float, float, float);
extern float math_turn_angle_toward_target(void *, float, float, float, float, float);

/* Steer toward the selected target, adjust elevation, and apply movement. */
/* Moves the sandfly toward its target: it turns, speeds up and slows down, follows the ground height and reports if it arrived. */
int sandfly_move_toward_target(Moby *object, float turn, float turnAccel, float turnDamp,
                     float accel, float friction, float maxSpeed, float rise, float stop) {
    float delta[4], point[4];
    SandflyVars *state = object->pvars;
    float heading, distance, acceleration, speed, limit, height, pitch;
    float scaledDistance;
    int result = 0;
    heading=fast_arc_tan(state->offset_x-object->position[0],
                          state->offset_y-object->position[1]);
    FastVecSub(delta,&state->offset_x,object->position);
    distance = vec_length_xy(delta);
    distance -= stop;
    if (distance < 0)
        distance = 0;
    scaledDistance = distance * 0.00027777778450399637f;
    acceleration = accel;
    acceleration *= scaledDistance;
    if (acceleration > accel * 0.00027777778450399637f)
        acceleration = accel * 0.00027777778450399637f;
    speed = state->speed;
    speed += acceleration;
    if (distance < speed * 10.0f)
        speed -= friction * speed;
    if (distance < stop)
        result = 8;
    limit = maxSpeed * 0.01666666753590107f;
    if (speed > limit)
        speed = limit;
    else if (speed < -limit)
        speed = -limit;
    MobySpringTurn(object,heading,turn*4.848137450608192e-06f,
                  turnAccel*4.848137450608192e-06f,turnDamp*0.0002908882452175021f,&state->turn_velocity);
    point[0]=FastCos(heading)*speed*10.0f;
    point[1]=FastSin(heading)*speed*10.0f;
    point[2]=0;
    FastVecAdd(point,point,object->position);
    height=state->height;
    if ((unsigned char)(s8)object->state == 8)
        height = height > g_hero.motion.pos[2] ? height : g_hero.motion.pos[2];
    point[2]=coll_find_ground_height((Quad *)point,state->goal[2]+3.0f,
                              state->goal[2]-10.0f,height,state->ground_offset);
    if (vec_distance_xy(object->position,g_hero.motion.pos)<5.0f && point[2]>g_hero.motion.pos[2])
        point[2]=g_hero.motion.pos[2];
    point[2]+=rise;
    pitch=fast_arc_tan(vec_distance_xy(object->position,point),point[2]-object->position[2]);
    vec_build_spherical_offset(state->movement,speed,object->rot[2],pitch);
    object->position[2]+=0.4f;
    result |= moby_move_and_collide(object,state->movement,0,0.0f,0.75f,0.0f);
    object->position[2]-=0.4f;
    object->rot[1]=math_turn_angle_toward_target(&state->pitch_velocity,object->rot[1],pitch,
                                          0.0017453294713050127f,0.0008726647356525064f,0.0008726647356525064f);
    if (result&7) MobySpringTurn(object,heading,turn*1.4544411897077225e-05f,
                                turnAccel*4.848137450608192e-06f,turnDamp*0.0008726647356525064f,&state->turn_velocity);
    state->speed=speed;
    return result;
}
