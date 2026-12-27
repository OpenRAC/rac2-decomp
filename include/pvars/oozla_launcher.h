#ifndef PVARS_OOZLA_LAUNCHER_H
#define PVARS_OOZLA_LAUNCHER_H

#include "common.h"
#include "structs/cam_override.h"

/*
 * The launcher of Oozla. Its update: oozla_launcher_update. When it gets the command it fires a row
 * of projectiles from g_launcher_command_table.
 */
typedef struct OozlaLauncherVars {
    /* 0x00 */ s32 delay; /* ticks between two shots */
    /* 0x04 */ s32 running_moby; /* gets the command while the row runs */
    /* 0x08 */ s32 shot_moby; /* gets the command at each shot, for 40 ticks */
    /* 0x0C */ s32 falling_moby; /* gets the command while a projectile goes down */
    /* 0x10 */ s32 paths[2]; /* of the projectiles, by barrel */
    /* 0x18 */ s32 start_cuboids[2]; /* where they start, by barrel */
    /* 0x20 */ f32 speed; /* of the projectiles, per second */
    /* 0x24 */ s32 duration;
    /* 0x28 */ s32 shot_timer;
    /* 0x2C */ s32 end_timer;
    /* 0x30 */ s16 barrel;
    /* 0x32 */ s16 shot_kind; /* added to MOBY_CLASS_LAUNCHED_PROJECTILE */
    /* 0x34 */ CamOverride *camera;
    /* 0x38 */ s32 camera_cuboid; /* -1: none */
    /* 0x3C */ s32 shot; /* index in g_launcher_command_table */
} OozlaLauncherVars;

#endif /* PVARS_OOZLA_LAUNCHER_H */
