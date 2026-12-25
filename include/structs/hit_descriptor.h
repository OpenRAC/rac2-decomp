#ifndef STRUCTS_HIT_DESCRIPTOR_H
#define STRUCTS_HIT_DESCRIPTOR_H

#include "structs/moby.h"

/*
 * What a collision query or QueueMobyImpact is told about a hit. It is the Impact of
 * structs/impact.h from its push on, and the names are the same.
 */
typedef struct {
    /* 0x00 */ f32 push[4]; /* which way it pushes */
    /* 0x10 */ void *source; /* the moby that sent it */
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 strength;
    /* 0x1A */ u16 source_class;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 has_push;
    /* 0x24 */ f32 second_damage; /* the same as damage here (assumed) */
} HitDescriptor;

typedef char HitDescriptorSizeCheck[(sizeof(HitDescriptor) == 0x28) ? 1 : -1];

/* What push[3] is set to in every hit; its meaning is not known. */
#define HIT_PUSH_W 5627.925f

#endif /* STRUCTS_HIT_DESCRIPTOR_H */
