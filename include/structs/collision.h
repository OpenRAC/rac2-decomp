#ifndef STRUCTS_COLLISION_H
#define STRUCTS_COLLISION_H

#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"

struct Moby;

/* What the last collision test hit. rac1-decomp's record (GPL-3.0): RAC2 has the same one. */
typedef struct CollisionHit {
    s32 mesh; /* 0x00: the triangles of the level */
    u8 *memory; /* 0x04: the joint places of up to 8 mobys, 0x800 bytes for each */
    u8 *mobys; /* 0x08: which mobys those are: 8 times Moby.pose_key and a word that nothing reads */
    s32 next_moby; /* 0x0C: 0 to 7: the place in memory and mobys for the next moby whose joints get worked out */
    /* 0x10: goes up by one with each test but func_L00_001F34F0 (Moby.collision_test); with bit 31 set nothing is
       ever hit */
    u32 flags;
    s32 next_message; /* 0x14: moby_hits is a ring, this one is used next */
    struct Moby *moby; /* 0x18: the moby hit, or 0; for func_L00_001F2BE8 the first of those it found */
    /* 0x1C: above 0 a triangle was hit, of the level or of a moby: 0x1000 + its byte, which is its func_L00_001F3958, its
       sound class << 5 and the 0x80 of COLL_SKIPS_OPEN. Below 0 a shape of a moby was hit: minus the address of its
       CollisionShape. 0 nothing. func_L00_001F2BE8 always writes 0x3F, no ground type */
    s32 surface;
    Vec4 point; /* 0x20: level_coll_hit_point */
    Vec4 pushed; /* 0x30: level_coll_resolved_pos, place after push-out; not from coll_line or func_L00_001F2BE8 */
    Vec4 normal; /* 0x40: away from the surface; its length is not 1 */
    Vec4 corner_0; /* 0x50: of a triangle that was hit, old for a shape; the third corner is at 0x70 */
    Vec4 corner_1; /* 0x60 */
} CollisionHit;

/* The part of a CollisionHit from its moby on, for the symbols that point there. */
typedef struct CollisionHitPart {
    Moby *moby; /* 0x00 */
    s32 surface;
    f32 point[4]; /* 0x08 */
} CollisionHitPart;

#endif /* STRUCTS_COLLISION_H */
