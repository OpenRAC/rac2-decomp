#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "structs/flight_motion.h"

extern int g_moby_motion_state_words[];

/* Checks if the follower touches one of the listed hazard spots; if so, it dies and switches to state 13. */
void follower_check_hazard_contact_pal(Moby *owner)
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

extern void follower_clamp_push_vector(char *);
extern char *g_follower_tuning_table __attribute__((sda));

/* Gives the follower a random starting push, clamps it, and sets its life timer to 250 (PAL). */
void follower_start_random_push_pal(Moby *owner)
{
    FlightMotion *object;
    char *table;
    float push_x;
    float push_y;

    object = moby_get_motion_data(owner);
    if (object == 0)
        return;
    table = g_follower_tuning_table + g_moby_motion_state_words[0] * 128;
    push_x = FastCos(math_random_angle()) * math_random_float_range(0.0f, *(float *)table);
    object->goal[0] = push_x;
    push_y = FastSin(math_random_angle()) * math_random_float_range(0.0f, *(float *)table);
    object->goal[2] = 0.0f;
    object->goal[1] = push_y;
    FastVecAdd(object->goal, (VecQuad *)(table + 0x30), object->goal);
    object->goal[2] = math_random_float_range(-64.0f, 64.0f) + owner->position[2];
    follower_clamp_push_vector((char *)owner);
    object->state_timer = 250;
}


/* Calls a callee with the object, returns when it fails, otherwise fills a 16-byte workspace from the object at +192 with 8.0f, hands it to a second callee through +96, calls a third, then stores 300 at +304. */
void follower_start_push_from_target_pal(Moby *follower)
{
    VecQuad buf;
    char *motion;

    motion = moby_get_motion_data(follower);
    if (motion == 0)
        return;
    vec_scale_to_length(&buf, follower->rot_rows, 8.0f);
    FastVecAdd(motion + 96, &buf, follower->position);
    follower_clamp_push_vector(follower);
    *(int *)(motion + 0x130) = 250;
}
