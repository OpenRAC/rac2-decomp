#include "common.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "vector_math.h"
#include "globals/feltzin_challenge_state.h"


extern FlightMotion *moby_get_motion_data(char *object, int flag);


extern void moby_clear_links(char *object);

extern void follower_set_state(char *object, int value);

extern void moby_l05_set_state_value(char *object, int value);

extern void follower_start_random_push(char *object);

extern void moby_reset_action_state(char *object);

extern FeltzinChallengeState g_level_challenge_state_l05;

/* Initialises a spawned sub-object from the owner's fields and increments a shared counter, then runs three follow-up calls and conditionally two more. */
void moby_init_spawned_sub_object(Moby *object, int flag)
{
    FlightMotion *sub;
    int **slotPtr;

    sub = moby_get_motion_data(object, flag);
    if (sub == 0)
        return;

    object->draw_dist = 511;
    object->update_dist = 255;
    object->flags = object->flags & 0xfffc;
    object->collision = object->pclass->collision;
    sub->is_active = 1;
    sub->unk_0F8 = 0;
    vec_clear_128(sub->side_offset);
    sub->unk_10C = 0;
    sub->is_attacking = 0;
    sub->has_side_offset = 0;
    *(int *)(&sub->circle_angle) = 0;
    sub->shows_marker = 1;
    sub->wall_hits = 0;
    slotPtr = object->pvars;
    *(float *)*slotPtr = (float)*(int *)(&sub->max_health);
    g_level_challenge_state_l05.objectives = g_level_challenge_state_l05.objectives + 1;
    moby_clear_links(object);
    follower_set_state(object, 1);
    moby_l05_set_state_value(object, 1);
    if (flag)
        follower_start_random_push(object);
    if (((int *)&g_level_challenge_state_l05)[13] == 1)
        moby_reset_action_state(object);
}

/* The spawned sub-object's stored pointer, or zero. */
/* Returns the stored value of an object, or zero if it has none. */
int moby_get_sub_object_stored_value(char *object, int flag)
{
    FlightMotion *sub = moby_get_motion_data(object, flag);

    if (sub == 0)
        return 0;
    return sub->is_active;
}
