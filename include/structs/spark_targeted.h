#ifndef STRUCTS_SPARK_TARGETED_H
#define STRUCTS_SPARK_TARGETED_H

#include "common.h"
#include "structs/moby.h"

/* A spark that flies to a target. */

/* One of the twelve 0xA0-byte records at *g_spark_slot_pool that spark_update_targeted steps for their
   owner: the boot counterpart of the level records effect_update_spark_slots updates. */
typedef struct {
    float out0[4];          /* 0x00: ang0 through the two angle helpers, times amp0 */
    float out1[4];          /* 0x10: the same for ang1 */
    float start[4];         /* 0x20: copied from the owner's position each frame */
    float pos[4];           /* 0x30: follows the target */
    float ang0[3];          /* 0x40 */
    float rate0[3];         /* 0x4C */
    float amp0[3];          /* 0x58 */
    float ang1[3];          /* 0x64 */
    float rate1[3];         /* 0x70 */
    float amp1[3];          /* 0x7C */
    int life;               /* 0x88: timer, frees the record when it expires */
    char *owner;            /* 0x8C */
    Moby *target;           /* 0x90 */
    int time;               /* 0x94: timer, also counts the approach */
    int duration;           /* 0x98 */
    int hit;                /* 0x9C */
} SparkTargetedSlot;

#endif
