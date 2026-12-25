#ifndef STRUCTS_CAMERA_VIEW_H
#define STRUCTS_CAMERA_VIEW_H

#include "common.h"

/*
 * The parts of the camera state that effects use. Each level has its own name for it; SpawnExplosion
 * reads the same offsets from g_active_camera.
 *
 * KEPT: there are four lengths of the same record, because the compiler writes the size of an
 * extern into its output. CameraState is the longest.
 */
typedef struct {
    /* 0x000 */ u8 unk_000[0x140];
    /* 0x140 */ f32 position[4];
} CameraPosition;

typedef struct {
    /* 0x000 */ u8 unk_000[0x140];
    /* 0x140 */ f32 position[4];
    /* 0x150 */ u8 unk_150[0x10];
    /* 0x160 */ f32 shake; /* how much it shakes */
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 shake_duration; /* in frames */
    /* 0x16C */ s32 shake_timer; /* starts at 0 (assumed: it counts up) */
} CameraShake;

typedef struct {
    /* 0x000 */ u8 unk_000[0x140];
    /* 0x140 */ f32 position[4];
    /* 0x150 */ u8 unk_150[0x10];
    /* 0x160 */ f32 shake; /* how much it shakes */
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 shake_duration; /* in frames */
    /* 0x16C */ s32 shake_timer; /* starts at 0 (assumed: it counts up) */
    /* 0x170 */ u8 unk_170[0x20];
    /* 0x190 */ void *unk_190;
} CameraView;

typedef struct {
    /* 0x000 */ CameraView view;
    /* 0x194 */ u8 unk_194[0x1DC];
    /* 0x370 */ f32 forward[4]; /* where it looks (assumed) */
} CameraState;

#endif /* STRUCTS_CAMERA_VIEW_H */
