#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BotMoveTowardWaypointVars {
    /* 0x00 */ u8 pad_00[0x110];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x10C];
    /* 0x220 */ void *unk_220;
} BotMoveTowardWaypointVars;

extern int func_419B10(void *, void *, int, void *, void *, void *, float, float);
extern void func_32D0F0(void *, int, float);
float bot_compute_speed_from_turn(unsigned char *);

/* Asks where a bot should go next and moves it that way, returning the result of the check. */
int bot_move_toward_waypoint_pal(Moby *object, int index, int use_extra) {
    BotMoveTowardWaypointVars *state = object->pvars;
    float extra = 0.0f;
    float out;
    int result;

    if (use_extra != 0)
        extra = bot_compute_speed_from_turn(object);
    result = func_419B10(state->unk_220, object->position, index, &out, (unsigned char *)state + 0x368, (unsigned char *)state + 0x36C, extra,
                    state->unk_110);
    func_32D0F0(object, index, out);
    return result;
}




