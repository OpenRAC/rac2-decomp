#ifndef PVARS_PULSE_MEMBER_H
#define PVARS_PULSE_MEMBER_H

#include "common.h"

struct Moby;

/*
 * One of a group whose colours go up and down in turn.
 * Its function: object_group_pulse_colors.
 */
typedef struct PulseMemberVars {
    /* 0x00 */ s32 number;
    /* 0x04 */ s32 color;
    /* 0x08 */ s32 dark_color;
    /* 0x0C */ f32 angle;
} PulseMemberVars;

#endif /* PVARS_PULSE_MEMBER_H */
