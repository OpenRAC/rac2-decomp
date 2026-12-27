#include "common.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "vector_math.h"
#include "structs/space_mission.h"


extern FlightMotion *moby_get_motion_data(char *object, int flag);


extern void moby_clear_links(char *object);

extern void follower_set_state(char *object, int value);

extern void moby_set_state_value_l05(char *object, int value);

extern void follower_start_random_push(char *object);

extern void space_enemy_reset(char *object);

extern SpaceMissionState g_space_mission_state_l05;

/* Initialises a spawned sub-object from the owner's fields and increments a shared counter, then runs three follow-up calls and conditionally two more. */
void space_enemy_spawn(Moby *object, int flag)
{
    FlightMotion *sub;
    int **slotPtr;

    sub = moby_get_motion_data(object, flag);
    if (sub == 0)
        return;

    object->draw_dist = 511;
    object->update_dist = 255;
    object->flags = object->flags & ~(MOBY_HIDDEN | MOBY_NO_UPDATE);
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
    g_space_mission_state_l05.enemies = g_space_mission_state_l05.enemies + 1;
    moby_clear_links(object);
    follower_set_state(object, 1);
    moby_set_state_value_l05(object, 1);
    if (flag)
        follower_start_random_push(object);
    if (g_space_mission_state_l05.no_enemies == 1)
        space_enemy_reset(object);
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
