#ifndef STRUCTS_VAPORIZER_SPARK_H
#define STRUCTS_VAPORIZER_SPARK_H

#include "structs/vector.h"

/* One of the 120 sparks that the shot of the Vaporizer leaves behind. */
typedef struct VaporizerSpark {
    /* 0x00 */ Vec4 position;
    /* 0x10 */ s16 time_left;
    /* 0x12 */ s16 active; /* 0: the slot is free */
    /* 0x14 */ f32 time_step; /* 1 / time_left at the start */
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 spin;
    /* 0x20 */ f32 start_width;
    /* 0x24 */ f32 end_width;
    /* 0x28 */ f32 start_height;
    /* 0x2C */ f32 end_height;
    /* 0x30 */ f32 pulse_angle;
    /* 0x34 */ f32 pulse_turn;
    /* 0x38 */ f32 pulse_width;
    /* 0x3C */ f32 pulse_height; /* never set */
} VaporizerSpark;

#endif /* STRUCTS_VAPORIZER_SPARK_H */
