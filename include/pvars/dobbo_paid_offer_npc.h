#ifndef PVARS_DOBBO_PAID_OFFER_NPC_H
#define PVARS_DOBBO_PAID_OFFER_NPC_H

#include "common.h"

/*
 * Class 3600.
 * Its update: UpdateDobboPaidOfferNpc.
 */
typedef struct DobboPaidOfferNpcVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} DobboPaidOfferNpcVars;

typedef char DobboPaidOfferNpcVarsSizeCheck[(sizeof(DobboPaidOfferNpcVars) == 0x10) ? 1 : -1];

#endif /* PVARS_DOBBO_PAID_OFFER_NPC_H */
