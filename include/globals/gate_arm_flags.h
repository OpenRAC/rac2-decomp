#ifndef GLOBALS_GATE_ARM_FLAGS_H
#define GLOBALS_GATE_ARM_FLAGS_H
#include "common.h"

/* The record of g_gate_arm_flags: L06ArmFlags flags set. */
typedef struct GateArmFlags {
    /* 0x000 */ u8 pad_000[0x13];
    /* 0x013 */ s8 unk_013;
    /* 0x014 */ s8 unk_014;
} GateArmFlags;

#endif
