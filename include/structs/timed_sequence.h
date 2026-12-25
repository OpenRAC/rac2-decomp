#ifndef STRUCTS_TIMED_SEQUENCE_H
#define STRUCTS_TIMED_SEQUENCE_H

#include "structs/moby.h"

/* The own data of a moby that shows a short scene: the camera goes to a place for some frames. */
typedef struct {
    /* 0x00 */ u8 unk_00[0xAC];
    /* 0xAC */ s16 frame; /* frames since the scene started, 0: none is shown */
    /* 0xAE */ s16 scene; /* its place in the tables, -1: none */
} TimedSequence;

#endif /* STRUCTS_TIMED_SEQUENCE_H */
