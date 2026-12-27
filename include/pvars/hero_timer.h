#ifndef PVARS_HERO_TIMER_H
#define PVARS_HERO_TIMER_H

#include "common.h"

struct Moby;

/*
 * The hero's own variables: the time that the bar on the screen shows.
 * Its function: hero_handle_hit_object_contact.
 */
typedef struct HeroTimerVars {
    /* 0x00 */ u8 pad_00[0x3BC];
    /* 0x3BC */ s16 time_left; /* in frames */
    /* 0x3BE */ s16 time_full;
} HeroTimerVars;

#endif /* PVARS_HERO_TIMER_H */
