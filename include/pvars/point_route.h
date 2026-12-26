#ifndef PVARS_POINT_ROUTE_H
#define PVARS_POINT_ROUTE_H

#include "structs/moby_blocks.h"

/*
 * Class 3970.
 * Its update: moby_follow_point_route.
 */
typedef struct PointRouteVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 sound_1C0;
    /* 0x1C4 */ s32 sound_1C4;
    /* 0x1C8 */ s32 timer; /* 120: maybe frames */
    /* 0x1CC */ u8 pad_1CC[0x4];
} PointRouteVars;

typedef char PointRouteVarsSizeCheck[(sizeof(PointRouteVars) == 0x1D0) ? 1 : -1];

#endif /* PVARS_POINT_ROUTE_H */
