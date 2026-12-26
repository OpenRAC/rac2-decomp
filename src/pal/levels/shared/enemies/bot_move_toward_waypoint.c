#include "common.h"
#include "structs/moby.h"


extern int func_419B10(void *, void *, int, void *, void *, void *, float, float);
extern void func_32D0F0(void *, int, float);
float bot_compute_speed_from_turn(unsigned char *);

/* Asks where a bot should go next and moves it that way, returning the result of the check. */
int bot_move_toward_waypoint_pal(Moby *object, int index, int use_extra) {
    unsigned char *state = object->pvars;
    float extra = 0.0f;
    float out;
    int result;

    if (use_extra != 0)
        extra = bot_compute_speed_from_turn(object);
    result = func_419B10(*(void **)(state + 0x220), object->position, index, &out, state + 0x368, state + 0x36C, extra,
                    *(float *)(state + 0x110));
    func_32D0F0(object, index, out);
    return result;
}




