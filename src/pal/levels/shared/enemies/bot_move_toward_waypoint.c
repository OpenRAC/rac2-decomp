#include "common.h"
#include "pvars/bot.h"
#include "structs/moby.h"

extern int route_query_graph_heading(void *, void *, int, void *, void *, void *, float, float);
extern int moby_step_controller_pal(void *, int, float);
float bot_compute_speed_from_turn(unsigned char *);

/* Asks where a bot should go next and moves it that way, returning the result of the check. */
int bot_move_toward_waypoint_pal(Moby *object, int index, int use_extra) {
    BotVars *state = object->pvars;
    float extra = 0.0f;
    float out;
    int result;

    if (use_extra != 0)
        extra = bot_compute_speed_from_turn(object);
    result = route_query_graph_heading((void *)state->route, object->position, index, &out, &state->route_start, &state->route_end, extra,
                    state->move.radius);
    moby_step_controller_pal(object, index, out);
    return result;
}
