#include "common.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
/* sandfly_move_toward_target_pal, the PAL copy of sandfly_move_toward_target: the same C, where lit 0.00087266474f becomes 0.0010471977f. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/sandfly.h"

/* The EE ABI assigns integer and FP argument registers independently. */
extern float MobySpringTurn(void *, float, float, float, float, void *);

/* Steer toward the selected target, adjust elevation, and apply movement. */
int sandfly_move_toward_target_pal(Moby *object, float turn, float turn_accel, float turn_damp,
                     float accel, float friction, float max_speed, float rise, float stop) {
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
    scaledDistance = distance * PAL_ACCEL(PER_SEC_SQ(1));
    acceleration = accel;
    acceleration *= scaledDistance;
    if (acceleration > accel * PAL_ACCEL(PER_SEC_SQ(1)))
        acceleration = accel * PAL_ACCEL(PER_SEC_SQ(1));
    speed = state->speed;
    speed += acceleration;
    if (distance < speed * 10.0f)
        speed -= friction * speed;
    if (distance < stop)
        result = 8;
    limit = max_speed * PAL_SPEED(PER_SEC(1));
    if (speed > limit)
        speed = limit;
    else if (speed < -limit)
        speed = -limit;
    MobySpringTurn(object,heading,turn*PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                  turn_accel*PAL_ACCEL(DEG_PER_SEC_SQ(1)),turn_damp*PAL_SPEED(DEG_PER_SEC(1)),&state->turn_velocity);
    point[0]=FastCos(heading)*speed*10.0f;
    point[1]=FastSin(heading)*speed*10.0f;
    point[2]=0;
    FastVecAdd(point,point,object->position);
    height=state->height;
    if ((unsigned char)(s8)object->state == SANDFLY_ATTACKS)
        height = height > g_hero.motion.pos[2] ? height : g_hero.motion.pos[2];
    point[2]=coll_find_ground_height((Vec4f *)point,state->goal[2]+3.0f,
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
                                          PAL_ACCEL(DEG_PER_SEC(6)),PAL_ACCEL(DEG_PER_SEC(3)),PAL_ACCEL(DEG_PER_SEC(3)));
    if (result&7) MobySpringTurn(object,heading,turn*2.0943955e-05f,
                                turn_accel*PAL_ACCEL(DEG_PER_SEC_SQ(1)),turn_damp*PAL_SPEED(DEG_PER_SEC(3)),&state->turn_velocity);
    state->speed=speed;
    return result;
}
