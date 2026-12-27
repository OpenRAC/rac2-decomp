#ifndef STRUCTS_SHIP_FLIGHT_H
#define STRUCTS_SHIP_FLIGHT_H

#include "common.h"
#include "structs/camera.h"

struct Moby;

/*
 * The ship of the hero in the space levels, on Yeedil and on Gorn. The player steers the camera
 * (CAMERA_ID_SHIP), and the ship moby is put in front of it: ship_camera_update does both
 * each frame. The camera has a ShipCamState in Camera.state_buf, the moby has HeroShipVars.
 */
#define CAMERA_ID_SHIP 25

/* g_ship_state: what the ship does. The black fades are for a scene in the flight, the white ones
   for the warp. */
enum ShipState {
    SHIP_FLIES = 0,
    SHIP_FADES_TO_SCENE = 1, /* ship_start_scene */
    SHIP_FADES_BACK_IN = 2,
    SHIP_FADES_FROM_SCENE = 3,
    SHIP_SCENE_FADES_IN = 4,
    SHIP_IN_SCENE = 5, /* for g_ship_transition_timer ticks */
    SHIP_CRASHED = 6, /* ship_start_crash_recovery */
    SHIP_WARPS_OUT = 7, /* L2 and R2, or L1 and R1, with the Hyperspace Warp System */
    SHIP_WARPS_IN = 8
};

/* ShipSteering.turn_mode. */
enum ShipTurnMode {
    SHIP_TURN_NONE = 0,
    SHIP_TURN_STEERED = 1, /* the stick was used */
    SHIP_TURN_AROUND = 2 /* half a loop, from L2, R2 or the edge of the level */
};

/* What the stick does. The angles are per frame. */
typedef struct ShipSteering {
    /* 0x00 */ f32 yaw_spring[3]; /* stiffness, damping, largest step */
    /* 0x0C */ f32 pitch_spring[3];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 turn_frames; /* left of the turn */
    /* 0x1E */ u8 turn_mode; /* enum ShipTurnMode */
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ f32 turn_rate; /* 1 / the frames of the turn */
    /* 0x24 */ f32 turn_angle;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 turn_from[4] __attribute__((aligned(16))); /* quaternions */
    /* 0x40 */ f32 turn_to[4];
    /* 0x50 */ f32 speeds[4]; /* of the springs: [1] pitch, [2] yaw */
    /* 0x60 */ f32 angles[4]; /* [1] pitch, [2] yaw */
    /* 0x70 */ f32 limits[4]; /* in degrees: [1] pitch, [2] yaw */
} ShipSteering;

/* The barrel roll, from L1 or R1. */
typedef struct ShipRoll {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 direction; /* -1, 1 or 0 */
    /* 0x06 */ s16 frames; /* left */
    /* 0x08 */ f32 rate; /* 1 / its frames */
    /* 0x0C */ s16 delay; /* until the next one */
    /* 0x0E */ s16 warp_frames;
    /* 0x10 */ s16 warp_delay; /* until the next warp */
    /* 0x12 */ u8 pad_12[0x2];
    /* 0x14 */ f32 warp_rate;
} ShipRoll;

typedef struct ShipCamState {
    /* 0x00 */ f32 start_pos[4];
    /* 0x10 */ f32 unk_10[4]; /* only cleared */
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 velocity[4]; /* the move across the flight direction, per frame; shots get it too */
    /* 0x40 */ f32 climb; /* follows the stick, -1 to 1 */
    /* 0x44 */ f32 climb_speed;
    /* 0x48 */ u8 pad_48[0x8];
    /* 0x50 */ ShipSteering steering;
    /* 0xD0 */ u8 pad_D0[0x4];
    /* 0xD4 */ ShipRoll roll;
} ShipCamState;

#endif /* STRUCTS_SHIP_FLIGHT_H */
