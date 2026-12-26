#include "common.h"
#include "pvars/bot.h"
#include "structs/moby.h"

extern int func_419B10(void *, void *, int, void *, void *, void *, float, float);
extern void func_32D0F0(void *, int, float);
float bot_compute_speed_from_turn(unsigned char *);

/* Asks where a bot should go next and moves it that way, returning the result of the check. */
int bot_move_toward_waypoint_pal(Moby *object, int index, int use_extra) {
    BotVars *state = object->pvars;
    float extra = 0.0f;
    float out;
    int result;

    if (use_extra != 0)
        extra = bot_compute_speed_from_turn(object);
    result = func_419B10((void *)state->route, object->position, index, &out, &state->route_start, &state->route_end, extra,
                    state->move.radius);
    func_32D0F0(object, index, out);
    return result;
}

