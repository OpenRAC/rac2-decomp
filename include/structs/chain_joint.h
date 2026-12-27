#ifndef STRUCTS_CHAIN_JOINT_H
#define STRUCTS_CHAIN_JOINT_H

#include "common.h"

/* One joint of a chain that swings. */

/* One 0x30-byte joint of the chain vaporizer_set_chain_joint_offset lays out. */
typedef struct {
    float offset[4];
    float position[4];
    float angle;
    float length;
    float f28;
    float f2c;
} ChainJoint;

#endif
