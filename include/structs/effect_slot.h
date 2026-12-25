#ifndef STRUCTS_EFFECT_SLOT_H
#define STRUCTS_EFFECT_SLOT_H

#include "structs/moby.h"

/* Keeps which way is up for something that flies, so that it can follow the bend of a round world
   (part_steer_effect_direction; assumed). */
typedef struct {
    /* 0x00 */ f32 up[4];
    /* 0x10 */ f32 ground_weight; /* how much of the bend it follows while g_ground_check_inhibit is set */
    /* 0x14 */ f32 hero_weight; /* while g_hero_effect_inhibit is set */
    /* 0x18 */ f32 attached_weight; /* while the hero is attached to something (assumed) */
    /* 0x1C */ Moby *owner; /* 0: the slot is free */
} EffectSlot __attribute__((aligned(16)));

#define EFFECT_SLOT_COUNT 128

extern EffectSlot g_effect_slot_table[];

#endif /* STRUCTS_EFFECT_SLOT_H */
