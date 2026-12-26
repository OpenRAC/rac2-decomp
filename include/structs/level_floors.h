#ifndef STRUCTS_LEVEL_FLOORS_H
#define STRUCTS_LEVEL_FLOORS_H
#include "common.h"

/*
 * A level can be cut by height into two or three floors. Enemies on another floor than the
 * current one are not updated (sandfly_update, herd_animal_init).
 */
typedef struct LevelFloors {
    /* 0x00 */ s32 floor; /* the current one: 0 is the lowest */
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 cuts; /* 0: the level has one floor */
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ f32 height; /* between floor 0 and 1 */
    /* 0x2C */ u8 unk_2C[0xC];
    /* 0x38 */ f32 second_height; /* between floor 1 and 2 */
} LevelFloors;

#endif
