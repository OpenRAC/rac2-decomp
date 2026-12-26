#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "game/collision.h"


/* follower_get_state: owner ABI/declaration review retained. */
extern char *moby_get_motion_data(unsigned char *owner);

#ifndef RAC2_T_V4_FB6552688
#define RAC2_T_V4_FB6552688
#endif


extern void follower_clamp_push_vector(char *);

/* Sets the follower's state number. */
void follower_set_state(unsigned char *owner, unsigned int value)
{
    unsigned int address = (unsigned int)moby_get_motion_data(owner);
    if (address != 0)
        *(unsigned int *)(address + 0x100u) = value;
}

/* Returns the follower's state number, or 0 if it has no data. */
unsigned int follower_get_state(unsigned char *owner)
{
    unsigned int address = (unsigned int)moby_get_motion_data(owner);
    if (address == 0)
        return 0;
    return *(unsigned int *)(address + 0x100u);
}


extern void moby_release_motion_slot(unsigned char *owner);
extern void follower_start_push_from_target(Moby *owner);
extern int g_moby_motion_state_words[];

/* Checks if the follower touches one of the listed hazard spots; if so, it dies and switches to state 13. */
void follower_check_hazard_contact(Moby *owner)
{
    int i;
    unsigned int state;

    if (g_moby_motion_state_words[36] == 0)
        return;
    if (moby_get_motion_data(owner) == 0)
        return;
    state = follower_get_state(owner);
    if (state == 0xB)
        return;
    if (state == 0xD)
        follower_set_state(owner, 1);
    for (i = 0; i < g_moby_motion_state_words[36]; i++) {
        if (coll_is_point_inside_unit_sphere(owner->position, g_moby_motion_state_words[39 + i])) {
            moby_release_motion_slot(owner);
            follower_set_state(owner, 0xD);
            follower_start_push_from_target((char *)owner);
            break;
        }
    }
}

extern char *g_follower_tuning_table __attribute__((sda));

/* Gives the follower a random starting push, clamps it, and sets its life timer to 300. */
void follower_start_random_push(Moby *owner)
{
    FlightMotion *object;
    char *table;
    float randX;
    float randY;

    object = moby_get_motion_data(owner);
    if (object == 0)
        return;
    table = g_follower_tuning_table + g_moby_motion_state_words[0] * 128;
    randX = FastCos(math_random_angle()) * math_random_float_range(0.0f, *(float *)table);
    object->goal[0] = randX;
    randY = FastSin(math_random_angle()) * math_random_float_range(0.0f, *(float *)table);
    object->goal[2] = 0.0f;
    object->goal[1] = randY;
    FastVecAdd(object->goal, (VecQuad *)(table + 0x30), object->goal);
    object->goal[2] = math_random_float_range(-64.0f, 64.0f) + owner->position[2];
    follower_clamp_push_vector((char *)owner);
    object->state_timer = 300;
}

/* Calls randX callee with the object, returns when it fails, otherwise fills randX 16-byte workspace from the object at +192 with 8.0f, hands it to randX second callee through +96, calls randX third, then stores 300 at +304. */
void follower_start_push_from_target(Moby *owner)
{
    VecQuad pushVec;
    char *vars;

    vars = moby_get_motion_data(owner);
    if (vars == 0)
        return;
    vec_scale_to_length(&pushVec, owner->rot_rows, 8.0f);
    FastVecAdd(vars + 96, &pushVec, owner->position);
    follower_clamp_push_vector(owner);
    *(int *)(vars + 0x130) = 300;
}
