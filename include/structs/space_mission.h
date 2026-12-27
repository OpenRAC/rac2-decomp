#ifndef STRUCTS_SPACE_MISSION_H
#define STRUCTS_SPACE_MISSION_H

#include "common.h"

struct Moby;

/* What the enemies of a space fight left behind. */
typedef struct SpacePickupCounts {
    /* 0x00 */ s32 mines;
    /* 0x04 */ s32 homing;
    /* 0x08 */ s32 shields;
    /* 0x0C */ s32 missiles;
    /* 0x10 */ s32 torpedoes;
    /* 0x14 */ s32 class_c; /* moby_spawn_class_c */
    /* 0x18 */ s32 total;
} SpacePickupCounts;

/* The state of the mission in a space level: Feltzin, Hrugis Cloud, Gorn and Wupash Nebula
 * (g_space_mission_state). */
typedef struct SpaceMissionState {
    /* 0x00 */ s32 arena_sphere; /* the enemies come in here */
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 formations;
    /* 0x0C */ s32 attackers;
    /* 0x10 */ s32 enemies;
    /* 0x14 */ s32 wave;
    /* 0x18 */ s32 unk_18; /* 3 */
    /* 0x1C */ s32 unk_1C; /* 2 */
    /* 0x20 */ s32 max_attackers;
    /* 0x24 */ s32 enabled;
    /* 0x28 */ s32 health; /* of the ship, 0 to 100 */
    /* 0x2C */ s32 cease_fire; /* no enemy starts an attack, and the shots go away */
    /* 0x30 */ f32 ship_speed; /* units per second, 8 to 15 */
    /* 0x34 */ s32 no_enemies; /* a new enemy goes away at once */
    /* 0x38 */ s32 race_path;
    /* 0x3C */ s32 is_race;
    /* 0x40 */ u16 damage; /* all that hit the ship */
    /* 0x42 */ u16 health_damage; /* what the shield did not stop */
    /* 0x44 */ s32 pad_44;
    /* 0x48 */ s32 ship_stopped;
    /* 0x4C */ void *reset;
    /* 0x50 */ void *reset_all;
    /* 0x54 */ void *on_hit;
    /* 0x58 */ SpacePickupCounts pickups;
    /* 0x74 */ s32 pad_74;
    /* 0x78 */ struct Moby *controller;
    /* 0x7C */ s32 rumble_delay;
    /* 0x80 */ s32 was_hit;
    /* 0x84 */ s32 keeps_target; /* no new random enemy kind attacks */
    /* 0x88 */ s32 crashes;
    /* 0x8C */ s32 mission;
    /* 0x90 */ s32 hazard_count;
    /* 0x94 */ s32 pad_94[2];
    /* 0x9C */ s32 hazard_spheres[4]; /* flyers that come into one turn back */
} SpaceMissionState;

#endif /* STRUCTS_SPACE_MISSION_H */
