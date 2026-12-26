#ifndef STRUCTS_HERO_ATTACK_H
#define STRUCTS_HERO_ATTACK_H

#include "common.h"

/* One wrench attack (Hero.attack_record is the index). Each level has its own copy of the table. The names are those of
   rac1-decomp, where the record has the same layout. */
typedef struct HeroAttack {
    /* 0x00 */ s32 kind; /* 0 for the swings that chain into each other */
    /* 0x04 */ s32 swing; /* which swing of the chain */
    /* 0x08 */ s32 chain_frame; /* the chain goes on when the next attack starts before this frame */
    /* 0x0C */ s32 buffer_frame; /* a press after this frame starts the next attack */
    /* 0x10 */ s32 next_frame; /* the next attack starts at this frame */
    /* 0x14 */ s32 jump_frame; /* a jump can cut the attack off from this frame */
    /* 0x18 */ s32 end_frame; /* the attack is over at this frame */
    /* 0x1C */ s32 hit_start_frame; /* the wrench hits from this frame */
    /* 0x20 */ s32 hit_end_frame; /* to this one */
    /* 0x24 */ s32 unk_24[2];
} HeroAttack;

#endif /* STRUCTS_HERO_ATTACK_H */
