#ifndef PVARS_DOBBO_PAID_OFFER_NPC_H
#define PVARS_DOBBO_PAID_OFFER_NPC_H

#include "common.h"

/* Moby.state */
enum DobboPaidOfferNpcState {
    OFFER_NPC_WAITS_TO_MEET = 1,
    OFFER_NPC_FIRST_SCENE = 2,
    OFFER_NPC_WAITS_FOR_ITEM = 3,
    OFFER_NPC_WAITS_TO_MEET_AGAIN = 4,
    OFFER_NPC_SECOND_SCENE = 5,
    OFFER_NPC_WANTS_MORE_BOLTS = 6,
    OFFER_NPC_OFFERS_ITEM = 7,
    OFFER_NPC_SELLS_ITEM = 8,
    OFFER_NPC_IS_DONE = 9
};

/*
 * Class 3600.
 * Its update: UpdateDobboPaidOfferNpc.
 */
typedef struct DobboPaidOfferNpcVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 cuboid;
    /* 0x0C */ u8 pad_0C[0x4];
} DobboPaidOfferNpcVars;

typedef char DobboPaidOfferNpcVarsSizeCheck[(sizeof(DobboPaidOfferNpcVars) == 0x10) ? 1 : -1];

#endif /* PVARS_DOBBO_PAID_OFFER_NPC_H */
